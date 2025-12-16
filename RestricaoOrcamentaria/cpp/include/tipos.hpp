/**
 * @file tipos.hpp
 * @brief Definições de tipos e estruturas fundamentais para o modelo de Restrição Orçamentária
 * @author Sistema de Análise Econômica
 * @version 1.0
 * 
 * Este arquivo contém as definições de tipos, estruturas de dados e constantes
 * utilizadas em todo o sistema de análise de restrição orçamentária.
 */

#ifndef TIPOS_HPP
#define TIPOS_HPP

#include <string>
#include <vector>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <limits>
#include <stdexcept>

namespace orcamento {

// ============================================================================
// CONSTANTES DE PRECISÃO
// ============================================================================

/// Número de dígitos de precisão para resultados numéricos
constexpr int PRECISAO_DIGITOS = 5;

/// Tolerância numérica para comparações de ponto flutuante
constexpr double TOLERANCIA_NUMERICA = 1e-10;

/// Valor mínimo aceitável para preços e renda
constexpr double VALOR_MINIMO = 1e-6;

/// Valor máximo para evitar overflow
constexpr double VALOR_MAXIMO = 1e12;

// ============================================================================
// ENUMERAÇÕES
// ============================================================================

/**
 * @enum TipoUtilidade
 * @brief Tipos de funções de utilidade suportadas
 */
enum class TipoUtilidade {
    COBB_DOUGLAS,    ///< U = X^α * Y^(1-α)
    QUASI_LINEAR,    ///< U = X + ln(Y)
    LEONTIEF,        ///< U = min(X/a, Y/b)
    CES,             ///< Constant Elasticity of Substitution
    LINEAR           ///< U = aX + bY
};

/**
 * @enum ClassificacaoCesta
 * @brief Classificação de uma cesta de consumo em relação à restrição orçamentária
 */
enum class ClassificacaoCesta {
    VIAVEL,          ///< Dentro da restrição orçamentária (PxX + PyY <= I)
    INVIAVEL,        ///< Fora da restrição orçamentária (PxX + PyY > I)
    OTIMA,           ///< Sobre a reta orçamentária (PxX + PyY = I)
    NA_FRONTEIRA     ///< Exatamente na reta orçamentária
};

/**
 * @enum TipoBem
 * @brief Classificação econômica de um bem
 */
enum class TipoBem {
    NORMAL,          ///< Demanda aumenta com renda
    INFERIOR,        ///< Demanda diminui com renda
    GIFFEN,          ///< Demanda aumenta com preço (raro)
    LUXO,            ///< Elasticidade-renda > 1
    NECESSIDADE      ///< Elasticidade-renda < 1
};

// ============================================================================
// ESTRUTURAS DE DADOS
// ============================================================================

/**
 * @struct Bem
 * @brief Representa um bem econômico com suas propriedades
 */
struct Bem {
    std::string nome;           ///< Nome do bem
    double preco;               ///< Preço unitário do bem
    double quantidade;          ///< Quantidade do bem
    TipoBem tipo;               ///< Classificação econômica
    
    Bem() : nome(""), preco(0.0), quantidade(0.0), tipo(TipoBem::NORMAL) {}
    
    Bem(const std::string& n, double p, double q = 0.0, TipoBem t = TipoBem::NORMAL)
        : nome(n), preco(p), quantidade(q), tipo(t) {
        if (p < 0) throw std::invalid_argument("Preço não pode ser negativo");
        if (q < 0) throw std::invalid_argument("Quantidade não pode ser negativa");
    }
    
    /// Calcula o gasto total com este bem
    double gastoTotal() const { return preco * quantidade; }
};

/**
 * @struct CestaConsumo
 * @brief Representa uma combinação de dois bens X e Y
 */
struct CestaConsumo {
    double quantidadeX;         ///< Quantidade do bem X
    double quantidadeY;         ///< Quantidade do bem Y
    std::string descricao;      ///< Descrição opcional da cesta
    
