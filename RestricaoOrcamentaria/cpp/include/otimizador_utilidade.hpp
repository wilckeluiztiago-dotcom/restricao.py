/**
 * @file otimizador_utilidade.hpp
 * @brief Otimização de utilidade e curvas de indiferença
 * @author Sistema de Análise Econômica
 * @version 1.0
 * 
 * Implementa várias funções de utilidade e métodos de otimização
 * para encontrar a cesta ótima sujeita à restrição orçamentária.
 */

#ifndef OTIMIZADOR_UTILIDADE_HPP
#define OTIMIZADOR_UTILIDADE_HPP

#include "tipos.hpp"
#include "restricao_orcamentaria.hpp"
#include <vector>
#include <cmath>
#include <limits>
#include <algorithm>

namespace orcamento {

/**
 * @class OtimizadorUtilidade
 * @brief Classe para cálculo de utilidade e otimização do consumidor
 */
class OtimizadorUtilidade {
private:
    ParametrosOrcamento paramsOrc_;
    ParametrosUtilidade paramsUtil_;
    RestricaoOrcamentaria restricao_;
    
public:
    // ========================================================================
    // CONSTRUTORES
    // ========================================================================
    
    OtimizadorUtilidade() 
        : paramsOrc_(), paramsUtil_(), restricao_(paramsOrc_) {}
    
    OtimizadorUtilidade(const ParametrosOrcamento& paramsOrc,
                        const ParametrosUtilidade& paramsUtil = ParametrosUtilidade())
        : paramsOrc_(paramsOrc), paramsUtil_(paramsUtil), restricao_(paramsOrc) {}
    
    OtimizadorUtilidade(double px, double py, double renda,
                        TipoUtilidade tipo = TipoUtilidade::COBB_DOUGLAS,
                        double alpha = 0.5)
        : paramsOrc_(px, py, renda), paramsUtil_(tipo, alpha), restricao_(paramsOrc_) {}
    
    // ========================================================================
    // FUNÇÕES DE UTILIDADE
    // ========================================================================
    
    /**
     * @brief Calcula utilidade Cobb-Douglas: U = X^α * Y^(1-α)
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @param alpha Parâmetro α (default do objeto)
     * @return Valor da utilidade
     */
    double utilidadeCobbDouglas(double x, double y, double alpha = -1) const {
        if (alpha < 0) alpha = paramsUtil_.alpha;
        if (x <= 0 || y <= 0) return 0.0;
        return std::pow(x, alpha) * std::pow(y, 1.0 - alpha);
    }
    
    /**
     * @brief Calcula utilidade Quase-Linear: U = X + ln(Y)
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @return Valor da utilidade
     */
    double utilidadeQuasiLinear(double x, double y) const {
        if (y <= 0) return -std::numeric_limits<double>::infinity();
        return x + std::log(y);
    }
    
    /**
     * @brief Calcula utilidade Leontief: U = min(X/a, Y/b)
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @param a Coeficiente para X (proporção fixa)
     * @param b Coeficiente para Y (proporção fixa)
     * @return Valor da utilidade
     */
    double utilidadeLeontief(double x, double y, double a = -1, double b = -1) const {
        if (a < 0) a = paramsUtil_.coefA;
        if (b < 0) b = paramsUtil_.coefB;
        if (a <= 0 || b <= 0) return 0.0;
        return std::min(x / a, y / b);
    }
    
    /**
     * @brief Calcula utilidade CES: U = (α*X^ρ + (1-α)*Y^ρ)^(1/ρ)
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @param alpha Parâmetro de ponderação
     * @param rho Parâmetro de substituição (ρ = 1 - 1/σ)
     * @return Valor da utilidade
     */
    double utilidadeCES(double x, double y, double alpha = -1, double rho = 0.5) const {
        if (alpha < 0) alpha = paramsUtil_.alpha;
        if (x <= 0 || y <= 0) return 0.0;
        if (std::abs(rho) < TOLERANCIA_NUMERICA) {
            // Caso limite: ρ → 0 equivale a Cobb-Douglas
            return utilidadeCobbDouglas(x, y, alpha);
        }
        double soma = alpha * std::pow(x, rho) + (1 - alpha) * std::pow(y, rho);
        return std::pow(soma, 1.0 / rho);
    }
    
