/**
 * @file analise_consumo.hpp
 * @brief Análise de cestas de consumo e gastos
 * @author Sistema de Análise Econômica
 * @version 1.0
 * 
 * Fornece funcionalidades para análise detalhada de cestas de consumo,
 * incluindo cálculo de gastos, poupança e proporções.
 */

#ifndef ANALISE_CONSUMO_HPP
#define ANALISE_CONSUMO_HPP

#include "tipos.hpp"
#include "restricao_orcamentaria.hpp"
#include <vector>
#include <algorithm>
#include <numeric>
#include <functional>

namespace orcamento {

/**
 * @class AnaliseConsumo
 * @brief Classe para análise detalhada de cestas de consumo
 */
class AnaliseConsumo {
private:
    ParametrosOrcamento params_;
    RestricaoOrcamentaria restricao_;
    
public:
    // ========================================================================
    // CONSTRUTORES
    // ========================================================================
    
    AnaliseConsumo() : params_(), restricao_(params_) {}
    
    explicit AnaliseConsumo(const ParametrosOrcamento& params)
        : params_(params), restricao_(params) {}
    
    AnaliseConsumo(double px, double py, double renda)
        : params_(px, py, renda), restricao_(params_) {}
    
    // ========================================================================
    // CÁLCULOS DE GASTOS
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
     * @brief Calcula o gasto com o bem X
     * @param cesta Cesta de consumo
     * @return Gasto em X: Px * X
     */
    double calcularGastoX(const CestaConsumo& cesta) const {
        return params_.precoX * cesta.quantidadeX;
    }
    
    /**
     * @brief Calcula o gasto com o bem Y
     * @param cesta Cesta de consumo
     * @return Gasto em Y: Py * Y
     */
    double calcularGastoY(const CestaConsumo& cesta) const {
        return params_.precoY * cesta.quantidadeY;
    }
    
    /**
     * @brief Calcula a poupança (renda não utilizada)
     * @param cesta Cesta de consumo
     * @return Poupança: I - (Px*X + Py*Y)
     */
    double calcularPoupanca(const CestaConsumo& cesta) const {
        double gasto = calcularGastoTotal(cesta);
        return std::max(0.0, params_.renda - gasto);
    }
    
    /**
     * @brief Calcula a proporção do gasto em X
     * @param cesta Cesta de consumo
     * @return Proporção: (Px*X) / I
     */
    double proporcaoGastoX(const CestaConsumo& cesta) const {
        if (params_.renda < TOLERANCIA_NUMERICA) return 0.0;
        return calcularGastoX(cesta) / params_.renda;
    }
    
    /**
     * @brief Calcula a proporção do gasto em Y
     * @param cesta Cesta de consumo
     * @return Proporção: (Py*Y) / I
     */
    double proporcaoGastoY(const CestaConsumo& cesta) const {
        if (params_.renda < TOLERANCIA_NUMERICA) return 0.0;
        return calcularGastoY(cesta) / params_.renda;
    }
    
    /**
     * @brief Calcula a proporção de poupança
     * @param cesta Cesta de consumo
     * @return Proporção: Poupança / I
     */
    double proporcaoPoupanca(const CestaConsumo& cesta) const {
        if (params_.renda < TOLERANCIA_NUMERICA) return 0.0;
        return calcularPoupanca(cesta) / params_.renda;
    }
    
    /**
     * @brief Retorna todas as proporções de gastos
     * @param cesta Cesta de consumo
     * @return Vetor {propX, propY, propPoupança}
     */
    std::vector<double> proporcaoGastos(const CestaConsumo& cesta) const {
        return {
            proporcaoGastoX(cesta),
            proporcaoGastoY(cesta),
            proporcaoPoupanca(cesta)
        };
    }
    
    // ========================================================================
    // CLASSIFICAÇÃO DE CESTAS
    // ========================================================================
    
    /**
     * @brief Classifica uma cesta de consumo
     * @param cesta Cesta de consumo
     * @return Classificação da cesta
     */
    ClassificacaoCesta classificarCesta(const CestaConsumo& cesta) const {
        return restricao_.classificarCesta(cesta);
    }
    
    /**
     * @brief Verifica se a cesta utiliza toda a renda
     * @param cesta Cesta de consumo
     * @return true se a cesta está na fronteira orçamentária
     */
    bool cestaEficiente(const CestaConsumo& cesta) const {
        return restricao_.cestaExatamenteNaFronteira(cesta);
    }
    