    CestaConsumo() : quantidadeX(0.0), quantidadeY(0.0), descricao("") {}
    
    CestaConsumo(double x, double y, const std::string& desc = "")
        : quantidadeX(x), quantidadeY(y), descricao(desc) {
        if (x < 0 || y < 0) {
            throw std::invalid_argument("Quantidades não podem ser negativas");
        }
    }
    
    /// Verifica se a cesta é válida (quantidades não negativas)
    bool valida() const { return quantidadeX >= 0 && quantidadeY >= 0; }
    
    /// Compara duas cestas
    bool operator==(const CestaConsumo& outra) const {
        return std::abs(quantidadeX - outra.quantidadeX) < TOLERANCIA_NUMERICA &&
               std::abs(quantidadeY - outra.quantidadeY) < TOLERANCIA_NUMERICA;
    }
};

/**
 * @struct ParametrosOrcamento
 * @brief Parâmetros que definem a restrição orçamentária
 */
struct ParametrosOrcamento {
    double precoX;              ///< Preço do bem X (Px)
    double precoY;              ///< Preço do bem Y (Py)
    double renda;               ///< Renda disponível (I)
    std::string nomeX;          ///< Nome do bem X
    std::string nomeY;          ///< Nome do bem Y
    
    ParametrosOrcamento() 
        : precoX(1.0), precoY(1.0), renda(100.0), nomeX("X"), nomeY("Y") {}
    
    ParametrosOrcamento(double px, double py, double i,
                        const std::string& nx = "X", const std::string& ny = "Y")
        : precoX(px), precoY(py), renda(i), nomeX(nx), nomeY(ny) {
        validar();
    }
    
    /// Valida os parâmetros
    void validar() const {
        if (precoX <= 0) throw std::invalid_argument("Preço de X deve ser positivo");
        if (precoY <= 0) throw std::invalid_argument("Preço de Y deve ser positivo");
        if (renda < 0) throw std::invalid_argument("Renda não pode ser negativa");
    }
    
    /// Calcula o intercepto no eixo X (I/Px)
    double interceptoX() const { return renda / precoX; }
    
    /// Calcula o intercepto no eixo Y (I/Py)
    double interceptoY() const { return renda / precoY; }
    
    /// Calcula a inclinação da reta orçamentária (-Px/Py)
    double inclinacao() const { return -precoX / precoY; }
};

/**
 * @struct ParametrosUtilidade
 * @brief Parâmetros para funções de utilidade
 */
struct ParametrosUtilidade {
    TipoUtilidade tipo;         ///< Tipo de função de utilidade
    double alpha;               ///< Parâmetro α (Cobb-Douglas, CES)
    double coefA;               ///< Coeficiente a (Leontief, Linear)
    double coefB;               ///< Coeficiente b (Leontief, Linear)
    double sigma;               ///< Elasticidade de substituição (CES)
    
    ParametrosUtilidade()
        : tipo(TipoUtilidade::COBB_DOUGLAS), alpha(0.5), coefA(1.0), coefB(1.0), sigma(1.0) {}
    
    ParametrosUtilidade(TipoUtilidade t, double a = 0.5, double ca = 1.0, double cb = 1.0, double s = 1.0)
        : tipo(t), alpha(a), coefA(ca), coefB(cb), sigma(s) {
        if (alpha < 0 || alpha > 1) {
            throw std::invalid_argument("Alpha deve estar entre 0 e 1");
        }
    }
};

/**
 * @struct ResultadoAnalise
 * @brief Resultado de uma análise de restrição orçamentária
 */
struct ResultadoAnalise {
    // Informações básicas da restrição
    double interceptoX;         ///< Máximo de X (I/Px)
    double interceptoY;         ///< Máximo de Y (I/Py)
    double inclinacao;          ///< Inclinação da reta (-Px/Py)
    
    // Ponto ótimo
    double xOtimo;              ///< Quantidade ótima de X
    double yOtimo;              ///< Quantidade ótima de Y
    double utilidadeMaxima;     ///< Utilidade no ponto ótimo
    
