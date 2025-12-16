/**
 * @file elasticidade.hpp
 * @brief Análise de elasticidade e sensibilidade econômica
 * @author Sistema de Análise Econômica
 * @version 1.0
 * 
 * Implementa cálculos de elasticidade-renda, elasticidade-preço,
 * elasticidade cruzada e decomposição de Slutsky.
 */

#ifndef ELASTICIDADE_HPP
#define ELASTICIDADE_HPP

#include "tipos.hpp"
#include "restricao_orcamentaria.hpp"
#include "otimizador_utilidade.hpp"
#include <cmath>

namespace orcamento {

/**
 * @class Elasticidade
 * @brief Classe para análise de elasticidades e efeitos de variações
 */
class Elasticidade {
private:
    ParametrosOrcamento paramsOrc_;
    ParametrosUtilidade paramsUtil_;
    OtimizadorUtilidade otimizador_;
    
    /// Variação percentual para cálculos numéricos
    static constexpr double DELTA_PERCENTUAL = 0.01; // 1%
    
public:
    // ========================================================================
    // CONSTRUTORES
    // ========================================================================
    
    Elasticidade() 
        : paramsOrc_(), paramsUtil_(), otimizador_(paramsOrc_, paramsUtil_) {}
    
    Elasticidade(const ParametrosOrcamento& paramsOrc,
                 const ParametrosUtilidade& paramsUtil = ParametrosUtilidade())
        : paramsOrc_(paramsOrc), paramsUtil_(paramsUtil), 
          otimizador_(paramsOrc, paramsUtil) {}
    
    // ========================================================================
    // ELASTICIDADE-RENDA
    // ========================================================================
    
    /**
     * @brief Calcula elasticidade-renda da demanda por X
     * @return εI_X = (ΔX/X) / (ΔI/I)
     * 
     * Para Cobb-Douglas: εI = 1 (homotético)
     */
    double elasticidadeRendaX() const {
        // Solução analítica para Cobb-Douglas
        if (paramsUtil_.tipo == TipoUtilidade::COBB_DOUGLAS) {
            return 1.0; // Preferências homotéticas
        }
        
        // Cálculo numérico para outros casos
        return calcularElasticidadeRendaXNumerica();
    }
    
    /**
     * @brief Calcula elasticidade-renda da demanda por Y
     * @return εI_Y = (ΔY/Y) / (ΔI/I)
     */
    double elasticidadeRendaY() const {
        if (paramsUtil_.tipo == TipoUtilidade::COBB_DOUGLAS) {
            return 1.0;
        }
        return calcularElasticidadeRendaYNumerica();
    }
    
    /**
     * @brief Cálculo numérico da elasticidade-renda de X
     */
    double calcularElasticidadeRendaXNumerica() const {
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        // Aumentar renda em 1%
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.renda *= (1 + DELTA_PERCENTUAL);
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        // Elasticidade = (ΔX/X) / (ΔI/I)
        if (original.quantidadeX < TOLERANCIA_NUMERICA) return 0.0;
        double deltaX = nova.quantidadeX - original.quantidadeX;
        return (deltaX / original.quantidadeX) / DELTA_PERCENTUAL;
    }
    
    /**
     * @brief Cálculo numérico da elasticidade-renda de Y
     */
    double calcularElasticidadeRendaYNumerica() const {
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.renda *= (1 + DELTA_PERCENTUAL);
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        if (original.quantidadeY < TOLERANCIA_NUMERICA) return 0.0;
        double deltaY = nova.quantidadeY - original.quantidadeY;
        return (deltaY / original.quantidadeY) / DELTA_PERCENTUAL;
    }
    
    // ========================================================================
    // ELASTICIDADE-PREÇO PRÓPRIA
    // ========================================================================
    
    /**
     * @brief Calcula elasticidade-preço da demanda por X
     * @return εPx_X = (ΔX/X) / (ΔPx/Px)
     * 
     * Para Cobb-Douglas: εP = -1
     */
    double elasticidadePrecoX() const {
        if (paramsUtil_.tipo == TipoUtilidade::COBB_DOUGLAS) {
            return -1.0;
        }
        return calcularElasticidadePrecoXNumerica();
    }
    
