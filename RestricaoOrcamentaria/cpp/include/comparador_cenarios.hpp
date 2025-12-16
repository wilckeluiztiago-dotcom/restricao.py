/**
 * @file comparador_cenarios.hpp
 * @brief Comparação entre diferentes cenários econômicos
 * @author Sistema de Análise Econômica
 * @version 1.0
 * 
 * Permite criar, gerenciar e comparar múltiplos cenários econômicos
 * com diferentes parâmetros de preços e renda.
 */

#ifndef COMPARADOR_CENARIOS_HPP
#define COMPARADOR_CENARIOS_HPP

#include "tipos.hpp"
#include "restricao_orcamentaria.hpp"
#include "otimizador_utilidade.hpp"
#include "elasticidade.hpp"
#include <vector>
#include <map>
#include <algorithm>

namespace orcamento {

/**
 * @class ComparadorCenarios
 * @brief Classe para gerenciar e comparar cenários econômicos
 */
class ComparadorCenarios {
private:
    std::vector<Cenario> cenarios_;
    ParametrosUtilidade paramsUtilPadrao_;
    
public:
    // ========================================================================
    // CONSTRUTORES
    // ========================================================================
    
    ComparadorCenarios() : paramsUtilPadrao_() {}
    
    explicit ComparadorCenarios(const ParametrosUtilidade& paramsUtil)
        : paramsUtilPadrao_(paramsUtil) {}
    
    // ========================================================================
    // GERENCIAMENTO DE CENÁRIOS
    // ========================================================================
    
    /**
     * @brief Cria um novo cenário
     * @param nome Nome do cenário
     * @param px Preço de X
     * @param py Preço de Y
     * @param renda Renda
     * @return Índice do cenário criado
     */
    size_t criarCenario(const std::string& nome, double px, double py, double renda) {
        ParametrosOrcamento params(px, py, renda);
        Cenario cenario(nome, params, paramsUtilPadrao_);
        
        // Calcular resultado
        OtimizadorUtilidade otim(params, paramsUtilPadrao_);
        cenario.resultado = otim.analisarCompleto();
        
        cenarios_.push_back(cenario);
        return cenarios_.size() - 1;
    }
    
    /**
     * @brief Cria cenário a partir de parâmetros
     * @param nome Nome do cenário
     * @param params Parâmetros orçamentários
     * @return Índice do cenário criado
     */
    size_t criarCenario(const std::string& nome, const ParametrosOrcamento& params) {
        return criarCenario(nome, params.precoX, params.precoY, params.renda);
    }
    
    /**
     * @brief Remove um cenário
     * @param indice Índice do cenário
     */
    void removerCenario(size_t indice) {
        if (indice < cenarios_.size()) {
            cenarios_.erase(cenarios_.begin() + indice);
        }
    }
    
    /**
     * @brief Limpa todos os cenários
     */
    void limparCenarios() {
        cenarios_.clear();
    }
    
    /**
     * @brief Obtém um cenário por índice
     */
    const Cenario& getCenario(size_t indice) const {
        if (indice >= cenarios_.size()) {
            throw std::out_of_range("Índice de cenário inválido");
        }
        return cenarios_[indice];
    }
    
    /**
     * @brief Obtém todos os cenários
     */
    const std::vector<Cenario>& getCenarios() const {
        return cenarios_;
    }
    
    /**
     * @brief Número de cenários
     */
    size_t numCenarios() const {
        return cenarios_.size();
    }
    
    // ========================================================================
    // COMPARAÇÃO DE CENÁRIOS
    // ========================================================================
    
    /**
     * @brief Compara dois cenários
     * @param indice1 Índice do primeiro cenário
     * @param indice2 Índice do segundo cenário
     * @return Estrutura com comparação
     */
    ComparacaoCenarios compararCenarios(size_t indice1, size_t indice2) const {
        if (indice1 >= cenarios_.size() || indice2 >= cenarios_.size()) {
            throw std::out_of_range("Índice de cenário inválido");
        }
        
        const Cenario& c1 = cenarios_[indice1];
        const Cenario& c2 = cenarios_[indice2];
        
        return compararCenarios(c1, c2);
    }
    
