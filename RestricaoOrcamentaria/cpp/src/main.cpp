/**
 * @file main.cpp
 * @brief Programa principal para teste do núcleo de restrição orçamentária
 * @author Sistema de Análise Econômica
 * @version 1.0
 */

#include <iostream>
#include <iomanip>
#include "../include/tipos.hpp"
#include "../include/restricao_orcamentaria.hpp"
#include "../include/analise_consumo.hpp"
#include "../include/otimizador_utilidade.hpp"
#include "../include/elasticidade.hpp"
#include "../include/comparador_cenarios.hpp"

using namespace orcamento;

void linhaHorizontal() {
    std::cout << std::string(70, '=') << std::endl;
}

void mostrarResultados() {
    std::cout << std::fixed << std::setprecision(PRECISAO_DIGITOS);
    
    linhaHorizontal();
    std::cout << "MODELO DE RESTRIÇÃO ORÇAMENTÁRIA - RESULTADOS NUMÉRICOS" << std::endl;
    linhaHorizontal();
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 1: Cálculos Básicos
    // ========================================================================
    std::cout << ">>> EXEMPLO 1: Cálculos Básicos" << std::endl;
    std::cout << "Parâmetros: Px = 10.00, Py = 20.00, I = 200.00" << std::endl;
    std::cout << std::endl;
    
    RestricaoOrcamentaria restricao(10.0, 20.0, 200.0);
    
    std::cout << "Equação: " << restricao.equacaoString() << std::endl;
    std::cout << "Intercepto X (I/Px):     " << restricao.interceptoX() << std::endl;
    std::cout << "Intercepto Y (I/Py):     " << restricao.interceptoY() << std::endl;
    std::cout << "Inclinação (-Px/Py):     " << restricao.inclinacao() << std::endl;
    std::cout << "Preço Relativo (Px/Py):  " << restricao.precoRelativo() << std::endl;
    std::cout << "Área Conj. Orçamentário: " << restricao.areaConjuntoOrcamentario() << std::endl;
    std::cout << std::endl;
    
    // Ponto médio
    CestaConsumo meio = restricao.pontoMedio();
    std::cout << "Ponto Médio: (" << meio.quantidadeX << ", " << meio.quantidadeY << ")" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 2: Análise de Cestas
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> EXEMPLO 2: Análise de Cestas de Consumo" << std::endl;
    std::cout << std::endl;
    
    AnaliseConsumo analise(10.0, 20.0, 200.0);
    
    CestaConsumo cestaViavel(8.0, 4.0, "Cesta Viável");
    CestaConsumo cestaFronteira(10.0, 5.0, "Cesta na Fronteira");
    CestaConsumo cestaInviavel(15.0, 8.0, "Cesta Inviável");
    
    std::cout << "Cesta 1: X=" << cestaViavel.quantidadeX << ", Y=" << cestaViavel.quantidadeY << std::endl;
    std::cout << "  Gasto Total: " << analise.calcularGastoTotal(cestaViavel) << std::endl;
    std::cout << "  Poupança:    " << analise.calcularPoupanca(cestaViavel) << std::endl;
    std::cout << "  Classificação: " << classificacaoCestaParaString(analise.classificarCesta(cestaViavel)) << std::endl;
    std::cout << std::endl;
    
    std::cout << "Cesta 2: X=" << cestaFronteira.quantidadeX << ", Y=" << cestaFronteira.quantidadeY << std::endl;
    std::cout << "  Gasto Total: " << analise.calcularGastoTotal(cestaFronteira) << std::endl;
    std::cout << "  Poupança:    " << analise.calcularPoupanca(cestaFronteira) << std::endl;
    std::cout << "  Classificação: " << classificacaoCestaParaString(analise.classificarCesta(cestaFronteira)) << std::endl;
    std::cout << std::endl;
    
    std::cout << "Cesta 3: X=" << cestaInviavel.quantidadeX << ", Y=" << cestaInviavel.quantidadeY << std::endl;
    std::cout << "  Gasto Total: " << analise.calcularGastoTotal(cestaInviavel) << std::endl;
    std::cout << "  Déficit:     " << (analise.calcularGastoTotal(cestaInviavel) - 200.0) << std::endl;
    std::cout << "  Classificação: " << classificacaoCestaParaString(analise.classificarCesta(cestaInviavel)) << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 3: Otimização Cobb-Douglas
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> EXEMPLO 3: Otimização com Cobb-Douglas (α = 0.5)" << std::endl;
    std::cout << "Função: U = X^0.5 * Y^0.5" << std::endl;
    std::cout << std::endl;
    
    OtimizadorUtilidade otimizador(10.0, 20.0, 200.0, TipoUtilidade::COBB_DOUGLAS, 0.5);
    
    CestaConsumo otima = otimizador.encontrarCestaOtima();
    double utilidade = otimizador.calcularUtilidade(otima);
    double tms = otimizador.calcularTMS(otima.quantidadeX, otima.quantidadeY);
    
    std::cout << "Cesta Ótima:" << std::endl;
    std::cout << "  X* = " << otima.quantidadeX << std::endl;
    std::cout << "  Y* = " << otima.quantidadeY << std::endl;
    std::cout << "  U* = " << utilidade << std::endl;
    std::cout << "  TMS = " << tms << std::endl;
    std::cout << std::endl;
    
    // Verificação analítica
    std::cout << "Verificação Analítica:" << std::endl;
    std::cout << "  X* = α*I/Px = 0.5*200/10 = " << (0.5 * 200 / 10) << std::endl;
    std::cout << "  Y* = (1-α)*I/Py = 0.5*200/20 = " << (0.5 * 200 / 20) << std::endl;
    std::cout << "  On Budget: Px*X + Py*Y = " << (10*otima.quantidadeX + 20*otima.quantidadeY) << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 4: Diferentes Funções de Utilidade
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> EXEMPLO 4: Comparação de Funções de Utilidade" << std::endl;
    std::cout << std::endl;
    
    // Cobb-Douglas com α = 0.3
    OtimizadorUtilidade otimCD(10.0, 20.0, 200.0, TipoUtilidade::COBB_DOUGLAS, 0.3);
    CestaConsumo otimaCD = otimCD.encontrarCestaOtima();
    std::cout << "Cobb-Douglas (α=0.3):" << std::endl;
    std::cout << "  X* = " << otimaCD.quantidadeX << ", Y* = " << otimaCD.quantidadeY << std::endl;
    std::cout << "  U* = " << otimCD.calcularUtilidade(otimaCD) << std::endl;
    std::cout << std::endl;
    
    // Quase-Linear
    OtimizadorUtilidade otimQL(10.0, 20.0, 200.0, TipoUtilidade::QUASI_LINEAR);
    CestaConsumo otimaQL = otimQL.encontrarCestaOtima();
    std::cout << "Quase-Linear (U = X + ln(Y)):" << std::endl;
    std::cout << "  X* = " << otimaQL.quantidadeX << ", Y* = " << otimaQL.quantidadeY << std::endl;
    std::cout << "  U* = " << otimQL.calcularUtilidade(otimaQL) << std::endl;
    std::cout << std::endl;
    
    // Leontief
    ParametrosUtilidade paramsLeontief(TipoUtilidade::LEONTIEF, 0.5, 1.0, 2.0);
    OtimizadorUtilidade otimLeon(ParametrosOrcamento(10.0, 20.0, 200.0), paramsLeontief);
    CestaConsumo otimaLeon = otimLeon.encontrarCestaOtima();
    std::cout << "Leontief (U = min(X/1, Y/2)):" << std::endl;
    std::cout << "  X* = " << otimaLeon.quantidadeX << ", Y* = " << otimaLeon.quantidadeY << std::endl;
    std::cout << "  U* = " << otimLeon.calcularUtilidade(otimaLeon) << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 5: Elasticidades
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> EXEMPLO 5: Análise de Elasticidades" << std::endl;
    std::cout << std::endl;
    
    Elasticidade elast(ParametrosOrcamento(10.0, 20.0, 200.0));
    ResultadoElasticidade resElast = elast.analisarElasticidades();
    
    std::cout << "Elasticidade-Renda X:   " << resElast.elasticidadeRendaX << std::endl;
    std::cout << "Elasticidade-Renda Y:   " << resElast.elasticidadeRendaY << std::endl;
    std::cout << "Elasticidade-Preço X:   " << resElast.elasticidadePrecoX << std::endl;
    std::cout << "Elasticidade-Preço Y:   " << resElast.elasticidadePrecoY << std::endl;
    std::cout << "Elasticidade Cruzada:   " << resElast.elasticidadeCruzadaXY << std::endl;
    std::cout << std::endl;
    
    std::cout << "Decomposição de Slutsky (X):" << std::endl;
    std::cout << "  Efeito Substituição: " << resElast.efeitoSubstituicaoX << std::endl;
    std::cout << "  Efeito Renda:        " << resElast.efeitoRendaX << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 6: Comparação de Cenários
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> EXEMPLO 6: Comparação de Cenários" << std::endl;
    std::cout << std::endl;
    
    ComparadorCenarios comparador;
    
    size_t idx1 = comparador.criarCenario("Cenário Base", 10.0, 20.0, 200.0);
    size_t idx2 = comparador.simularVariacaoRenda(idx1, 20.0);  // +20% renda
    size_t idx3 = comparador.simularVariacaoPrecoX(idx1, 10.0); // +10% preço X
    size_t idx4 = comparador.simularInflacao(idx1, 5.0, false); // 5% inflação sem ajuste
    size_t idx5 = comparador.simularInflacao(idx1, 5.0, true);  // 5% inflação com ajuste
    
    std::cout << comparador.relatorioGeral() << std::endl;
    
    std::cout << "Comparação: Base vs Aumento de Renda (+20%):" << std::endl;
    ComparacaoCenarios comp = comparador.compararCenarios(idx1, idx2);
    std::cout << "  Variação X*: " << comp.variacaoXOtimo << "%" << std::endl;
    std::cout << "  Variação Y*: " << comp.variacaoYOtimo << "%" << std::endl;
    std::cout << "  Variação Utilidade: " << comp.variacaoUtilidade << "%" << std::endl;
    std::cout << std::endl;
    
    // ========================================================================
    // EXEMPLO 7: Análise Completa
    // ========================================================================
    linhaHorizontal();
    std::cout << ">>> EXEMPLO 7: Análise Completa" << std::endl;
    std::cout << std::endl;
    
    ResultadoAnalise resultado = otimizador.analisarCompleto();
    std::cout << resultado.toString() << std::endl;
    
    std::cout << "Detalhes adicionais:" << std::endl;
    std::cout << "  Gasto X:      " << resultado.gastoX << " (" 
              << (resultado.proporcaoGastoX * 100) << "%)" << std::endl;
    std::cout << "  Gasto Y:      " << resultado.gastoY << " (" 
              << (resultado.proporcaoGastoY * 100) << "%)" << std::endl;
    std::cout << "  Gasto Total:  " << resultado.gastoTotal << std::endl;
    std::cout << "  Poupança:     " << resultado.poupanca << std::endl;
    std::cout << std::endl;
    
    linhaHorizontal();
    std::cout << "FIM DOS RESULTADOS NUMÉRICOS" << std::endl;
    linhaHorizontal();
}

int main() {
    try {
        mostrarResultados();
    } catch (const std::exception& e) {
        std::cerr << "Erro: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
