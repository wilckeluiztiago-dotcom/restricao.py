# Modelo de Restrição Orçamentária

> Sistema completo para análise econômica de Restrição Orçamentária com núcleo matemático em C++ e interface gráfica em Python.

**Autor:** Luiz Tiago Wilcke  
**Versão:** 1.0  
**Licença:** MIT

---

## 📋 Descrição

Este projeto implementa um modelo matemático completo para análise de **Restrição Orçamentária** do consumidor, um conceito fundamental em microeconomia. O sistema combina a eficiência computacional do C++ para cálculos numéricos com a flexibilidade do Python para interface gráfica e visualização.

### Equação Fundamental

$$P_x \cdot X + P_y \cdot Y = I$$

Onde:
- **Pₓ** = Preço do bem X
- **Pᵧ** = Preço do bem Y
- **X** = Quantidade do bem X
- **Y** = Quantidade do bem Y
- **I** = Renda disponível

---

## ✨ Funcionalidades

### Núcleo Matemático C++
- ✅ Cálculo da reta orçamentária (interceptos, inclinação)
- ✅ Análise de cestas de consumo (viáveis, inviáveis, ótimas)
- ✅ **5 funções de utilidade**: Cobb-Douglas, Quase-Linear, Leontief, CES, Linear
- ✅ Otimização do consumidor (encontrar cesta ótima)
- ✅ Curvas de indiferença
- ✅ Análise de elasticidades (renda, preço, cruzada)
- ✅ Decomposição de Slutsky (efeito renda e substituição)
- ✅ Comparação de cenários econômicos
- ✅ **Precisão de 5 dígitos** em todos os resultados

### Interface Gráfica Python
- ✅ Interface moderna com tema escuro
- ✅ Painel de entrada de parâmetros com sliders
- ✅ Visualização gráfica com matplotlib
- ✅ Painel de resultados numéricos
- ✅ Gerenciador de múltiplos cenários
- ✅ Simulação de inflação
- ✅ Exportação (CSV, PDF, PNG, JSON)

---

## 📁 Estrutura do Projeto

```
RestricaoOrcamentaria/
├── README.md                    # Este arquivo
├── Makefile                     # Build simplificado
├── CMakeLists.txt               # Build com CMake
│
├── cpp/                         # Núcleo C++
│   ├── include/                 # Headers
│   │   ├── tipos.hpp            # Tipos e estruturas base
│   │   ├── restricao_orcamentaria.hpp  # Classe principal
│   │   ├── analise_consumo.hpp  # Análise de cestas
│   │   ├── otimizador_utilidade.hpp    # Funções de utilidade
│   │   ├── elasticidade.hpp     # Elasticidades e Slutsky
│   │   └── comparador_cenarios.hpp     # Comparação de cenários
│   ├── src/
│   │   └── main.cpp             # Programa de demonstração
│   └── bindings/
│       └── python_bindings.cpp  # Bindings pybind11
│
├── python/                      # Interface Python
│   ├── __init__.py              # Inicialização do pacote
│   ├── interface_principal.py   # Janela principal
│   ├── painel_parametros.py     # Entrada de dados
│   ├── visualizador_grafico.py  # Gráficos matplotlib
│   ├── painel_resultados.py     # Exibição numérica
│   ├── gerenciador_cenarios.py  # Comparação de cenários
│   └── exportador.py            # Exportação de resultados
│
├── tests/                       # Testes
│   ├── test_cpp/
│   │   └── test_nucleo.cpp      # Testes do núcleo C++
│   └── test_python/
│       └── test_interface.py    # Testes Python
│
└── exemplos/                    # Exemplos de uso
    └── exemplo_uso.py
```

---

## 🔧 Requisitos

### Núcleo C++
- Compilador C++17 (g++ 9+, clang++ 10+)
- CMake 3.14+ (opcional)

### Interface Python
- Python 3.8+
- tkinter (incluído no Python)
- matplotlib
- numpy
- pybind11 (para compilar bindings)

