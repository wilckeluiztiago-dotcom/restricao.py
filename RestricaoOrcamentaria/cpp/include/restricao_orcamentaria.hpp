/**
 * @file restricao_orcamentaria.hpp
 * @brief Classe principal para cálculos da restrição orçamentária
 * @author Sistema de Análise Econômica
 * @version 1.0
 * 
 * Implementa a equação fundamental: Px*X + Py*Y = I
 * onde Px e Py são preços, X e Y são quantidades e I é a renda.
 */

#ifndef RESTRICAO_ORCAMENTARIA_HPP
#define RESTRICAO_ORCAMENTARIA_HPP

#include "tipos.hpp"
#include <vector>
#include <cmath>
#include <algorithm>
#include <numeric>

namespace orcamento {

/**
 * @class RestricaoOrcamentaria
 * @brief Representa e calcula propriedades da restrição orçamentária
 * 
 * A restrição orçamentária é definida pela equação:
 * Px * X + Py * Y = I
 * 
 * Esta classe fornece métodos para:
 * - Calcular pontos na reta orçamentária
 * - Verificar viabilidade de cestas
 * - Gerar pontos para visualização gráfica
 */
class RestricaoOrcamentaria {
private:
    ParametrosOrcamento params_;
    
public:
    // ========================================================================
    // CONSTRUTORES
    // ========================================================================
    
    /**
     * @brief Construtor padrão
     */
    RestricaoOrcamentaria() : params_() {}
    
    /**
     * @brief Construtor com parâmetros
     * @param params Parâmetros do orçamento (preços e renda)
     */
    explicit RestricaoOrcamentaria(const ParametrosOrcamento& params)
        : params_(params) {
        params_.validar();
    }
    
    /**
     * @brief Construtor com valores diretos
     * @param px Preço do bem X
     * @param py Preço do bem Y
     * @param renda Renda disponível
     */
    RestricaoOrcamentaria(double px, double py, double renda)
        : params_(px, py, renda) {}
    
    // ========================================================================
    // GETTERS E SETTERS
    // ========================================================================
    
    const ParametrosOrcamento& getParametros() const { return params_; }
    void setParametros(const ParametrosOrcamento& params) { 
        params_ = params;
        params_.validar();
    }
    
    double getPrecoX() const { return params_.precoX; }
    double getPrecoY() const { return params_.precoY; }
    double getRenda() const { return params_.renda; }
    
    void setPrecoX(double px) { 
        if (px <= 0) throw std::invalid_argument("Preço deve ser positivo");
        params_.precoX = px; 
    }
    
    void setPrecoY(double py) { 
        if (py <= 0) throw std::invalid_argument("Preço deve ser positivo");
        params_.precoY = py; 
    }
    
    void setRenda(double i) { 
        if (i < 0) throw std::invalid_argument("Renda não pode ser negativa");
        params_.renda = i; 
    }
    
    // ========================================================================
    // CÁLCULOS BÁSICOS DA RESTRIÇÃO
    // ========================================================================
    
    /**
     * @brief Calcula a quantidade de Y dado X na reta orçamentária
     * @param x Quantidade do bem X
     * @return Quantidade de Y correspondente: Y = (I - Px*X) / Py
     */
    double calcularQuantidadeY(double x) const {
        if (x < 0) throw std::invalid_argument("X não pode ser negativo");
        double y = (params_.renda - params_.precoX * x) / params_.precoY;
        return std::max(0.0, y);
    }
    
    /**
     * @brief Calcula a quantidade de X dado Y na reta orçamentária
     * @param y Quantidade do bem Y
     * @return Quantidade de X correspondente: X = (I - Py*Y) / Px
     */
    double calcularQuantidadeX(double y) const {
        if (y < 0) throw std::invalid_argument("Y não pode ser negativo");
        double x = (params_.renda - params_.precoY * y) / params_.precoX;
        return std::max(0.0, x);
    }
    
    /**
     * @brief Calcula o intercepto no eixo X (quando Y = 0)
     * @return Máximo de X: I / Px
     */
    double interceptoX() const {
        return params_.renda / params_.precoX;
    }
    
    /**
     * @brief Calcula o intercepto no eixo Y (quando X = 0)
     * @return Máximo de Y: I / Py
     */
    double interceptoY() const {
        return params_.renda / params_.precoY;
    }
    