    /**
     * @brief Calcula elasticidade-preço da demanda por Y
     * @return εPy_Y = (ΔY/Y) / (ΔPy/Py)
     */
    double elasticidadePrecoY() const {
        if (paramsUtil_.tipo == TipoUtilidade::COBB_DOUGLAS) {
            return -1.0;
        }
        return calcularElasticidadePrecoYNumerica();
    }
    
    /**
     * @brief Cálculo numérico da elasticidade-preço de X
     */
    double calcularElasticidadePrecoXNumerica() const {
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoX *= (1 + DELTA_PERCENTUAL);
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        if (original.quantidadeX < TOLERANCIA_NUMERICA) return 0.0;
        double deltaX = nova.quantidadeX - original.quantidadeX;
        return (deltaX / original.quantidadeX) / DELTA_PERCENTUAL;
    }
    
    /**
     * @brief Cálculo numérico da elasticidade-preço de Y
     */
    double calcularElasticidadePrecoYNumerica() const {
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoY *= (1 + DELTA_PERCENTUAL);
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        if (original.quantidadeY < TOLERANCIA_NUMERICA) return 0.0;
        double deltaY = nova.quantidadeY - original.quantidadeY;
        return (deltaY / original.quantidadeY) / DELTA_PERCENTUAL;
    }
    
    // ========================================================================
    // ELASTICIDADE CRUZADA
    // ========================================================================
    
    /**
     * @brief Calcula elasticidade cruzada de X em relação ao preço de Y
     * @return εPy_X = (ΔX/X) / (ΔPy/Py)
     */
    double elasticidadeCruzadaXY() const {
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoY *= (1 + DELTA_PERCENTUAL);
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        if (original.quantidadeX < TOLERANCIA_NUMERICA) return 0.0;
        double deltaX = nova.quantidadeX - original.quantidadeX;
        return (deltaX / original.quantidadeX) / DELTA_PERCENTUAL;
    }
    
    /**
     * @brief Calcula elasticidade cruzada de Y em relação ao preço de X
     * @return εPx_Y = (ΔY/Y) / (ΔPx/Px)
     */
    double elasticidadeCruzadaYX() const {
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoX *= (1 + DELTA_PERCENTUAL);
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        if (original.quantidadeY < TOLERANCIA_NUMERICA) return 0.0;
        double deltaY = nova.quantidadeY - original.quantidadeY;
        return (deltaY / original.quantidadeY) / DELTA_PERCENTUAL;
    }
    
    // ========================================================================
    // DECOMPOSIÇÃO DE SLUTSKY
    // ========================================================================
    
    /**
     * @brief Calcula o efeito substituição de Slutsky para X
     * @param deltaPx Variação no preço de X
     * @return Efeito substituição (compensado)
     * 
     * Efeito Substituição: mantém utilidade constante (compensação de Hicks)
     */
    double efeitoSubstituicaoX(double deltaPx = 0.0) const {
        if (deltaPx == 0.0) deltaPx = paramsOrc_.precoX * DELTA_PERCENTUAL;
        
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        double uOriginal = otimizador_.calcularUtilidade(original);
        
        // Novo preço
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoX += deltaPx;
        
        // Encontrar renda compensada (para manter utilidade original)
        // Incrementar renda até que nova utilidade máxima >= utilidade original
        double rendaCompensada = paramsNovo.renda;
        for (int i = 0; i < 100; ++i) {
            OtimizadorUtilidade otimTemp(
                ParametrosOrcamento(paramsNovo.precoX, paramsNovo.precoY, rendaCompensada),
                paramsUtil_);
            CestaConsumo temp = otimTemp.encontrarCestaOtima();
            double uTemp = otimTemp.calcularUtilidade(temp);
            
            if (uTemp >= uOriginal - TOLERANCIA_NUMERICA) break;
            rendaCompensada *= 1.01; // Aumentar 1%
        }
        
        // Cesta com renda compensada
        OtimizadorUtilidade otimCompensado(
            ParametrosOrcamento(paramsNovo.precoX, paramsNovo.precoY, rendaCompensada),
            paramsUtil_);
        CestaConsumo compensada = otimCompensado.encontrarCestaOtima();
        
        // Efeito substituição = mudança com compensação
        return compensada.quantidadeX - original.quantidadeX;
    }
    