### Instalação de Dependências

```bash
# Python
pip install matplotlib numpy pybind11

# Ubuntu/Debian
sudo apt install python3-tk

# Fedora
sudo dnf install python3-tkinter
```

---

## 🚀 Como Usar

### Opção 1: Executar Interface Python (mais simples)

```bash
cd RestricaoOrcamentaria
python python/interface_principal.py
```

### Opção 2: Compilar e Executar C++

```bash
cd RestricaoOrcamentaria

# Usando Makefile
make build
make run

# Usando CMake
mkdir build && cd build
cmake ..
make
./bin/restricao_orcamentaria
```

### Opção 3: Compilar Módulo Python (C++)

```bash
# Requer pybind11 instalado
make python
```

---

## 📊 Exemplos de Resultados

### Exemplo 1: Parâmetros Básicos

**Entrada:**
- Preço X (Pₓ) = 10.00
- Preço Y (Pᵧ) = 20.00
- Renda (I) = 200.00
- Função: Cobb-Douglas (α = 0.5)

**Saída:**
```
=== RESTRIÇÃO ORÇAMENTÁRIA ===
Equação:         10.00000·X + 20.00000·Y = 200.00000
Intercepto X:    20.00000
Intercepto Y:    10.00000
Inclinação:      -0.50000

=== PONTO ÓTIMO ===
X*:              10.00000
Y*:              5.00000
Utilidade U*:    7.07107
TMS:             0.50000

=== GASTOS ===
Gasto em X:      100.00000 (50.00000%)
Gasto em Y:      100.00000 (50.00000%)
```

### Exemplo 2: Diferentes Funções de Utilidade

| Função | α | X* | Y* | U* |
|--------|---|-------|-------|-------|
| Cobb-Douglas (α=0.5) | 0.5 | 10.00000 | 5.00000 | 7.07107 |
| Cobb-Douglas (α=0.3) | 0.3 | 6.00000 | 7.00000 | 6.69420 |
| Leontief (1:2) | - | 4.00000 | 8.00000 | 4.00000 |

---

## 📐 Teoria Econômica - O Modelo Linear

### O que é a Restrição Orçamentária?

A **Restrição Orçamentária** é um conceito central em microeconomia que representa o limite do que um consumidor pode comprar dada sua renda disponível e os preços dos bens. É uma **linha reta** (por isso "modelo linear") que separa as cestas de consumo viáveis das inviáveis.

### A Equação Linear Fundamental

$$P_x \cdot X + P_y \cdot Y = I$$

Esta é uma **equação linear de primeiro grau** com duas variáveis. Pode ser reescrita na forma de reta:

$$Y = \frac{I}{P_y} - \frac{P_x}{P_y} \cdot X$$

Comparando com a forma geral de uma reta (y = b + mx):
- **Coeficiente angular (m)**: $-\frac{P_x}{P_y}$ → representa o **preço relativo**
- **Intercepto (b)**: $\frac{I}{P_y}$ → máximo de Y que pode ser comprado

### Por que o Modelo é Estritamente Linear?

O modelo é **estritamente linear** porque:

1. **Preços são constantes**: Não há descontos por quantidade
2. **Renda é fixa**: Não há crédito ou poupança no modelo básico
3. **Dois bens apenas**: Simplificação didática para visualização 2D
4. **Sem impostos variáveis**: Não há taxas progressivas

Matematicamente, a linearidade garante:
- **Proporcionalidade**: Dobrar X reduz Y proporcionalmente
- **Aditividade**: Gasto total = Gasto em X + Gasto em Y
- **Homogeneidade**: Se todos os preços e renda dobrarem, as quantidades ótimas não mudam

### Propriedades Matemáticas da Reta