    /**
     * @brief Calcula utilidade Linear: U = a*X + b*Y
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @param a Coeficiente para X
     * @param b Coeficiente para Y
     * @return Valor da utilidade
     */
    double utilidadeLinear(double x, double y, double a = -1, double b = -1) const {
        if (a < 0) a = paramsUtil_.coefA;
        if (b < 0) b = paramsUtil_.coefB;
        return a * x + b * y;
    }
    
    /**
     * @brief Calcula utilidade usando o tipo configurado
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @return Valor da utilidade
     */
    double calcularUtilidade(double x, double y) const {
        switch (paramsUtil_.tipo) {
            case TipoUtilidade::COBB_DOUGLAS:
                return utilidadeCobbDouglas(x, y);
            case TipoUtilidade::QUASI_LINEAR:
                return utilidadeQuasiLinear(x, y);
            case TipoUtilidade::LEONTIEF:
                return utilidadeLeontief(x, y);
            case TipoUtilidade::CES:
                return utilidadeCES(x, y);
            case TipoUtilidade::LINEAR:
                return utilidadeLinear(x, y);
            default:
                return utilidadeCobbDouglas(x, y);
        }
    }
    
    /**
     * @brief Calcula utilidade de uma cesta
     * @param cesta Cesta de consumo
     * @return Valor da utilidade
     */
    double calcularUtilidade(const CestaConsumo& cesta) const {
        return calcularUtilidade(cesta.quantidadeX, cesta.quantidadeY);
    }
    
    // ========================================================================
    // TAXA MARGINAL DE SUBSTITUIÇÃO (TMS)
    // ========================================================================
    
    /**
     * @brief Calcula a TMS para Cobb-Douglas: TMS = (α*Y) / ((1-α)*X)
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @param alpha Parâmetro α
     * @return Taxa Marginal de Substituição
     */
    double tmsCobbDouglas(double x, double y, double alpha = -1) const {
        if (alpha < 0) alpha = paramsUtil_.alpha;
        if (x <= 0) return std::numeric_limits<double>::infinity();
        return (alpha * y) / ((1.0 - alpha) * x);
    }
    
    /**
     * @brief Calcula a TMS para Quase-Linear: TMS = 1/Y
     * @param x Quantidade de X (não usado)
     * @param y Quantidade de Y
     * @return Taxa Marginal de Substituição
     */
    double tmsQuasiLinear(double /*x*/, double y) const {
        if (y <= 0) return std::numeric_limits<double>::infinity();
        return 1.0 / y;
    }
    
    /**
     * @brief Calcula TMS usando o tipo configurado
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @return Taxa Marginal de Substituição
     */
    double calcularTMS(double x, double y) const {
        switch (paramsUtil_.tipo) {
            case TipoUtilidade::COBB_DOUGLAS:
                return tmsCobbDouglas(x, y);
            case TipoUtilidade::QUASI_LINEAR:
                return tmsQuasiLinear(x, y);
            case TipoUtilidade::LINEAR:
                return paramsUtil_.coefA / paramsUtil_.coefB;
            default:
                // Aproximação numérica para outros casos
                return calcularTMSNumerica(x, y);
        }
    }
    
    /**
     * @brief Calcula TMS numericamente (derivadas parciais)
     * @param x Quantidade de X
     * @param y Quantidade de Y
     * @return TMS aproximada
     */
    double calcularTMSNumerica(double x, double y) const {
        const double h = 1e-6;
        double umgX = (calcularUtilidade(x + h, y) - calcularUtilidade(x - h, y)) / (2 * h);
        double umgY = (calcularUtilidade(x, y + h) - calcularUtilidade(x, y - h)) / (2 * h);
        if (std::abs(umgY) < TOLERANCIA_NUMERICA) return std::numeric_limits<double>::infinity();
        return umgX / umgY;
    }
    