    /**
     * @brief Calcula o déficit ou superávit de uma cesta
     * @param cesta Cesta de consumo
     * @return Valor positivo = dentro do orçamento, negativo = excede
     */
    double margem(const CestaConsumo& cesta) const {
        return params_.renda - calcularGastoTotal(cesta);
    }
    
    // ========================================================================
    // GERAÇÃO DE CESTAS
    // ========================================================================
    
    /**
     * @brief Gera cestas viáveis uniformemente distribuídas
     * @param n Número de cestas a gerar
     * @return Vetor de cestas viáveis
     */
    std::vector<CestaConsumo> gerarCestasViaveis(int n = 10) const {
        return restricao_.gerarCestasViaveis(n);
    }
    
    /**
     * @brief Gera cestas na fronteira orçamentária
     * @param n Número de cestas
     * @return Vetor de cestas na fronteira
     */
    std::vector<CestaConsumo> gerarCestasNaFronteira(int n = 10) const {
        std::vector<CestaConsumo> cestas;
        cestas.reserve(n);
        
        double xMax = restricao_.interceptoX();
        double passo = xMax / (n - 1);
        
        for (int i = 0; i < n; ++i) {
            double x = i * passo;
            double y = restricao_.calcularQuantidadeY(x);
            cestas.emplace_back(x, y, "Fronteira " + std::to_string(i + 1));
        }
        
        return cestas;
    }
    
    /**
     * @brief Gera cestas interiores (usando apenas parte da renda)
     * @param n Número de cestas
     * @param proporcaoRenda Proporção da renda a utilizar (0 a 1)
     * @return Vetor de cestas interiores
     */
    std::vector<CestaConsumo> gerarCestasInteriores(int n, double proporcaoRenda = 0.5) const {
        std::vector<CestaConsumo> cestas;
        cestas.reserve(n);
        
        double xMaxReduzido = restricao_.interceptoX() * proporcaoRenda;
        double passo = xMaxReduzido / (n - 1);
        
        for (int i = 0; i < n; ++i) {
            double x = i * passo;
            double yMax = (params_.renda * proporcaoRenda - params_.precoX * x) / params_.precoY;
            double y = std::max(0.0, yMax);
            cestas.emplace_back(x, y, "Interior " + std::to_string(i + 1));
        }
        
        return cestas;
    }
    
    // ========================================================================
    // COMPARAÇÃO DE CESTAS
    // ========================================================================
    
    /**
     * @brief Compara cestas por gasto total
     * @param cestas Vetor de cestas
     * @return Cestas ordenadas por gasto (menor para maior)
     */
    std::vector<CestaConsumo> ordenarPorGasto(std::vector<CestaConsumo> cestas) const {
        std::sort(cestas.begin(), cestas.end(),
            [this](const CestaConsumo& a, const CestaConsumo& b) {
                return calcularGastoTotal(a) < calcularGastoTotal(b);
            });
        return cestas;
    }
    
    /**
     * @brief Encontra a cesta com maior proporção em X
     * @param cestas Vetor de cestas
     * @return Cesta com maior gasto proporcional em X
     */
    CestaConsumo cestaMaiorProporcaoX(const std::vector<CestaConsumo>& cestas) const {
        if (cestas.empty()) return CestaConsumo();
        
        return *std::max_element(cestas.begin(), cestas.end(),
            [this](const CestaConsumo& a, const CestaConsumo& b) {
                return proporcaoGastoX(a) < proporcaoGastoX(b);
            });
    }
    
    /**
     * @brief Encontra a cesta com maior proporção em Y
     * @param cestas Vetor de cestas
     * @return Cesta com maior gasto proporcional em Y
     */
    CestaConsumo cestaMaiorProporcaoY(const std::vector<CestaConsumo>& cestas) const {
        if (cestas.empty()) return CestaConsumo();
        
        return *std::max_element(cestas.begin(), cestas.end(),
            [this](const CestaConsumo& a, const CestaConsumo& b) {
                return proporcaoGastoY(a) < proporcaoGastoY(b);
            });
    }
    
    // ========================================================================
    // ANÁLISE ESTATÍSTICA
    // ========================================================================
    