    /**
     * @brief Calcula a inclinação da reta orçamentária
     * @return Inclinação: -Px / Py
     */
    double inclinacao() const {
        return -params_.precoX / params_.precoY;
    }
    
    /**
     * @brief Calcula o valor absoluto da inclinação (preço relativo)
     * @return |dY/dX| = Px / Py
     */
    double precoRelativo() const {
        return params_.precoX / params_.precoY;
    }
    
    /**
     * @brief Calcula o ponto médio da reta orçamentária
     * @return Cesta no ponto médio
     */
    CestaConsumo pontoMedio() const {
        double x = interceptoX() / 2.0;
        double y = interceptoY() / 2.0;
        return CestaConsumo(x, y, "Ponto Médio");
    }
    
    // ========================================================================
    // ANÁLISE DE CESTAS
    // ========================================================================
    
    /**
     * @brief Calcula o gasto total de uma cesta
     * @param cesta Cesta de consumo
     * @return Gasto total: Px*X + Py*Y
     */
    double calcularGastoTotal(const CestaConsumo& cesta) const {
        return params_.precoX * cesta.quantidadeX + 
               params_.precoY * cesta.quantidadeY;
    }
    
    /**
     * @brief Verifica se uma cesta está dentro da restrição orçamentária
     * @param cesta Cesta de consumo
     * @return true se Px*X + Py*Y <= I
     */
    bool cestaViavel(const CestaConsumo& cesta) const {
        double gasto = calcularGastoTotal(cesta);
        return gasto <= params_.renda + TOLERANCIA_NUMERICA;
    }
    
    /**
     * @brief Verifica se uma cesta está exatamente na reta orçamentária
     * @param cesta Cesta de consumo
     * @return true se Px*X + Py*Y = I (com tolerância)
     */
    bool cestaExatamenteNaFronteira(const CestaConsumo& cesta) const {
        double gasto = calcularGastoTotal(cesta);
        return std::abs(gasto - params_.renda) < TOLERANCIA_NUMERICA;
    }
    
    /**
     * @brief Classifica uma cesta de consumo
     * @param cesta Cesta de consumo
     * @return Classificação da cesta
     */
    ClassificacaoCesta classificarCesta(const CestaConsumo& cesta) const {
        double gasto = calcularGastoTotal(cesta);
        double diferenca = gasto - params_.renda;
        
        if (std::abs(diferenca) < TOLERANCIA_NUMERICA) {
            return ClassificacaoCesta::NA_FRONTEIRA;
        } else if (diferenca < 0) {
            return ClassificacaoCesta::VIAVEL;
        } else {
            return ClassificacaoCesta::INVIAVEL;
        }
    }
    
    /**
     * @brief Calcula a distância de uma cesta até a reta orçamentária
     * @param cesta Cesta de consumo
     * @return Distância (positiva se inviável, negativa se viável)
     */
    double distanciaAteFronteira(const CestaConsumo& cesta) const {
        return calcularGastoTotal(cesta) - params_.renda;
    }
    
    /**
     * @brief Projeta uma cesta inviável na reta orçamentária (mantendo proporção)
     * @param cesta Cesta de consumo
     * @return Cesta projetada na fronteira
     */
    CestaConsumo projetarNaFronteira(const CestaConsumo& cesta) const {
        double gasto = calcularGastoTotal(cesta);
        if (gasto < TOLERANCIA_NUMERICA) {
            return CestaConsumo(interceptoX() / 2, interceptoY() / 2, "Projeção");
        }
        double fator = params_.renda / gasto;
        return CestaConsumo(
            cesta.quantidadeX * fator,
            cesta.quantidadeY * fator,
            "Projeção de " + cesta.descricao
        );
    }
    
    // ========================================================================
    // GERAÇÃO DE PONTOS PARA GRÁFICO
    // ========================================================================
    
    /**
     * @brief Gera n pontos ao longo da reta orçamentária
     * @param n Número de pontos a gerar
     * @return Vetor de pontos para plotagem
     */
    std::vector<PontoGrafico> gerarPontosReta(int n = 100) const {
        if (n < 2) n = 2;
        std::vector<PontoGrafico> pontos;
        pontos.reserve(n);
        
        double xMax = interceptoX();
        double passo = xMax / (n - 1);
        
        for (int i = 0; i < n; ++i) {
            double x = i * passo;
            double y = calcularQuantidadeY(x);
            pontos.emplace_back(x, y);
        }
        
        return pontos;
    }
    
