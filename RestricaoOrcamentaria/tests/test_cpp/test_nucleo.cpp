/**
 * @file test_nucleo.cpp
 * @brief Testes do núcleo matemático de restrição orçamentária
 */

#include <iostream>
#include <cmath>
#include <cassert>
#include <iomanip>
#include "../cpp/include/tipos.hpp"
#include "../cpp/include/restricao_orcamentaria.hpp"
#include "../cpp/include/analise_consumo.hpp"
#include "../cpp/include/otimizador_utilidade.hpp"
#include "../cpp/include/elasticidade.hpp"
#include "../cpp/include/comparador_cenarios.hpp"

using namespace orcamento;

// Tolerância para comparações
const double TOL = 1e-4;

// Macro para verificação
#define CHECK(cond, msg) \
    if (!(cond)) { \
        std::cerr << "FALHOU: " << msg << std::endl; \
        return false; \
    }

#define CHECK_APPROX(a, b, msg) \
    if (std::abs((a) - (b)) > TOL) { \
        std::cerr << "FALHOU: " << msg << " (esperado: " << (b) << ", obtido: " << (a) << ")" << std::endl; \
        return false; \
    }

// ============================================================================
// TESTES
// ============================================================================

bool testeRestricaoOrcamentariaBasica() {
    std::cout << "Teste: Restrição Orçamentária Básica... ";
    
    // Px = 10, Py = 20, I = 200
    RestricaoOrcamentaria r(10.0, 20.0, 200.0);
    
    // Interceptos
    CHECK_APPROX(r.interceptoX(), 20.0, "Intercepto X");
    CHECK_APPROX(r.interceptoY(), 10.0, "Intercepto Y");
    
    // Inclinação
    CHECK_APPROX(r.inclinacao(), -0.5, "Inclinação");
    
    // Preço relativo
    CHECK_APPROX(r.precoRelativo(), 0.5, "Preço Relativo");
    
    // Cálculo de Y dado X
    CHECK_APPROX(r.calcularQuantidadeY(0), 10.0, "Y quando X=0");
    CHECK_APPROX(r.calcularQuantidadeY(10), 5.0, "Y quando X=10");
    CHECK_APPROX(r.calcularQuantidadeY(20), 0.0, "Y quando X=20");
    
    // Cálculo de X dado Y
    CHECK_APPROX(r.calcularQuantidadeX(0), 20.0, "X quando Y=0");
    CHECK_APPROX(r.calcularQuantidadeX(5), 10.0, "X quando Y=5");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeClassificacaoCestas() {
    std::cout << "Teste: Classificação de Cestas... ";
    
    RestricaoOrcamentaria r(10.0, 20.0, 200.0);
    
    // Cesta viável (dentro do orçamento)
    CestaConsumo viavel(8.0, 4.0);
    CHECK(r.cestaViavel(viavel), "Cesta viável deveria ser viável");
    CHECK(!r.cestaExatamenteNaFronteira(viavel), "Cesta viável não deve estar na fronteira");
    
    // Cesta na fronteira
    CestaConsumo fronteira(10.0, 5.0);
    CHECK(r.cestaViavel(fronteira), "Cesta na fronteira é viável");
    CHECK(r.cestaExatamenteNaFronteira(fronteira), "Cesta deveria estar na fronteira");
    
    // Cesta inviável
    CestaConsumo inviavel(15.0, 8.0);
    CHECK(!r.cestaViavel(inviavel), "Cesta inviável não deveria ser viável");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeAnaliseConsumo() {
    std::cout << "Teste: Análise de Consumo... ";
    
    AnaliseConsumo a(10.0, 20.0, 200.0);
    
    CestaConsumo cesta(8.0, 4.0);
    
    // Gastos
    CHECK_APPROX(a.calcularGastoX(cesta), 80.0, "Gasto X");
    CHECK_APPROX(a.calcularGastoY(cesta), 80.0, "Gasto Y");
    CHECK_APPROX(a.calcularGastoTotal(cesta), 160.0, "Gasto Total");
    CHECK_APPROX(a.calcularPoupanca(cesta), 40.0, "Poupança");
    
    // Proporções
    CHECK_APPROX(a.proporcaoGastoX(cesta), 0.4, "Proporção X");
    CHECK_APPROX(a.proporcaoGastoY(cesta), 0.4, "Proporção Y");
    CHECK_APPROX(a.proporcaoPoupanca(cesta), 0.2, "Proporção Poupança");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeOtimizacaoCobbDouglas() {
    std::cout << "Teste: Otimização Cobb-Douglas... ";
    
    // α = 0.5, Px = 10, Py = 20, I = 200
    // X* = α*I/Px = 0.5*200/10 = 10
    // Y* = (1-α)*I/Py = 0.5*200/20 = 5
    
    OtimizadorUtilidade o(10.0, 20.0, 200.0, TipoUtilidade::COBB_DOUGLAS, 0.5);
    CestaConsumo otima = o.encontrarCestaOtima();
    
    CHECK_APPROX(otima.quantidadeX, 10.0, "X ótimo");
    CHECK_APPROX(otima.quantidadeY, 5.0, "Y ótimo");
    
    // Utilidade
    double util = o.calcularUtilidade(otima);
    CHECK_APPROX(util, std::sqrt(10.0 * 5.0), "Utilidade máxima");
    
    // TMS no ponto ótimo deve igualar preço relativo
    double tms = o.calcularTMS(otima.quantidadeX, otima.quantidadeY);
    CHECK_APPROX(tms, 0.5, "TMS = Px/Py");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeOtimizacaoCobbDouglasAlpha() {
    std::cout << "Teste: Cobb-Douglas com α = 0.3... ";
    
    // α = 0.3, Px = 10, Py = 20, I = 200
    // X* = 0.3*200/10 = 6
    // Y* = 0.7*200/20 = 7
    
    OtimizadorUtilidade o(10.0, 20.0, 200.0, TipoUtilidade::COBB_DOUGLAS, 0.3);
    CestaConsumo otima = o.encontrarCestaOtima();
    
    CHECK_APPROX(otima.quantidadeX, 6.0, "X ótimo (α=0.3)");
    CHECK_APPROX(otima.quantidadeY, 7.0, "Y ótimo (α=0.3)");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeOtimizacaoLeontief() {
    std::cout << "Teste: Otimização Leontief... ";
    
    // U = min(X/1, Y/2), Px = 10, Py = 20, I = 200
    // Condição: X/1 = Y/2 → X = Y/2
    // Restrição: 10*X + 20*Y = 200
    // Substituindo: 10*(Y/2) + 20*Y = 200 → 5Y + 20Y = 200 → Y = 8
    // X = 8/2 = 4 -> ERRADO, refazer
    // X = Y/2 → Y = 2X
    // 10X + 20*2X = 200 → 10X + 40X = 200 → 50X = 200 → X = 4
    // Y = 8
    
    ParametrosUtilidade params(TipoUtilidade::LEONTIEF, 0.5, 1.0, 2.0);
    OtimizadorUtilidade o(ParametrosOrcamento(10.0, 20.0, 200.0), params);
    CestaConsumo otima = o.encontrarCestaOtima();
    
    CHECK_APPROX(otima.quantidadeX, 4.0, "X ótimo Leontief");
    CHECK_APPROX(otima.quantidadeY, 8.0, "Y ótimo Leontief");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeElasticidades() {
    std::cout << "Teste: Elasticidades... ";
    
    Elasticidade e(ParametrosOrcamento(10.0, 20.0, 200.0));
    
    // Para Cobb-Douglas, elasticidade-renda = 1
    CHECK_APPROX(e.elasticidadeRendaX(), 1.0, "Elasticidade-Renda X");
    CHECK_APPROX(e.elasticidadeRendaY(), 1.0, "Elasticidade-Renda Y");
    
    // Elasticidade-preço própria = -1
    CHECK_APPROX(e.elasticidadePrecoX(), -1.0, "Elasticidade-Preço X");
    CHECK_APPROX(e.elasticidadePrecoY(), -1.0, "Elasticidade-Preço Y");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeComparadorCenarios() {
    std::cout << "Teste: Comparador de Cenários... ";
    
    ComparadorCenarios comp;
    
    size_t idx1 = comp.criarCenario("Base", 10.0, 20.0, 200.0);
    size_t idx2 = comp.criarCenario("Renda Alta", 10.0, 20.0, 300.0);
    
    CHECK(comp.numCenarios() == 2, "Número de cenários");
    
    ComparacaoCenarios c = comp.compararCenarios(idx1, idx2);
    CHECK_APPROX(c.diferencaRenda, 100.0, "Diferença de renda");
    
    // Com renda 50% maior, X e Y também aumentam 50% (Cobb-Douglas)
    CHECK_APPROX(c.variacaoXOtimo, 50.0, "Variação X");
    CHECK_APPROX(c.variacaoYOtimo, 50.0, "Variação Y");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testePrecisaoDigitos() {
    std::cout << "Teste: Precisão de 5 Dígitos... ";
    
    RestricaoOrcamentaria r(10.0, 20.0, 200.0);
    std::string str = formatarNumero(r.interceptoX());
    
    // Verificar formato
    CHECK(str == "20.00000", "Formato de 5 dígitos");
    
    // Outro valor
    OtimizadorUtilidade o(10.0, 20.0, 200.0, TipoUtilidade::COBB_DOUGLAS, 0.5);
    CestaConsumo otima = o.encontrarCestaOtima();
    double util = o.calcularUtilidade(otima);
    
    std::string strUtil = formatarNumero(util);
    // sqrt(50) ≈ 7.07107
    CHECK(strUtil.length() >= 7, "Comprimento mínimo da string formatada");
    CHECK(strUtil.find('.') != std::string::npos, "Ponto decimal presente");
    
    std::cout << "OK" << std::endl;
    return true;
}

bool testeAreaConjuntoOrcamentario() {
    std::cout << "Teste: Área do Conjunto Orçamentário... ";
    
    RestricaoOrcamentaria r(10.0, 20.0, 200.0);
    
    // Área = (1/2) * (I/Px) * (I/Py) = 0.5 * 20 * 10 = 100
    CHECK_APPROX(r.areaConjuntoOrcamentario(), 100.0, "Área");
    
    std::cout << "OK" << std::endl;
    return true;
}

// ============================================================================
// MAIN
// ============================================================================

int main() {
    std::cout << std::fixed << std::setprecision(PRECISAO_DIGITOS);
    std::cout << "========================================" << std::endl;
    std::cout << "TESTES DO NÚCLEO MATEMÁTICO" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    int passou = 0;
    int total = 0;
    
    auto executarTeste = [&](bool (*teste)()) {
        total++;
        if (teste()) {
            passou++;
        }
    };
    
    executarTeste(testeRestricaoOrcamentariaBasica);
    executarTeste(testeClassificacaoCestas);
    executarTeste(testeAnaliseConsumo);
    executarTeste(testeOtimizacaoCobbDouglas);
    executarTeste(testeOtimizacaoCobbDouglasAlpha);
    executarTeste(testeOtimizacaoLeontief);
    executarTeste(testeElasticidades);
    executarTeste(testeComparadorCenarios);
    executarTeste(testePrecisaoDigitos);
    executarTeste(testeAreaConjuntoOrcamentario);
    
    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "RESULTADO: " << passou << "/" << total << " testes passaram" << std::endl;
    std::cout << "========================================" << std::endl;
    
    return (passou == total) ? 0 : 1;
}