    /**
     * @brief Calcula o efeito renda para X
     * @param deltaPx Variação no preço de X
     * @return Efeito renda
     * 
     * Efeito Renda = Efeito Total - Efeito Substituição
     */
    double efeitoRendaX(double deltaPx = 0.0) const {
        if (deltaPx == 0.0) deltaPx = paramsOrc_.precoX * DELTA_PERCENTUAL;
        
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        // Nova cesta com preço alterado (sem compensação)
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoX += deltaPx;
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        double efeitoTotal = nova.quantidadeX - original.quantidadeX;
        double efeitoSub = efeitoSubstituicaoX(deltaPx);
        
        return efeitoTotal - efeitoSub;
    }
    
    /**
     * @brief Calcula o efeito substituição para Y
     */
    double efeitoSubstituicaoY(double deltaPy = 0.0) const {
        if (deltaPy == 0.0) deltaPy = paramsOrc_.precoY * DELTA_PERCENTUAL;
        
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        double uOriginal = otimizador_.calcularUtilidade(original);
        
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoY += deltaPy;
        
        double rendaCompensada = paramsNovo.renda;
        for (int i = 0; i < 100; ++i) {
            OtimizadorUtilidade otimTemp(
                ParametrosOrcamento(paramsNovo.precoX, paramsNovo.precoY, rendaCompensada),
                paramsUtil_);
            CestaConsumo temp = otimTemp.encontrarCestaOtima();
            double uTemp = otimTemp.calcularUtilidade(temp);
            
            if (uTemp >= uOriginal - TOLERANCIA_NUMERICA) break;
            rendaCompensada *= 1.01;
        }
        
        OtimizadorUtilidade otimCompensado(
            ParametrosOrcamento(paramsNovo.precoX, paramsNovo.precoY, rendaCompensada),
            paramsUtil_);
        CestaConsumo compensada = otimCompensado.encontrarCestaOtima();
        
        return compensada.quantidadeY - original.quantidadeY;
    }
    
    /**
     * @brief Calcula o efeito renda para Y
     */
    double efeitoRendaY(double deltaPy = 0.0) const {
        if (deltaPy == 0.0) deltaPy = paramsOrc_.precoY * DELTA_PERCENTUAL;
        
        CestaConsumo original = otimizador_.encontrarCestaOtima();
        
        ParametrosOrcamento paramsNovo = paramsOrc_;
        paramsNovo.precoY += deltaPy;
        OtimizadorUtilidade otimNovo(paramsNovo, paramsUtil_);
        CestaConsumo nova = otimNovo.encontrarCestaOtima();
        
        double efeitoTotal = nova.quantidadeY - original.quantidadeY;
        double efeitoSub = efeitoSubstituicaoY(deltaPy);
        
        return efeitoTotal - efeitoSub;
    }
    
    // ========================================================================
    // CLASSIFICAÇÃO DE BENS
    // ========================================================================
    
    /**
     * @brief Classifica o bem X baseado em sua elasticidade-renda
     * @return Tipo do bem
     */
    TipoBem classificarBemX() const {
        double elast = elasticidadeRendaX();
        
        if (elast < 0) return TipoBem::INFERIOR;
        if (elast == 0) return TipoBem::NECESSIDADE;
        if (elast < 1) return TipoBem::NECESSIDADE;
        if (elast > 1) return TipoBem::LUXO;
        return TipoBem::NORMAL;
    }
    
    /**
     * @brief Classifica o bem Y baseado em sua elasticidade-renda
     */
    TipoBem classificarBemY() const {
        double elast = elasticidadeRendaY();
        
        if (elast < 0) return TipoBem::INFERIOR;
        if (elast < 1) return TipoBem::NECESSIDADE;
        if (elast > 1) return TipoBem::LUXO;
        return TipoBem::NORMAL;
    }
    