    /**
     * @brief Gera pontos X para a reta orçamentária
     * @param n Número de pontos
     * @return Vetor de valores X
     */
    std::vector<double> gerarPontosX(int n = 100) const {
        std::vector<double> pontos;
        pontos.reserve(n);
        double xMax = interceptoX();
        double passo = xMax / (n - 1);
        for (int i = 0; i < n; ++i) {
            pontos.push_back(i * passo);
        }
        return pontos;
    }
    
    /**
     * @brief Gera pontos Y correspondentes aos pontos X
     * @param pontosX Vetor de valores X
     * @return Vetor de valores Y
     */
    std::vector<double> gerarPontosY(const std::vector<double>& pontosX) const {
        std::vector<double> pontosY;
        pontosY.reserve(pontosX.size());
        for (double x : pontosX) {
            pontosY.push_back(calcularQuantidadeY(x));
        }
        return pontosY;
    }
    
    /**
     * @brief Gera cestas aleatórias viáveis
     * @param n Número de cestas
     * @return Vetor de cestas viáveis
     */
    std::vector<CestaConsumo> gerarCestasViaveis(int n = 10) const {
        std::vector<CestaConsumo> cestas;
        cestas.reserve(n);
        
        double xMax = interceptoX();
        double passo = xMax / (n + 1);
        
        for (int i = 1; i <= n; ++i) {
            double x = i * passo;
            double yMax = calcularQuantidadeY(x);
            double y = yMax * 0.8; // 80% do máximo para garantir viabilidade
            cestas.emplace_back(x, y, "Cesta " + std::to_string(i));
        }
        
        return cestas;
    }
    
    // ========================================================================
    // ANÁLISE COMPARATIVA
    // ========================================================================
    
    /**
     * @brief Calcula a área do conjunto orçamentário (triângulo)
     * @return Área = (1/2) * (I/Px) * (I/Py)
     */
    double areaConjuntoOrcamentario() const {
        return 0.5 * interceptoX() * interceptoY();
    }
    
    /**
     * @brief Verifica se uma reta orçamentária domina outra
     * @param outra Outra restrição orçamentária
     * @return true se this permite consumir mais de ambos os bens
     */
    bool domina(const RestricaoOrcamentaria& outra) const {
        return interceptoX() > outra.interceptoX() && 
               interceptoY() > outra.interceptoY();
    }
    
    /**
     * @brief Calcula o poder de compra relativo
     * @param outra Outra restrição para comparação
     * @return Razão entre as áreas dos conjuntos orçamentários
     */
    double poderCompraRelativo(const RestricaoOrcamentaria& outra) const {
        double areaOutra = outra.areaConjuntoOrcamentario();
        if (areaOutra < TOLERANCIA_NUMERICA) return 0;
        return areaConjuntoOrcamentario() / areaOutra;
    }
    
    // ========================================================================
    // REPRESENTAÇÃO EM STRING
    // ========================================================================
    
    /**
     * @brief Retorna a equação da reta orçamentária em formato string
     * @return String com a equação
     */
    std::string equacaoString() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        oss << params_.precoX << " * X + " << params_.precoY << " * Y = " << params_.renda;
        return oss.str();
    }
    
    /**
     * @brief Retorna um resumo da restrição orçamentária
     * @return String com resumo
     */
    std::string resumo() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        oss << "=== RESTRIÇÃO ORÇAMENTÁRIA ===" << std::endl;
        oss << "Equação: " << equacaoString() << std::endl;
        oss << "Preço X (Px):     " << params_.precoX << std::endl;
        oss << "Preço Y (Py):     " << params_.precoY << std::endl;
        oss << "Renda (I):        " << params_.renda << std::endl;
        oss << "Intercepto X:     " << interceptoX() << std::endl;
        oss << "Intercepto Y:     " << interceptoY() << std::endl;
        oss << "Inclinação:       " << inclinacao() << std::endl;
        oss << "Preço Relativo:   " << precoRelativo() << std::endl;
        oss << "Área Conj. Orç.:  " << areaConjuntoOrcamentario() << std::endl;
        return oss.str();
    }
};

} // namespace orcamento

#endif // RESTRICAO_ORCAMENTARIA_HPP