    // ========================================================================
    // OTIMIZAÇÃO
    // ========================================================================
    
    /**
     * @brief Encontra a cesta ótima para Cobb-Douglas
     * @return Cesta que maximiza utilidade
     * 
     * Solução analítica:
     * X* = α * I / Px
     * Y* = (1-α) * I / Py
     */
    CestaConsumo cestaOtimaCobbDouglas() const {
        double alpha = paramsUtil_.alpha;
        double xOtimo = alpha * paramsOrc_.renda / paramsOrc_.precoX;
        double yOtimo = (1.0 - alpha) * paramsOrc_.renda / paramsOrc_.precoY;
        return CestaConsumo(xOtimo, yOtimo, "Ótimo Cobb-Douglas");
    }
    
    /**
     * @brief Encontra a cesta ótima para Quase-Linear
     * @return Cesta que maximiza utilidade
     * 
     * Solução: Y* = Py/Px se houver renda suficiente, depois todo resto em X
     */
    CestaConsumo cestaOtimaQuasiLinear() const {
        // Condição de primeira ordem: 1/Y = Px/Py → Y = Py/Px
        double yOtimo = paramsOrc_.precoY / paramsOrc_.precoX;
        double gastoY = paramsOrc_.precoY * yOtimo;
        
        if (gastoY > paramsOrc_.renda) {
            // Solução de canto: todo orçamento em Y
            yOtimo = paramsOrc_.renda / paramsOrc_.precoY;
            return CestaConsumo(0, yOtimo, "Ótimo Quase-Linear (canto)");
        }
        
        double xOtimo = (paramsOrc_.renda - gastoY) / paramsOrc_.precoX;
        return CestaConsumo(xOtimo, yOtimo, "Ótimo Quase-Linear");
    }
    
    /**
     * @brief Encontra a cesta ótima para Leontief
     * @return Cesta que maximiza utilidade
     * 
     * Solução: X/a = Y/b e Px*X + Py*Y = I
     */
    CestaConsumo cestaOtimaLeontief() const {
        double a = paramsUtil_.coefA;
        double b = paramsUtil_.coefB;
        
        // Da condição X/a = Y/b → X = (a/b)*Y
        // Substituindo na restrição: Px*(a/b)*Y + Py*Y = I
        // Y*(Px*a/b + Py) = I
        double yOtimo = paramsOrc_.renda / (paramsOrc_.precoX * a / b + paramsOrc_.precoY);
        double xOtimo = (a / b) * yOtimo;
        
        return CestaConsumo(xOtimo, yOtimo, "Ótimo Leontief");
    }
    
    /**
     * @brief Encontra a cesta ótima para utilidade Linear
     * @return Cesta que maximiza utilidade
     * 
     * Solução de canto: todo orçamento no bem com maior UMg/P
     */
    CestaConsumo cestaOtimaLinear() const {
        double umgPorPrecoX = paramsUtil_.coefA / paramsOrc_.precoX;
        double umgPorPrecoY = paramsUtil_.coefB / paramsOrc_.precoY;
        
        if (umgPorPrecoX > umgPorPrecoY) {
            // Todo orçamento em X
            return CestaConsumo(paramsOrc_.renda / paramsOrc_.precoX, 0, "Ótimo Linear (só X)");
        } else if (umgPorPrecoY > umgPorPrecoX) {
            // Todo orçamento em Y
            return CestaConsumo(0, paramsOrc_.renda / paramsOrc_.precoY, "Ótimo Linear (só Y)");
        } else {
            // Indiferente - retorna ponto médio
            return restricao_.pontoMedio();
        }
    }
    