    /**
     * @brief Calcula o gasto médio de um conjunto de cestas
     * @param cestas Vetor de cestas
     * @return Gasto médio
     */
    double gastoMedio(const std::vector<CestaConsumo>& cestas) const {
        if (cestas.empty()) return 0.0;
        
        double soma = std::accumulate(cestas.begin(), cestas.end(), 0.0,
            [this](double acc, const CestaConsumo& c) {
                return acc + calcularGastoTotal(c);
            });
        
        return soma / cestas.size();
    }
    
    /**
     * @brief Calcula a quantidade média de X nas cestas
     * @param cestas Vetor de cestas
     * @return Quantidade média de X
     */
    double quantidadeMediaX(const std::vector<CestaConsumo>& cestas) const {
        if (cestas.empty()) return 0.0;
        
        double soma = std::accumulate(cestas.begin(), cestas.end(), 0.0,
            [](double acc, const CestaConsumo& c) {
                return acc + c.quantidadeX;
            });
        
        return soma / cestas.size();
    }
    
    /**
     * @brief Calcula a quantidade média de Y nas cestas
     * @param cestas Vetor de cestas
     * @return Quantidade média de Y
     */
    double quantidadeMediaY(const std::vector<CestaConsumo>& cestas) const {
        if (cestas.empty()) return 0.0;
        
        double soma = std::accumulate(cestas.begin(), cestas.end(), 0.0,
            [](double acc, const CestaConsumo& c) {
                return acc + c.quantidadeY;
            });
        
        return soma / cestas.size();
    }
    
    // ========================================================================
    // RELATÓRIOS
    // ========================================================================
    
    /**
     * @brief Gera um relatório detalhado de uma cesta
     * @param cesta Cesta de consumo
     * @return String com relatório
     */
    std::string relatorioCesta(const CestaConsumo& cesta) const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        
        oss << "=== ANÁLISE DA CESTA ===" << std::endl;
        if (!cesta.descricao.empty()) {
            oss << "Descrição: " << cesta.descricao << std::endl;
        }
        oss << "Quantidade X:     " << cesta.quantidadeX << std::endl;
        oss << "Quantidade Y:     " << cesta.quantidadeY << std::endl;
        oss << "Gasto em X:       " << calcularGastoX(cesta) << std::endl;
        oss << "Gasto em Y:       " << calcularGastoY(cesta) << std::endl;
        oss << "Gasto Total:      " << calcularGastoTotal(cesta) << std::endl;
        oss << "Poupança:         " << calcularPoupanca(cesta) << std::endl;
        oss << "% Renda em X:     " << (proporcaoGastoX(cesta) * 100) << "%" << std::endl;
        oss << "% Renda em Y:     " << (proporcaoGastoY(cesta) * 100) << "%" << std::endl;
        oss << "Classificação:    " << classificacaoCestaParaString(classificarCesta(cesta)) << std::endl;
        
        return oss.str();
    }
    
    /**
     * @brief Gera um relatório comparativo de várias cestas
     * @param cestas Vetor de cestas
     * @return String com relatório comparativo
     */
    std::string relatorioComparativo(const std::vector<CestaConsumo>& cestas) const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        
        oss << "=== RELATÓRIO COMPARATIVO ===" << std::endl;
        oss << "Total de cestas: " << cestas.size() << std::endl;
        oss << "Gasto médio:     " << gastoMedio(cestas) << std::endl;
        oss << "Média X:         " << quantidadeMediaX(cestas) << std::endl;
        oss << "Média Y:         " << quantidadeMediaY(cestas) << std::endl;
        oss << std::endl;
        
        oss << "--- CESTAS ---" << std::endl;
        for (size_t i = 0; i < cestas.size(); ++i) {
            const auto& c = cestas[i];
            oss << (i + 1) << ". (" << c.quantidadeX << ", " << c.quantidadeY << ") - "
                << "Gasto: " << calcularGastoTotal(c) << " - "
                << classificacaoCestaParaString(classificarCesta(c)) << std::endl;
        }
        
        return oss.str();
    }
    
    // ========================================================================
    // GETTERS
    // ========================================================================
    
    const ParametrosOrcamento& getParametros() const { return params_; }
    const RestricaoOrcamentaria& getRestricao() const { return restricao_; }
};

} // namespace orcamento

#endif // ANALISE_CONSUMO_HPP