    /**
     * @brief Verifica se os bens são substitutos
     * @return true se elasticidade cruzada > 0
     */
    bool saoSubstitutos() const {
        return elasticidadeCruzadaXY() > TOLERANCIA_NUMERICA;
    }
    
    /**
     * @brief Verifica se os bens são complementares
     * @return true se elasticidade cruzada < 0
     */
    bool saoComplementares() const {
        return elasticidadeCruzadaXY() < -TOLERANCIA_NUMERICA;
    }
    
    // ========================================================================
    // ANÁLISE COMPLETA
    // ========================================================================
    
    /**
     * @brief Realiza análise completa de elasticidades
     * @return Estrutura com todas as elasticidades
     */
    ResultadoElasticidade analisarElasticidades() const {
        ResultadoElasticidade res;
        
        res.elasticidadeRendaX = elasticidadeRendaX();
        res.elasticidadeRendaY = elasticidadeRendaY();
        res.elasticidadePrecoX = elasticidadePrecoX();
        res.elasticidadePrecoY = elasticidadePrecoY();
        res.elasticidadeCruzadaXY = elasticidadeCruzadaXY();
        res.elasticidadeCruzadaYX = elasticidadeCruzadaYX();
        res.efeitoSubstituicaoX = efeitoSubstituicaoX();
        res.efeitoRendaX = efeitoRendaX();
        res.efeitoSubstituicaoY = efeitoSubstituicaoY();
        res.efeitoRendaY = efeitoRendaY();
        
        return res;
    }
    
    /**
     * @brief Gera relatório de elasticidades
     */
    std::string relatorioElasticidades() const {
        auto res = analisarElasticidades();
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        
        oss << "=== ANÁLISE DE ELASTICIDADES ===" << std::endl;
        oss << std::endl;
        oss << "--- ELASTICIDADE-RENDA ---" << std::endl;
        oss << "εI(X):  " << res.elasticidadeRendaX << std::endl;
        oss << "εI(Y):  " << res.elasticidadeRendaY << std::endl;
        oss << std::endl;
        oss << "--- ELASTICIDADE-PREÇO PRÓPRIA ---" << std::endl;
        oss << "εP(X):  " << res.elasticidadePrecoX << std::endl;
        oss << "εP(Y):  " << res.elasticidadePrecoY << std::endl;
        oss << std::endl;
        oss << "--- ELASTICIDADE CRUZADA ---" << std::endl;
        oss << "εPy(X): " << res.elasticidadeCruzadaXY << std::endl;
        oss << "εPx(Y): " << res.elasticidadeCruzadaYX << std::endl;
        oss << std::endl;
        oss << "--- DECOMPOSIÇÃO DE SLUTSKY (X) ---" << std::endl;
        oss << "Efeito Substituição: " << res.efeitoSubstituicaoX << std::endl;
        oss << "Efeito Renda:        " << res.efeitoRendaX << std::endl;
        oss << std::endl;
        oss << "--- CLASSIFICAÇÃO DOS BENS ---" << std::endl;
        oss << "Bem X: " << (res.elasticidadeRendaX > 1 ? "Luxo" : 
                            (res.elasticidadeRendaX < 0 ? "Inferior" : "Normal")) << std::endl;
        oss << "Bem Y: " << (res.elasticidadeRendaY > 1 ? "Luxo" : 
                            (res.elasticidadeRendaY < 0 ? "Inferior" : "Normal")) << std::endl;
        oss << "Relação: " << (saoSubstitutos() ? "Substitutos" : 
                              (saoComplementares() ? "Complementares" : "Independentes")) << std::endl;
        
        return oss.str();
    }
    
    // ========================================================================
    // GETTERS
    // ========================================================================
    
    const ParametrosOrcamento& getParametrosOrcamento() const { return paramsOrc_; }
    const ParametrosUtilidade& getParametrosUtilidade() const { return paramsUtil_; }
};

} // namespace orcamento

#endif // ELASTICIDADE_HPP