    // Gastos
    double gastoX;              ///< Gasto com bem X
    double gastoY;              ///< Gasto com bem Y
    double gastoTotal;          ///< Gasto total
    double poupanca;            ///< Renda não utilizada
    
    // Proporções
    double proporcaoGastoX;     ///< % da renda gasta em X
    double proporcaoGastoY;     ///< % da renda gasta em Y
    
    // Taxas marginais
    double taxaMarginalSubstituicao; ///< TMS no ponto ótimo
    
    ResultadoAnalise() : interceptoX(0), interceptoY(0), inclinacao(0),
        xOtimo(0), yOtimo(0), utilidadeMaxima(0), gastoX(0), gastoY(0),
        gastoTotal(0), poupanca(0), proporcaoGastoX(0), proporcaoGastoY(0),
        taxaMarginalSubstituicao(0) {}
    
    /// Formata um valor com a precisão padrão
    static std::string formatar(double valor) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS) << valor;
        return oss.str();
    }
    
    /// Retorna uma representação em string do resultado
    std::string toString() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        oss << "=== RESULTADO DA ANÁLISE ===" << std::endl;
        oss << "Intercepto X: " << interceptoX << std::endl;
        oss << "Intercepto Y: " << interceptoY << std::endl;
        oss << "Inclinação:   " << inclinacao << std::endl;
        oss << "X Ótimo:      " << xOtimo << std::endl;
        oss << "Y Ótimo:      " << yOtimo << std::endl;
        oss << "Utilidade:    " << utilidadeMaxima << std::endl;
        oss << "TMS:          " << taxaMarginalSubstituicao << std::endl;
        return oss.str();
    }
};

/**
 * @struct ResultadoElasticidade
 * @brief Resultados de análise de elasticidade
 */
struct ResultadoElasticidade {
    double elasticidadeRendaX;      ///< Elasticidade-renda de X
    double elasticidadeRendaY;      ///< Elasticidade-renda de Y
    double elasticidadePrecoX;      ///< Elasticidade-preço de X
    double elasticidadePrecoY;      ///< Elasticidade-preço de Y
    double elasticidadeCruzadaXY;   ///< Elasticidade cruzada (preço Y sobre X)
    double elasticidadeCruzadaYX;   ///< Elasticidade cruzada (preço X sobre Y)
    double efeitoSubstituicaoX;     ///< Efeito substituição em X
    double efeitoRendaX;            ///< Efeito renda em X
    double efeitoSubstituicaoY;     ///< Efeito substituição em Y
    double efeitoRendaY;            ///< Efeito renda em Y
    
    ResultadoElasticidade() : elasticidadeRendaX(1), elasticidadeRendaY(1),
        elasticidadePrecoX(-1), elasticidadePrecoY(-1), elasticidadeCruzadaXY(0),
        elasticidadeCruzadaYX(0), efeitoSubstituicaoX(0), efeitoRendaX(0),
        efeitoSubstituicaoY(0), efeitoRendaY(0) {}
        
    std::string toString() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        oss << "=== ELASTICIDADES ===" << std::endl;
        oss << "Elast. Renda X:   " << elasticidadeRendaX << std::endl;
        oss << "Elast. Renda Y:   " << elasticidadeRendaY << std::endl;
        oss << "Elast. Preço X:   " << elasticidadePrecoX << std::endl;
        oss << "Elast. Preço Y:   " << elasticidadePrecoY << std::endl;
        oss << "Elast. Cruzada:   " << elasticidadeCruzadaXY << std::endl;
        return oss.str();
    }
};

/**
 * @struct Cenario
 * @brief Representa um cenário econômico completo
 */
struct Cenario {
    std::string nome;               ///< Nome do cenário
    ParametrosOrcamento parametros; ///< Parâmetros orçamentários
    ParametrosUtilidade utilidade;  ///< Parâmetros de utilidade
    ResultadoAnalise resultado;     ///< Resultado da análise
    std::string timestamp;          ///< Data/hora de criação
    