    /**
     * @brief Compara dois cenários diretamente
     */
    ComparacaoCenarios compararCenarios(const Cenario& c1, const Cenario& c2) const {
        ComparacaoCenarios comp;
        comp.nomeCenario1 = c1.nome;
        comp.nomeCenario2 = c2.nome;
        
        // Variações percentuais
        comp.variacaoXOtimo = variacaoPercentual(c1.resultado.xOtimo, c2.resultado.xOtimo);
        comp.variacaoYOtimo = variacaoPercentual(c1.resultado.yOtimo, c2.resultado.yOtimo);
        comp.variacaoUtilidade = variacaoPercentual(c1.resultado.utilidadeMaxima, 
                                                     c2.resultado.utilidadeMaxima);
        comp.variacaoGastoX = variacaoPercentual(c1.resultado.gastoX, c2.resultado.gastoX);
        comp.variacaoGastoY = variacaoPercentual(c1.resultado.gastoY, c2.resultado.gastoY);
        comp.variacaoTMS = variacaoPercentual(c1.resultado.taxaMarginalSubstituicao,
                                              c2.resultado.taxaMarginalSubstituicao);
        
        // Diferenças absolutas
        comp.diferencaRenda = c2.parametros.renda - c1.parametros.renda;
        comp.diferencaPrecoX = c2.parametros.precoX - c1.parametros.precoX;
        comp.diferencaPrecoY = c2.parametros.precoY - c1.parametros.precoY;
        
        return comp;
    }
    
    // ========================================================================
    // SIMULAÇÕES
    // ========================================================================
    
    /**
     * @brief Simula variação de preço de X
     * @param indiceCenarioBase Cenário base
     * @param deltaPercentual Variação percentual do preço
     * @return Índice do novo cenário
     */
    size_t simularVariacaoPrecoX(size_t indiceCenarioBase, double deltaPercentual) {
        const Cenario& base = getCenario(indiceCenarioBase);
        
        double novoPrecoX = base.parametros.precoX * (1 + deltaPercentual / 100.0);
        std::string nome = base.nome + " (Px " + 
                          (deltaPercentual > 0 ? "+" : "") + 
                          formatarNumero(deltaPercentual) + "%)";
        
        return criarCenario(nome, novoPrecoX, base.parametros.precoY, base.parametros.renda);
    }
    
    /**
     * @brief Simula variação de preço de Y
     */
    size_t simularVariacaoPrecoY(size_t indiceCenarioBase, double deltaPercentual) {
        const Cenario& base = getCenario(indiceCenarioBase);
        
        double novoPrecoY = base.parametros.precoY * (1 + deltaPercentual / 100.0);
        std::string nome = base.nome + " (Py " + 
                          (deltaPercentual > 0 ? "+" : "") + 
                          formatarNumero(deltaPercentual) + "%)";
        
        return criarCenario(nome, base.parametros.precoX, novoPrecoY, base.parametros.renda);
    }
    
    /**
     * @brief Simula variação de renda
     */
    size_t simularVariacaoRenda(size_t indiceCenarioBase, double deltaPercentual) {
        const Cenario& base = getCenario(indiceCenarioBase);
        
        double novaRenda = base.parametros.renda * (1 + deltaPercentual / 100.0);
        std::string nome = base.nome + " (Renda " + 
                          (deltaPercentual > 0 ? "+" : "") + 
                          formatarNumero(deltaPercentual) + "%)";
        
        return criarCenario(nome, base.parametros.precoX, base.parametros.precoY, novaRenda);
    }
    
    /**
     * @brief Simula inflação (aumento proporcional de preços)
     * @param indiceCenarioBase Cenário base
     * @param taxaInflacao Taxa de inflação em %
     * @param rendaReajustada Se a renda também é reajustada
     * @return Índice do novo cenário
     */
    size_t simularInflacao(size_t indiceCenarioBase, double taxaInflacao, 
                           bool rendaReajustada = false) {
        const Cenario& base = getCenario(indiceCenarioBase);
        
        double fator = 1 + taxaInflacao / 100.0;
        double novoPrecoX = base.parametros.precoX * fator;
        double novoPrecoY = base.parametros.precoY * fator;
        double novaRenda = rendaReajustada ? base.parametros.renda * fator : base.parametros.renda;
        
        std::string nome = base.nome + " (Inflação " + formatarNumero(taxaInflacao) + "%" +
                          (rendaReajustada ? ", renda reajustada" : "") + ")";
        
        return criarCenario(nome, novoPrecoX, novoPrecoY, novaRenda);
    }
    
