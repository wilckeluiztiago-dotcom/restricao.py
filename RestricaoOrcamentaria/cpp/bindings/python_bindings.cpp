/**
 * @file python_bindings.cpp
 * @brief Bindings Python usando pybind11 para o núcleo de restrição orçamentária
 * @author Sistema de Análise Econômica
 * @version 1.0
 */

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/operators.h>

#include "../include/tipos.hpp"
#include "../include/restricao_orcamentaria.hpp"
#include "../include/analise_consumo.hpp"
#include "../include/otimizador_utilidade.hpp"
#include "../include/elasticidade.hpp"
#include "../include/comparador_cenarios.hpp"

namespace py = pybind11;
using namespace orcamento;

PYBIND11_MODULE(nucleo_orcamento, m) {
    m.doc() = "Núcleo matemático para análise de Restrição Orçamentária";
    
    // ========================================================================
    // ENUMERAÇÕES
    // ========================================================================
    
    py::enum_<TipoUtilidade>(m, "TipoUtilidade", "Tipos de funções de utilidade")
        .value("COBB_DOUGLAS", TipoUtilidade::COBB_DOUGLAS, "U = X^α * Y^(1-α)")
        .value("QUASI_LINEAR", TipoUtilidade::QUASI_LINEAR, "U = X + ln(Y)")
        .value("LEONTIEF", TipoUtilidade::LEONTIEF, "U = min(X/a, Y/b)")
        .value("CES", TipoUtilidade::CES, "Constant Elasticity of Substitution")
        .value("LINEAR", TipoUtilidade::LINEAR, "U = aX + bY")
        .export_values();
    
    py::enum_<ClassificacaoCesta>(m, "ClassificacaoCesta", "Classificação de cestas")
        .value("VIAVEL", ClassificacaoCesta::VIAVEL)
        .value("INVIAVEL", ClassificacaoCesta::INVIAVEL)
        .value("OTIMA", ClassificacaoCesta::OTIMA)
        .value("NA_FRONTEIRA", ClassificacaoCesta::NA_FRONTEIRA)
        .export_values();
    
    py::enum_<TipoBem>(m, "TipoBem", "Classificação econômica de bens")
        .value("NORMAL", TipoBem::NORMAL)
        .value("INFERIOR", TipoBem::INFERIOR)
        .value("GIFFEN", TipoBem::GIFFEN)
        .value("LUXO", TipoBem::LUXO)
        .value("NECESSIDADE", TipoBem::NECESSIDADE)
        .export_values();
    
    // ========================================================================
    // ESTRUTURAS DE DADOS
    // ========================================================================
    
    py::class_<CestaConsumo>(m, "CestaConsumo", "Cesta de consumo com dois bens")
        .def(py::init<>())
        .def(py::init<double, double, const std::string&>(),
             py::arg("x"), py::arg("y"), py::arg("descricao") = "")
        .def_readwrite("quantidadeX", &CestaConsumo::quantidadeX)
        .def_readwrite("quantidadeY", &CestaConsumo::quantidadeY)
        .def_readwrite("descricao", &CestaConsumo::descricao)
        .def("valida", &CestaConsumo::valida)
        .def("__eq__", &CestaConsumo::operator==)
        .def("__repr__", [](const CestaConsumo& c) {
            return "CestaConsumo(" + formatarNumero(c.quantidadeX) + ", " +
                   formatarNumero(c.quantidadeY) + ")";
        });
    
    py::class_<ParametrosOrcamento>(m, "ParametrosOrcamento", "Parâmetros da restrição orçamentária")
        .def(py::init<>())
        .def(py::init<double, double, double, const std::string&, const std::string&>(),
             py::arg("precoX"), py::arg("precoY"), py::arg("renda"),
             py::arg("nomeX") = "X", py::arg("nomeY") = "Y")
        .def_readwrite("precoX", &ParametrosOrcamento::precoX)
        .def_readwrite("precoY", &ParametrosOrcamento::precoY)
        .def_readwrite("renda", &ParametrosOrcamento::renda)
        .def_readwrite("nomeX", &ParametrosOrcamento::nomeX)
        .def_readwrite("nomeY", &ParametrosOrcamento::nomeY)
        .def("interceptoX", &ParametrosOrcamento::interceptoX)
        .def("interceptoY", &ParametrosOrcamento::interceptoY)
        .def("inclinacao", &ParametrosOrcamento::inclinacao)
        .def("validar", &ParametrosOrcamento::validar);
    
    py::class_<ParametrosUtilidade>(m, "ParametrosUtilidade", "Parâmetros da função de utilidade")
        .def(py::init<>())
        .def(py::init<TipoUtilidade, double, double, double, double>(),
             py::arg("tipo"), py::arg("alpha") = 0.5,
             py::arg("coefA") = 1.0, py::arg("coefB") = 1.0, py::arg("sigma") = 1.0)
        .def_readwrite("tipo", &ParametrosUtilidade::tipo)
        .def_readwrite("alpha", &ParametrosUtilidade::alpha)
        .def_readwrite("coefA", &ParametrosUtilidade::coefA)
        .def_readwrite("coefB", &ParametrosUtilidade::coefB)
        .def_readwrite("sigma", &ParametrosUtilidade::sigma);
    
    py::class_<ResultadoAnalise>(m, "ResultadoAnalise", "Resultado da análise orçamentária")
        .def(py::init<>())
        .def_readwrite("interceptoX", &ResultadoAnalise::interceptoX)
        .def_readwrite("interceptoY", &ResultadoAnalise::interceptoY)
        .def_readwrite("inclinacao", &ResultadoAnalise::inclinacao)
        .def_readwrite("xOtimo", &ResultadoAnalise::xOtimo)
        .def_readwrite("yOtimo", &ResultadoAnalise::yOtimo)
        .def_readwrite("utilidadeMaxima", &ResultadoAnalise::utilidadeMaxima)
        .def_readwrite("gastoX", &ResultadoAnalise::gastoX)
        .def_readwrite("gastoY", &ResultadoAnalise::gastoY)
        .def_readwrite("gastoTotal", &ResultadoAnalise::gastoTotal)
        .def_readwrite("poupanca", &ResultadoAnalise::poupanca)
        .def_readwrite("proporcaoGastoX", &ResultadoAnalise::proporcaoGastoX)
        .def_readwrite("proporcaoGastoY", &ResultadoAnalise::proporcaoGastoY)
        .def_readwrite("taxaMarginalSubstituicao", &ResultadoAnalise::taxaMarginalSubstituicao)
        .def_static("formatar", &ResultadoAnalise::formatar)
        .def("__str__", &ResultadoAnalise::toString);
    
    py::class_<ResultadoElasticidade>(m, "ResultadoElasticidade", "Resultado de elasticidades")
        .def(py::init<>())
        .def_readwrite("elasticidadeRendaX", &ResultadoElasticidade::elasticidadeRendaX)
        .def_readwrite("elasticidadeRendaY", &ResultadoElasticidade::elasticidadeRendaY)
        .def_readwrite("elasticidadePrecoX", &ResultadoElasticidade::elasticidadePrecoX)
        .def_readwrite("elasticidadePrecoY", &ResultadoElasticidade::elasticidadePrecoY)
        .def_readwrite("elasticidadeCruzadaXY", &ResultadoElasticidade::elasticidadeCruzadaXY)
        .def_readwrite("elasticidadeCruzadaYX", &ResultadoElasticidade::elasticidadeCruzadaYX)
        .def_readwrite("efeitoSubstituicaoX", &ResultadoElasticidade::efeitoSubstituicaoX)
        .def_readwrite("efeitoRendaX", &ResultadoElasticidade::efeitoRendaX)
        .def_readwrite("efeitoSubstituicaoY", &ResultadoElasticidade::efeitoSubstituicaoY)
        .def_readwrite("efeitoRendaY", &ResultadoElasticidade::efeitoRendaY)
        .def("__str__", &ResultadoElasticidade::toString);
    
    py::class_<PontoGrafico>(m, "PontoGrafico", "Ponto para plotagem")
        .def(py::init<>())
        .def(py::init<double, double, const std::string&>(),
             py::arg("x"), py::arg("y"), py::arg("rotulo") = "")
        .def_readwrite("x", &PontoGrafico::x)
        .def_readwrite("y", &PontoGrafico::y)
        .def_readwrite("rotulo", &PontoGrafico::rotulo);
    
    py::class_<Cenario>(m, "Cenario", "Cenário econômico")
        .def(py::init<>())
        .def(py::init<const std::string&, const ParametrosOrcamento&, const ParametrosUtilidade&>(),
             py::arg("nome"), py::arg("parametros"), py::arg("utilidade") = ParametrosUtilidade())
        .def_readwrite("nome", &Cenario::nome)
        .def_readwrite("parametros", &Cenario::parametros)
        .def_readwrite("utilidade", &Cenario::utilidade)
        .def_readwrite("resultado", &Cenario::resultado);
    
    py::class_<ComparacaoCenarios>(m, "ComparacaoCenarios", "Comparação entre cenários")
        .def(py::init<>())
        .def_readonly("nomeCenario1", &ComparacaoCenarios::nomeCenario1)
        .def_readonly("nomeCenario2", &ComparacaoCenarios::nomeCenario2)
        .def_readonly("variacaoXOtimo", &ComparacaoCenarios::variacaoXOtimo)
        .def_readonly("variacaoYOtimo", &ComparacaoCenarios::variacaoYOtimo)
        .def_readonly("variacaoUtilidade", &ComparacaoCenarios::variacaoUtilidade)
        .def("__str__", &ComparacaoCenarios::toString);
    
    // ========================================================================
    // CLASSE RESTRIÇÃO ORÇAMENTÁRIA
    // ========================================================================
    
    py::class_<RestricaoOrcamentaria>(m, "RestricaoOrcamentaria",
        "Classe principal para análise de restrição orçamentária\n\n"
        "Equação: Px * X + Py * Y = I")
        .def(py::init<>())
        .def(py::init<const ParametrosOrcamento&>(), py::arg("parametros"))
        .def(py::init<double, double, double>(),
             py::arg("precoX"), py::arg("precoY"), py::arg("renda"))
        .def("getParametros", &RestricaoOrcamentaria::getParametros)
        .def("setParametros", &RestricaoOrcamentaria::setParametros)
        .def("getPrecoX", &RestricaoOrcamentaria::getPrecoX)
        .def("getPrecoY", &RestricaoOrcamentaria::getPrecoY)
        .def("getRenda", &RestricaoOrcamentaria::getRenda)
        .def("setPrecoX", &RestricaoOrcamentaria::setPrecoX)
        .def("setPrecoY", &RestricaoOrcamentaria::setPrecoY)
        .def("setRenda", &RestricaoOrcamentaria::setRenda)
        .def("calcularQuantidadeY", &RestricaoOrcamentaria::calcularQuantidadeY,
             py::arg("x"), "Calcula Y dado X: Y = (I - Px*X) / Py")
        .def("calcularQuantidadeX", &RestricaoOrcamentaria::calcularQuantidadeX,
             py::arg("y"), "Calcula X dado Y: X = (I - Py*Y) / Px")
        .def("interceptoX", &RestricaoOrcamentaria::interceptoX,
             "Intercepto no eixo X: I / Px")
        .def("interceptoY", &RestricaoOrcamentaria::interceptoY,
             "Intercepto no eixo Y: I / Py")
        .def("inclinacao", &RestricaoOrcamentaria::inclinacao,
             "Inclinação da reta: -Px / Py")
        .def("precoRelativo", &RestricaoOrcamentaria::precoRelativo)
        .def("pontoMedio", &RestricaoOrcamentaria::pontoMedio)
        .def("calcularGastoTotal", &RestricaoOrcamentaria::calcularGastoTotal)
        .def("cestaViavel", &RestricaoOrcamentaria::cestaViavel)
        .def("cestaExatamenteNaFronteira", &RestricaoOrcamentaria::cestaExatamenteNaFronteira)
        .def("classificarCesta", &RestricaoOrcamentaria::classificarCesta)
        .def("distanciaAteFronteira", &RestricaoOrcamentaria::distanciaAteFronteira)
        .def("projetarNaFronteira", &RestricaoOrcamentaria::projetarNaFronteira)
        .def("gerarPontosReta", &RestricaoOrcamentaria::gerarPontosReta,
             py::arg("n") = 100)
        .def("gerarPontosX", &RestricaoOrcamentaria::gerarPontosX, py::arg("n") = 100)
        .def("gerarPontosY", &RestricaoOrcamentaria::gerarPontosY)
        .def("gerarCestasViaveis", &RestricaoOrcamentaria::gerarCestasViaveis,
             py::arg("n") = 10)
        .def("areaConjuntoOrcamentario", &RestricaoOrcamentaria::areaConjuntoOrcamentario)
        .def("domina", &RestricaoOrcamentaria::domina)
        .def("poderCompraRelativo", &RestricaoOrcamentaria::poderCompraRelativo)
        .def("equacaoString", &RestricaoOrcamentaria::equacaoString)
        .def("__str__", &RestricaoOrcamentaria::resumo);
    
    // ========================================================================
    // CLASSE ANÁLISE DE CONSUMO
    // ========================================================================
    
    py::class_<AnaliseConsumo>(m, "AnaliseConsumo",
        "Análise detalhada de cestas de consumo")
        .def(py::init<>())
        .def(py::init<const ParametrosOrcamento&>())
        .def(py::init<double, double, double>())
        .def("calcularGastoTotal", &AnaliseConsumo::calcularGastoTotal)
        .def("calcularGastoX", &AnaliseConsumo::calcularGastoX)
        .def("calcularGastoY", &AnaliseConsumo::calcularGastoY)
        .def("calcularPoupanca", &AnaliseConsumo::calcularPoupanca)
        .def("proporcaoGastoX", &AnaliseConsumo::proporcaoGastoX)
        .def("proporcaoGastoY", &AnaliseConsumo::proporcaoGastoY)
        .def("proporcaoGastos", &AnaliseConsumo::proporcaoGastos)
        .def("classificarCesta", &AnaliseConsumo::classificarCesta)
        .def("cestaEficiente", &AnaliseConsumo::cestaEficiente)
        .def("margem", &AnaliseConsumo::margem)
        .def("gerarCestasViaveis", &AnaliseConsumo::gerarCestasViaveis, py::arg("n") = 10)
        .def("gerarCestasNaFronteira", &AnaliseConsumo::gerarCestasNaFronteira, py::arg("n") = 10)
        .def("gerarCestasInteriores", &AnaliseConsumo::gerarCestasInteriores,
             py::arg("n"), py::arg("proporcaoRenda") = 0.5)
        .def("ordenarPorGasto", &AnaliseConsumo::ordenarPorGasto)
        .def("gastoMedio", &AnaliseConsumo::gastoMedio)
        .def("quantidadeMediaX", &AnaliseConsumo::quantidadeMediaX)
        .def("quantidadeMediaY", &AnaliseConsumo::quantidadeMediaY)
        .def("relatorioCesta", &AnaliseConsumo::relatorioCesta)
        .def("relatorioComparativo", &AnaliseConsumo::relatorioComparativo);
    
    // ========================================================================
    // CLASSE OTIMIZADOR DE UTILIDADE
    // ========================================================================
    
    py::class_<OtimizadorUtilidade>(m, "OtimizadorUtilidade",
        "Otimização de funções de utilidade")
        .def(py::init<>())
        .def(py::init<const ParametrosOrcamento&, const ParametrosUtilidade&>(),
             py::arg("paramsOrc"), py::arg("paramsUtil") = ParametrosUtilidade())
        .def(py::init<double, double, double, TipoUtilidade, double>(),
             py::arg("px"), py::arg("py"), py::arg("renda"),
             py::arg("tipo") = TipoUtilidade::COBB_DOUGLAS, py::arg("alpha") = 0.5)
        .def("utilidadeCobbDouglas", &OtimizadorUtilidade::utilidadeCobbDouglas,
             py::arg("x"), py::arg("y"), py::arg("alpha") = -1)
        .def("utilidadeQuasiLinear", &OtimizadorUtilidade::utilidadeQuasiLinear)
        .def("utilidadeLeontief", &OtimizadorUtilidade::utilidadeLeontief,
             py::arg("x"), py::arg("y"), py::arg("a") = -1, py::arg("b") = -1)
        .def("utilidadeCES", &OtimizadorUtilidade::utilidadeCES,
             py::arg("x"), py::arg("y"), py::arg("alpha") = -1, py::arg("rho") = 0.5)
        .def("utilidadeLinear", &OtimizadorUtilidade::utilidadeLinear,
             py::arg("x"), py::arg("y"), py::arg("a") = -1, py::arg("b") = -1)
        .def("calcularUtilidade", 
             static_cast<double (OtimizadorUtilidade::*)(double, double) const>(
                 &OtimizadorUtilidade::calcularUtilidade),
             py::arg("x"), py::arg("y"))
        .def("calcularUtilidade", 
             static_cast<double (OtimizadorUtilidade::*)(const CestaConsumo&) const>(
                 &OtimizadorUtilidade::calcularUtilidade),
             py::arg("cesta"))
        .def("calcularTMS", &OtimizadorUtilidade::calcularTMS)
        .def("cestaOtimaCobbDouglas", &OtimizadorUtilidade::cestaOtimaCobbDouglas)
        .def("cestaOtimaQuasiLinear", &OtimizadorUtilidade::cestaOtimaQuasiLinear)
        .def("cestaOtimaLeontief", &OtimizadorUtilidade::cestaOtimaLeontief)
        .def("cestaOtimaLinear", &OtimizadorUtilidade::cestaOtimaLinear)
        .def("encontrarCestaOtima", &OtimizadorUtilidade::encontrarCestaOtima,
             "Encontra a cesta que maximiza a utilidade")
        .def("buscarCestaOtimaNumerica", &OtimizadorUtilidade::buscarCestaOtimaNumerica,
             py::arg("precisao") = 1000)
        .def("gerarCurvaIndiferenca", &OtimizadorUtilidade::gerarCurvaIndiferenca,
             py::arg("U"), py::arg("n") = 100)
        .def("analisarCompleto", &OtimizadorUtilidade::analisarCompleto)
        .def("setTipoUtilidade", &OtimizadorUtilidade::setTipoUtilidade)
        .def("setAlpha", &OtimizadorUtilidade::setAlpha);
    
    // ========================================================================
    // CLASSE ELASTICIDADE
    // ========================================================================
    
    py::class_<Elasticidade>(m, "Elasticidade",
        "Análise de elasticidades e decomposição de Slutsky")
        .def(py::init<>())
        .def(py::init<const ParametrosOrcamento&, const ParametrosUtilidade&>(),
             py::arg("paramsOrc"), py::arg("paramsUtil") = ParametrosUtilidade())
        .def("elasticidadeRendaX", &Elasticidade::elasticidadeRendaX)
        .def("elasticidadeRendaY", &Elasticidade::elasticidadeRendaY)
        .def("elasticidadePrecoX", &Elasticidade::elasticidadePrecoX)
        .def("elasticidadePrecoY", &Elasticidade::elasticidadePrecoY)
        .def("elasticidadeCruzadaXY", &Elasticidade::elasticidadeCruzadaXY)
        .def("elasticidadeCruzadaYX", &Elasticidade::elasticidadeCruzadaYX)
        .def("efeitoSubstituicaoX", &Elasticidade::efeitoSubstituicaoX,
             py::arg("deltaPx") = 0.0)
        .def("efeitoRendaX", &Elasticidade::efeitoRendaX,
             py::arg("deltaPx") = 0.0)
        .def("efeitoSubstituicaoY", &Elasticidade::efeitoSubstituicaoY,
             py::arg("deltaPy") = 0.0)
        .def("efeitoRendaY", &Elasticidade::efeitoRendaY,
             py::arg("deltaPy") = 0.0)
        .def("classificarBemX", &Elasticidade::classificarBemX)
        .def("classificarBemY", &Elasticidade::classificarBemY)
        .def("saoSubstitutos", &Elasticidade::saoSubstitutos)
        .def("saoComplementares", &Elasticidade::saoComplementares)
        .def("analisarElasticidades", &Elasticidade::analisarElasticidades)
        .def("relatorioElasticidades", &Elasticidade::relatorioElasticidades);
    
    // ========================================================================
    // CLASSE COMPARADOR DE CENÁRIOS
    // ========================================================================
    
    py::class_<ComparadorCenarios>(m, "ComparadorCenarios",
        "Gerenciamento e comparação de cenários econômicos")
        .def(py::init<>())
        .def(py::init<const ParametrosUtilidade&>())
        .def("criarCenario", 
             static_cast<size_t (ComparadorCenarios::*)(const std::string&, double, double, double)>(
                 &ComparadorCenarios::criarCenario),
             py::arg("nome"), py::arg("px"), py::arg("py"), py::arg("renda"))
        .def("removerCenario", &ComparadorCenarios::removerCenario)
        .def("limparCenarios", &ComparadorCenarios::limparCenarios)
        .def("getCenario", &ComparadorCenarios::getCenario)
        .def("getCenarios", &ComparadorCenarios::getCenarios)
        .def("numCenarios", &ComparadorCenarios::numCenarios)
        .def("compararCenarios", 
             static_cast<ComparacaoCenarios (ComparadorCenarios::*)(size_t, size_t) const>(
                 &ComparadorCenarios::compararCenarios))
        .def("simularVariacaoPrecoX", &ComparadorCenarios::simularVariacaoPrecoX)
        .def("simularVariacaoPrecoY", &ComparadorCenarios::simularVariacaoPrecoY)
        .def("simularVariacaoRenda", &ComparadorCenarios::simularVariacaoRenda)
        .def("simularInflacao", &ComparadorCenarios::simularInflacao,
             py::arg("indiceCenarioBase"), py::arg("taxaInflacao"),
             py::arg("rendaReajustada") = false)
        .def("gerarSerie", &ComparadorCenarios::gerarSerie)
        .def("relatorioCenario", &ComparadorCenarios::relatorioCenario)
        .def("relatorioComparativo", &ComparadorCenarios::relatorioComparativo)
        .def("relatorioGeral", &ComparadorCenarios::relatorioGeral)
        .def("exportarCSV", &ComparadorCenarios::exportarCSV)
        .def("exportarParaPlot", &ComparadorCenarios::exportarParaPlot);
    
    // ========================================================================
    // FUNÇÕES UTILITÁRIAS
    // ========================================================================
    
    m.def("formatarNumero", &formatarNumero,
          py::arg("valor"),
          "Formata número com 5 dígitos de precisão");
    
    m.def("tipoUtilidadeParaString", &tipoUtilidadeParaString);
    m.def("classificacaoCestaParaString", &classificacaoCestaParaString);
    m.def("variacaoPercentual", &variacaoPercentual);
    
    // Constantes
    m.attr("PRECISAO_DIGITOS") = PRECISAO_DIGITOS;
    m.attr("TOLERANCIA_NUMERICA") = TOLERANCIA_NUMERICA;
}