    Cenario() : nome("Cenário Padrão") {}
    
    Cenario(const std::string& n, const ParametrosOrcamento& p,
            const ParametrosUtilidade& u = ParametrosUtilidade())
        : nome(n), parametros(p), utilidade(u) {}
};

/**
 * @struct ComparacaoCenarios
 * @brief Resultado da comparação entre dois cenários
 */
struct ComparacaoCenarios {
    std::string nomeCenario1;
    std::string nomeCenario2;
    
    // Variações percentuais
    double variacaoXOtimo;
    double variacaoYOtimo;
    double variacaoUtilidade;
    double variacaoGastoX;
    double variacaoGastoY;
    double variacaoTMS;
    
    // Diferenças absolutas
    double diferencaRenda;
    double diferencaPrecoX;
    double diferencaPrecoY;
    
    ComparacaoCenarios() : variacaoXOtimo(0), variacaoYOtimo(0),
        variacaoUtilidade(0), variacaoGastoX(0), variacaoGastoY(0),
        variacaoTMS(0), diferencaRenda(0), diferencaPrecoX(0), diferencaPrecoY(0) {}
        
    std::string toString() const {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(PRECISAO_DIGITOS);
        oss << "=== COMPARAÇÃO: " << nomeCenario1 << " vs " << nomeCenario2 << " ===" << std::endl;
        oss << "Variação X Ótimo:    " << variacaoXOtimo << "%" << std::endl;
        oss << "Variação Y Ótimo:    " << variacaoYOtimo << "%" << std::endl;
        oss << "Variação Utilidade:  " << variacaoUtilidade << "%" << std::endl;
        return oss.str();
    }
};

/**
 * @struct PontoGrafico
 * @brief Ponto para plotagem em gráfico
 */
struct PontoGrafico {
    double x;
    double y;
    std::string rotulo;
    
    PontoGrafico() : x(0), y(0), rotulo("") {}
    PontoGrafico(double px, double py, const std::string& r = "")
        : x(px), y(py), rotulo(r) {}
};

// ============================================================================
// FUNÇÕES UTILITÁRIAS
// ============================================================================

/**
 * @brief Formata um número com precisão de 5 dígitos
 * @param valor Valor a formatar
 * @return String formatada
 */
inline std::string formatarNumero(double valor) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(PRECISAO_DIGITOS) << valor;
    return oss.str();
}

/**
 * @brief Converte TipoUtilidade para string
 */
inline std::string tipoUtilidadeParaString(TipoUtilidade tipo) {
    switch (tipo) {
        case TipoUtilidade::COBB_DOUGLAS: return "Cobb-Douglas";
        case TipoUtilidade::QUASI_LINEAR: return "Quase-Linear";
        case TipoUtilidade::LEONTIEF:     return "Leontief";
        case TipoUtilidade::CES:          return "CES";
        case TipoUtilidade::LINEAR:       return "Linear";
        default: return "Desconhecido";
    }
}

/**
 * @brief Converte ClassificacaoCesta para string
 */
inline std::string classificacaoCestaParaString(ClassificacaoCesta c) {
    switch (c) {
        case ClassificacaoCesta::VIAVEL:      return "Viável";
        case ClassificacaoCesta::INVIAVEL:    return "Inviável";
        case ClassificacaoCesta::OTIMA:       return "Ótima";
        case ClassificacaoCesta::NA_FRONTEIRA: return "Na Fronteira";
        default: return "Desconhecida";
    }
}

/**
 * @brief Calcula variação percentual entre dois valores
 */
inline double variacaoPercentual(double antigo, double novo) {
    if (std::abs(antigo) < TOLERANCIA_NUMERICA) return 0.0;
    return ((novo - antigo) / antigo) * 100.0;
}

} // namespace orcamento

#endif // TIPOS_HPP