    /**
     * @brief Encontra a cesta ótima usando o tipo configurado
     * @return Cesta que maximiza utilidade
     */
    CestaConsumo encontrarCestaOtima() const {
        switch (paramsUtil_.tipo) {
            case TipoUtilidade::COBB_DOUGLAS:
                return cestaOtimaCobbDouglas();
            case TipoUtilidade::QUASI_LINEAR:
                return cestaOtimaQuasiLinear();
            case TipoUtilidade::LEONTIEF:
                return cestaOtimaLeontief();
            case TipoUtilidade::LINEAR:
                return cestaOtimaLinear();
            case TipoUtilidade::CES:
                // Usar busca numérica para CES
                return buscarCestaOtimaNumerica();
            default:
                return cestaOtimaCobbDouglas();
        }
    }
    
    /**
     * @brief Busca numérica da cesta ótima (para casos sem solução analítica)
     * @param precisao Número de pontos para busca
     * @return Cesta aproximadamente ótima
     */
    CestaConsumo buscarCestaOtimaNumerica(int precisao = 1000) const {
        double xMax = restricao_.interceptoX();
        double passo = xMax / precisao;
        
        double melhorX = 0, melhorY = 0;
        double melhorUtilidade = -std::numeric_limits<double>::infinity();
        
        for (int i = 0; i <= precisao; ++i) {
            double x = i * passo;
            double y = restricao_.calcularQuantidadeY(x);
            double u = calcularUtilidade(x, y);
            
            if (u > melhorUtilidade) {
                melhorUtilidade = u;
                melhorX = x;
                melhorY = y;
            }
        }
        
        return CestaConsumo(melhorX, melhorY, "Ótimo Numérico");
    }
    
    // ========================================================================
    // CURVAS DE INDIFERENÇA
    // ========================================================================
    
    /**
     * @brief Gera pontos de uma curva de indiferença para nível U
     * @param U Nível de utilidade
     * @param n Número de pontos
     * @return Vetor de pontos da curva
     */
    std::vector<PontoGrafico> gerarCurvaIndiferenca(double U, int n = 100) const {
        std::vector<PontoGrafico> pontos;
        
        // Para cada tipo de utilidade, resolver Y em função de X
        switch (paramsUtil_.tipo) {
            case TipoUtilidade::COBB_DOUGLAS:
                return gerarCurvaCobbDouglas(U, n);
            case TipoUtilidade::QUASI_LINEAR:
                return gerarCurvaQuasiLinear(U, n);
            case TipoUtilidade::LINEAR:
                return gerarCurvaLinear(U, n);
            default:
                return gerarCurvaNumerica(U, n);
        }
    }
    
    /**
     * @brief Gera curva de indiferença Cobb-Douglas
     * Y = (U / X^α)^(1/(1-α))
     */
    std::vector<PontoGrafico> gerarCurvaCobbDouglas(double U, int n = 100) const {
        std::vector<PontoGrafico> pontos;
        double alpha = paramsUtil_.alpha;
        
        double xMax = restricao_.interceptoX() * 2; // Extender além da restrição
        double xMin = 0.01 * xMax;
        double passo = (xMax - xMin) / (n - 1);
        
        for (int i = 0; i < n; ++i) {
            double x = xMin + i * passo;
            double y = std::pow(U / std::pow(x, alpha), 1.0 / (1.0 - alpha));
            if (y > 0 && y < restricao_.interceptoY() * 3) {
                pontos.emplace_back(x, y);
            }
        }
        
        return pontos;
    }
    
    /**
     * @brief Gera curva de indiferença Quase-Linear
     * Y = e^(U - X)
     */
    std::vector<PontoGrafico> gerarCurvaQuasiLinear(double U, int n = 100) const {
        std::vector<PontoGrafico> pontos;
        
        double xMax = U; // X não pode exceder U (senão Y < 1)
        double xMin = 0;
        double passo = (xMax - xMin) / (n - 1);
        
        for (int i = 0; i < n; ++i) {
            double x = xMin + i * passo;
            double y = std::exp(U - x);
            if (y > 0 && y < restricao_.interceptoY() * 3) {
                pontos.emplace_back(x, y);
            }
        }
        
        return pontos;
    }
    