    /**
     * @brief Gera série de cenários com variação gradual de um parâmetro
     * @param indiceCenarioBase Cenário base
     * @param parametro 'X', 'Y' ou 'I' (renda)
     * @param deltaMin Variação mínima (%)
     * @param deltaMax Variação máxima (%)
     * @param passos Número de cenários a gerar
     * @return Vetor de índices dos cenários criados
     */
    std::vector<size_t> gerarSerie(size_t indiceCenarioBase, char parametro,
                                    double deltaMin, double deltaMax, int passos) {
        std::vector<size_t> indices;
        double passo = (deltaMax - deltaMin) / (passos - 1);
        
        for (int i = 0; i < passos; ++i) {
            double delta = deltaMin + i * passo;
            size_t idx;
            
            switch (parametro) {
                case 'X': case 'x':
                    idx = simularVariacaoPrecoX(indiceCenarioBase, delta);
                    break;
                case 'Y': case 'y':
                    idx = simularVariacaoPrecoY(indiceCenarioBase, delta);
                    break;
                case 'I': case 'i': case 'R': case 'r':
                    idx = simularVariacaoRenda(indiceCenarioBase, delta);
                    break;
                default:
                    continue;
            }
            
            indices.push_back(idx);
        }
        
        return indices;
    }
    
    // ========================================================================
    // RELATÓRIOS
    // ========================================================================
    
    /**
     * @brief Gera relatório de um cenário
     */
    std::string relatorioCenario(size_t indice) const {
        const Cenario& c = getCenario(indice);
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        
        oss << "=== CENÁRIO: " << c.nome << " ===" << std::endl;
        oss << std::endl;
        oss << "--- PARÂMETROS ---" << std::endl;
        oss << "Preço X (Px): " << c.parametros.precoX << std::endl;
        oss << "Preço Y (Py): " << c.parametros.precoY << std::endl;
        oss << "Renda (I):    " << c.parametros.renda << std::endl;
        oss << std::endl;
        oss << "--- RESTRIÇÃO ORÇAMENTÁRIA ---" << std::endl;
        oss << "Equação:      " << c.parametros.precoX << "*X + " 
            << c.parametros.precoY << "*Y = " << c.parametros.renda << std::endl;
        oss << "Intercepto X: " << c.resultado.interceptoX << std::endl;
        oss << "Intercepto Y: " << c.resultado.interceptoY << std::endl;
        oss << "Inclinação:   " << c.resultado.inclinacao << std::endl;
        oss << std::endl;
        oss << "--- CESTA ÓTIMA ---" << std::endl;
        oss << "X*:           " << c.resultado.xOtimo << std::endl;
        oss << "Y*:           " << c.resultado.yOtimo << std::endl;
        oss << "Utilidade:    " << c.resultado.utilidadeMaxima << std::endl;
        oss << "TMS:          " << c.resultado.taxaMarginalSubstituicao << std::endl;
        oss << std::endl;
        oss << "--- GASTOS ---" << std::endl;
        oss << "Gasto em X:   " << c.resultado.gastoX 
            << " (" << (c.resultado.proporcaoGastoX * 100) << "%)" << std::endl;
        oss << "Gasto em Y:   " << c.resultado.gastoY 
            << " (" << (c.resultado.proporcaoGastoY * 100) << "%)" << std::endl;
        
        return oss.str();
    }
    