| Propriedade | Fórmula | Interpretação Econômica |
|-------------|---------|------------------------|
| Intercepto X | $\frac{I}{P_x}$ | Máximo de X se gastar toda renda em X |
| Intercepto Y | $\frac{I}{P_y}$ | Máximo de Y se gastar toda renda em Y |
| Inclinação | $-\frac{P_x}{P_y}$ | Taxa de troca entre X e Y no mercado |
| Área do triângulo | $\frac{1}{2} \cdot \frac{I}{P_x} \cdot \frac{I}{P_y}$ | Medida do "espaço de escolhas" |

### Deslocamentos da Reta Orçamentária

#### 1. Variação na Renda (ΔI)
- **Aumento de renda**: Reta desloca **paralelamente para fora** → mais escolhas
- **Redução de renda**: Reta desloca **paralelamente para dentro** → menos escolhas
- **Inclinação não muda** (preços relativos iguais)

#### 2. Variação no Preço de X (ΔPx)
- **Aumento de Px**: Reta **rotaciona** sobre o intercepto Y → menos X acessível
- **Redução de Px**: Reta **rotaciona** aumentando intercepto X → mais X acessível

#### 3. Variação no Preço de Y (ΔPy)
- Análogo ao caso anterior, mas rotação sobre o intercepto X

### A Decisão Ótima do Consumidor

O consumidor maximiza sua **função de utilidade** U(X, Y) sujeito à restrição:

$$\max_{X,Y} U(X,Y) \quad \text{sujeito a} \quad P_x X + P_y Y = I$$

A **solução ótima** ocorre onde a **curva de indiferença tangencia a reta orçamentária**:

$$\text{TMS} = \frac{P_x}{P_y}$$

Onde TMS (Taxa Marginal de Substituição) = $\frac{UMg_X}{UMg_Y}$

### Funções de Utilidade Suportadas

#### 1. Cobb-Douglas: $U = X^\alpha \cdot Y^{1-\alpha}$

**Solução analítica:**
- $X^* = \frac{\alpha \cdot I}{P_x}$
- $Y^* = \frac{(1-\alpha) \cdot I}{P_y}$

**Propriedades:**
- Proporção **fixa** da renda gasta em cada bem
- $\alpha$ = proporção gasta em X
- Preferências **homotéticas** (elasticidade-renda = 1)

#### 2. Quase-Linear: $U = X + \ln(Y)$

**Característica:** Demanda por Y é **independente da renda** (após certo nível).

#### 3. Leontief: $U = \min\left(\frac{X}{a}, \frac{Y}{b}\right)$

**Característica:** Bens são **complementares perfeitos** (ex: sapato esquerdo e direito).

#### 4. Linear: $U = aX + bY$

**Característica:** Bens são **substitutos perfeitos** → solução de canto.

---

## 🌍 Aplicações Práticas

### 1. Finanças Pessoais e Planejamento Familiar

**Cenário:** Uma família tem renda mensal de R$ 5.000 e precisa decidir entre:
- Alimentação (X): R$ 400/semana
- Lazer (Y): R$ 200/evento

```
Restrição: 400X + 200Y = 5000
Intercepto X: 12.5 unidades de alimentação
Intercepto Y: 25 eventos de lazer
```

**Aplicação:** Ajuda famílias a visualizar trade-offs e planejar orçamento.

### 2. Análise de Políticas Públicas

**Cenário:** Governo considera subsídio ao transporte público.

**Antes do subsídio:**
- Transporte: R$ 200/mês
- Outros gastos: R$ 1000/mês
- Renda: R$ 1500

**Após subsídio de 50%:**
- Transporte: R$ 100/mês → rotação da reta orçamentária

**Aplicação:** Analisar impacto distributivo de políticas.

### 3. Marketing e Precificação

**Cenário:** Empresa decide entre aumentar preço ou oferecer promoção.

**Análise:**
- Se aumentar preço de X em 10%: como muda a demanda?
- Elasticidade-preço indica sensibilidade do consumidor

**Aplicação:** Otimização de estratégias de preço.

### 4. Economia da Saúde