    /**
     * @brief Gera curva de indiferença Linear (reta)
     * a*X + b*Y = U → Y = (U - a*X) / b
     */
    std::vector<PontoGrafico> gerarCurvaLinear(double U, int n = 100) const {
        std::vector<PontoGrafico> pontos;
        double a = paramsUtil_.coefA;
        double b = paramsUtil_.coefB;
        
        double xMax = U / a;
        double passo = xMax / (n - 1);
        
        for (int i = 0; i < n; ++i) {
            double x = i * passo;
            double y = (U - a * x) / b;
            if (y >= 0) {
                pontos.emplace_back(x, y);
            }
        }
        
        return pontos;
    }
    
    /**
     * @brief Gera curva de indiferença numericamente
     */
    std::vector<PontoGrafico> gerarCurvaNumerica(double U, int n = 100) const {
        std::vector<PontoGrafico> pontos;
        
        double xMax = restricao_.interceptoX() * 2;
        double xMin = 0.01 * xMax;
        double passo = (xMax - xMin) / (n - 1);
        
        for (int i = 0; i < n; ++i) {
            double x = xMin + i * passo;
            // Busca binária para encontrar Y tal que U(x, y) = U
            double yLow = 0.001;
            double yHigh = restricao_.interceptoY() * 3;
            
            for (int iter = 0; iter < 50; ++iter) {
                double yMid = (yLow + yHigh) / 2;
                double uMid = calcularUtilidade(x, yMid);
                
                if (std::abs(uMid - U) < TOLERANCIA_NUMERICA) {
                    pontos.emplace_back(x, yMid);
                    break;
                }
                
                if (uMid < U) {
                    yLow = yMid;
                } else {
                    yHigh = yMid;
                }
            }
        }
        
        return pontos;
    }
    
    // ========================================================================
    // ANÁLISE COMPLETA
    // ========================================================================
    
    /**
     * @brief Realiza análise completa e retorna resultado estruturado
     * @return Estrutura com todos os resultados
     */
    ResultadoAnalise analisarCompleto() const {
        ResultadoAnalise res;
        
        // Informações da restrição
        res.interceptoX = restricao_.interceptoX();
        res.interceptoY = restricao_.interceptoY();
        res.inclinacao = restricao_.inclinacao();
        
        // Encontrar ponto ótimo
        CestaConsumo otima = encontrarCestaOtima();
        res.xOtimo = otima.quantidadeX;
        res.yOtimo = otima.quantidadeY;
        res.utilidadeMaxima = calcularUtilidade(otima);
        
        // Gastos
        res.gastoX = paramsOrc_.precoX * otima.quantidadeX;
        res.gastoY = paramsOrc_.precoY * otima.quantidadeY;
        res.gastoTotal = res.gastoX + res.gastoY;
        res.poupanca = paramsOrc_.renda - res.gastoTotal;
        
        // Proporções
        if (paramsOrc_.renda > TOLERANCIA_NUMERICA) {
            res.proporcaoGastoX = res.gastoX / paramsOrc_.renda;
            res.proporcaoGastoY = res.gastoY / paramsOrc_.renda;
        }
        
        // TMS
        res.taxaMarginalSubstituicao = calcularTMS(otima.quantidadeX, otima.quantidadeY);
        
        return res;
    }
    
    // ========================================================================
    // GETTERS E SETTERS
    // ========================================================================
    
    const ParametrosOrcamento& getParametrosOrcamento() const { return paramsOrc_; }
    const ParametrosUtilidade& getParametrosUtilidade() const { return paramsUtil_; }
    
    void setParametrosOrcamento(const ParametrosOrcamento& params) {
        paramsOrc_ = params;
        restricao_ = RestricaoOrcamentaria(params);
    }
    
    void setParametrosUtilidade(const ParametrosUtilidade& params) {
        paramsUtil_ = params;
    }
    
    void setTipoUtilidade(TipoUtilidade tipo) { paramsUtil_.tipo = tipo; }
    void setAlpha(double alpha) { paramsUtil_.alpha = alpha; }
};

} // namespace orcamento

#endif // OTIMIZADOR_UTILIDADE_HPP