    /**
     * @brief Gera relatório comparativo entre dois cenários
     */
    std::string relatorioComparativo(size_t indice1, size_t indice2) const {
        ComparacaoCenarios comp = compararCenarios(indice1, indice2);
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        
        oss << "=== COMPARAÇÃO DE CENÁRIOS ===" << std::endl;
        oss << "Cenário 1: " << comp.nomeCenario1 << std::endl;
        oss << "Cenário 2: " << comp.nomeCenario2 << std::endl;
        oss << std::endl;
        oss << "--- DIFERENÇAS ABSOLUTAS ---" << std::endl;
        oss << "Δ Renda:  " << comp.diferencaRenda << std::endl;
        oss << "Δ Preço X:" << comp.diferencaPrecoX << std::endl;
        oss << "Δ Preço Y:" << comp.diferencaPrecoY << std::endl;
        oss << std::endl;
        oss << "--- VARIAÇÕES PERCENTUAIS ---" << std::endl;
        oss << "X Ótimo:    " << (comp.variacaoXOtimo > 0 ? "+" : "") 
            << comp.variacaoXOtimo << "%" << std::endl;
        oss << "Y Ótimo:    " << (comp.variacaoYOtimo > 0 ? "+" : "") 
            << comp.variacaoYOtimo << "%" << std::endl;
        oss << "Utilidade:  " << (comp.variacaoUtilidade > 0 ? "+" : "") 
            << comp.variacaoUtilidade << "%" << std::endl;
        oss << "Gasto X:    " << (comp.variacaoGastoX > 0 ? "+" : "") 
            << comp.variacaoGastoX << "%" << std::endl;
        oss << "Gasto Y:    " << (comp.variacaoGastoY > 0 ? "+" : "") 
            << comp.variacaoGastoY << "%" << std::endl;
        
        return oss.str();
    }
    
    /**
     * @brief Gera relatório de todos os cenários
     */
    std::string relatorioGeral() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        
        oss << "=== RELATÓRIO GERAL DE CENÁRIOS ===" << std::endl;
        oss << "Total de cenários: " << cenarios_.size() << std::endl;
        oss << std::endl;
        
        // Cabeçalho da tabela
        oss << std::setw(20) << "Nome" << " | "
            << std::setw(10) << "Px" << " | "
            << std::setw(10) << "Py" << " | "
            << std::setw(10) << "Renda" << " | "
            << std::setw(10) << "X*" << " | "
            << std::setw(10) << "Y*" << " | "
            << std::setw(12) << "Utilidade" << std::endl;
        oss << std::string(100, '-') << std::endl;
        
        for (const auto& c : cenarios_) {
            oss << std::setw(20) << c.nome.substr(0, 20) << " | "
                << std::setw(10) << c.parametros.precoX << " | "
                << std::setw(10) << c.parametros.precoY << " | "
                << std::setw(10) << c.parametros.renda << " | "
                << std::setw(10) << c.resultado.xOtimo << " | "
                << std::setw(10) << c.resultado.yOtimo << " | "
                << std::setw(12) << c.resultado.utilidadeMaxima << std::endl;
        }
        
        return oss.str();
    }
    
    // ========================================================================
    // EXPORTAÇÃO
    // ========================================================================
    
    /**
     * @brief Exporta cenários para CSV
     */
    std::string exportarCSV() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        
        // Cabeçalho
        oss << "Nome,Px,Py,Renda,InterceptoX,InterceptoY,Inclinacao,"
            << "XOtimo,YOtimo,Utilidade,GastoX,GastoY,TMS" << std::endl;
        
        // Dados
        for (const auto& c : cenarios_) {
            oss << "\"" << c.nome << "\","
                << c.parametros.precoX << ","
                << c.parametros.precoY << ","
                << c.parametros.renda << ","
                << c.resultado.interceptoX << ","
                << c.resultado.interceptoY << ","
                << c.resultado.inclinacao << ","
                << c.resultado.xOtimo << ","
                << c.resultado.yOtimo << ","
                << c.resultado.utilidadeMaxima << ","
                << c.resultado.gastoX << ","
                << c.resultado.gastoY << ","
                << c.resultado.taxaMarginalSubstituicao << std::endl;
        }
        
        return oss.str();
    }
    
    /**
     * @brief Exporta dados para plotagem
     * @return Mapa com vetores de dados
     */
    std::map<std::string, std::vector<double>> exportarParaPlot() const {
        std::map<std::string, std::vector<double>> dados;
        
        for (const auto& c : cenarios_) {
            dados["Px"].push_back(c.parametros.precoX);
            dados["Py"].push_back(c.parametros.precoY);
            dados["Renda"].push_back(c.parametros.renda);
            dados["XOtimo"].push_back(c.resultado.xOtimo);
            dados["YOtimo"].push_back(c.resultado.yOtimo);
            dados["Utilidade"].push_back(c.resultado.utilidadeMaxima);
        }
        
        return dados;
    }
};

} // namespace orcamento

#endif // COMPARADOR_CENARIOS_HPP