**Cenário:** Paciente escolhe entre:
- Medicamento de marca: R$ 100/caixa
- Genérico: R$ 30/caixa

**Aplicação:** Se são substitutos perfeitos (mesmo princípio ativo), modelo prevê consumo apenas do genérico.

### 5. Economia Ambiental

**Cenário:** Consumidor escolhe entre:
- Produto convencional (mais barato, menos sustentável)
- Produto eco-friendly (mais caro, sustentável)

**Aplicação:** Analisar como impostos verdes (pigouvianos) alteram escolhas.

### 6. Educação Financeira

**Aplicação educacional:**
- Ensinar conceito de custo de oportunidade
- Visualizar trade-offs de forma intuitiva
- Base para conceitos mais avançados (curvas de indiferença, elasticidade)

### 7. Análise de Inflação

**Cenário:** Inflação de 10% em todos os preços.

**Sem ajuste salarial:** 
- Reta orçamentária contrai → perda de poder de compra

**Com ajuste salarial pleno:**
- Renda sobe 10%, preços sobem 10% → reta não muda (ilusão monetária)

---

## 📈 Análise de Elasticidades

### Elasticidade-Renda

$$\epsilon_I = \frac{\Delta Q / Q}{\Delta I / I}$$

| Valor | Classificação do Bem |
|-------|---------------------|
| εᵢ > 1 | Bem de **luxo** |
| 0 < εᵢ < 1 | Bem **necessário** |
| εᵢ < 0 | Bem **inferior** |

### Elasticidade-Preço

$$\epsilon_P = \frac{\Delta Q / Q}{\Delta P / P}$$

| Valor | Demanda |
|-------|---------|
| |εₚ| > 1 | **Elástica** |
| |εₚ| = 1 | **Unitária** |
| |εₚ| < 1 | **Inelástica** |

### Decomposição de Slutsky

Quando o preço muda, o efeito total na demanda se divide em:

$$\text{Efeito Total} = \text{Efeito Substituição} + \text{Efeito Renda}$$

- **Efeito Substituição**: Sempre negativo (lei da demanda)
- **Efeito Renda**: Depende se o bem é normal ou inferior

---

## 🔬 API C++

### Exemplo de Uso

```cpp
#include "restricao_orcamentaria.hpp"
#include "otimizador_utilidade.hpp"

using namespace orcamento;

int main() {
    // Criar restrição orçamentária
    RestricaoOrcamentaria restricao(10.0, 20.0, 200.0);
    
    // Interceptos
    double interX = restricao.interceptoX();  // 20.00000
    double interY = restricao.interceptoY();  // 10.00000
    
    // Otimização Cobb-Douglas
    OtimizadorUtilidade otimizador(10.0, 20.0, 200.0, 
                                    TipoUtilidade::COBB_DOUGLAS, 0.5);
    CestaConsumo otima = otimizador.encontrarCestaOtima();
    
    // X* = 10.00000, Y* = 5.00000
    return 0;
}
```

---

## 🐍 API Python

### Exemplo de Uso

```python
from python.interface_principal import InterfacePrincipal

# Iniciar aplicação
app = InterfacePrincipal()
app.mainloop()
```

### Uso Programático

```python
import math

# Parâmetros
px, py, renda = 10.0, 20.0, 200.0
alpha = 0.5

# Interceptos
inter_x = renda / px  # 20.00000
inter_y = renda / py  # 10.00000
inclinacao = -px / py # -0.50000

# Cesta ótima (Cobb-Douglas)
x_otimo = alpha * renda / px        # 10.00000
y_otimo = (1 - alpha) * renda / py  # 5.00000

# Utilidade
utilidade = (x_otimo ** alpha) * (y_otimo ** (1 - alpha))  # 7.07107
```

---

## 📄 Licença

MIT License - Luiz Tiago Wilcke

---

## 📧 Contato

**Autor:** Luiz Tiago Wilcke
