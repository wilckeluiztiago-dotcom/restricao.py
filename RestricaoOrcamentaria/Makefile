# Makefile para o Modelo de Restrição Orçamentária
# Sistema de build simplificado

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
CXXFLAGS_DEBUG = -std=c++17 -Wall -Wextra -g -O0
INCLUDES = -I./cpp/include

# Diretórios
BUILD_DIR = build
BIN_DIR = $(BUILD_DIR)/bin
OBJ_DIR = $(BUILD_DIR)/obj
PYTHON_DIR = python

# Arquivos fonte
MAIN_SRC = cpp/src/main.cpp
TEST_SRC = tests/test_cpp/test_nucleo.cpp
BINDING_SRC = cpp/bindings/python_bindings.cpp

# Executáveis
MAIN_EXE = $(BIN_DIR)/restricao_orcamentaria
TEST_EXE = $(BIN_DIR)/test_nucleo

# pybind11 flags (ajustar conforme instalação)
PYTHON_INCLUDES = $(shell python3 -m pybind11 --includes 2>/dev/null || echo "")
PYTHON_EXT = $(shell python3-config --extension-suffix 2>/dev/null || echo ".so")
PYTHON_MODULE = $(PYTHON_DIR)/nucleo_orcamento$(PYTHON_EXT)

# ============================================================================
# TARGETS PRINCIPAIS
# ============================================================================

.PHONY: all build run test clean install python help

all: build

help:
	@echo "=== Modelo de Restrição Orçamentária ==="
	@echo ""
	@echo "Targets disponíveis:"
	@echo "  make build    - Compila o programa principal"
	@echo "  make run      - Compila e executa o programa"
	@echo "  make test     - Compila e executa os testes"
	@echo "  make python   - Compila o módulo Python (requer pybind11)"
	@echo "  make install  - Instala o módulo Python"
	@echo "  make clean    - Remove arquivos compilados"
	@echo "  make debug    - Compila em modo debug"
	@echo ""

# ============================================================================
# BUILD
# ============================================================================

build: $(MAIN_EXE)

$(MAIN_EXE): $(MAIN_SRC) | $(BIN_DIR)
	@echo "Compilando programa principal..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $<
	@echo "Compilação concluída: $@"

debug: CXXFLAGS = $(CXXFLAGS_DEBUG)
debug: $(MAIN_EXE)

# ============================================================================
# RUN
# ============================================================================

run: $(MAIN_EXE)
	@echo ""
	@echo "=== Executando programa ==="
	@echo ""
	@./$(MAIN_EXE)

# ============================================================================
# TESTS
# ============================================================================

$(TEST_EXE): $(TEST_SRC) | $(BIN_DIR)
	@echo "Compilando testes..."
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $<

test: $(TEST_EXE)
	@echo ""
	@echo "=== Executando testes ==="
	@echo ""
	@./$(TEST_EXE)

# ============================================================================
# PYTHON MODULE
# ============================================================================

python: $(PYTHON_MODULE)

$(PYTHON_MODULE): $(BINDING_SRC) | $(PYTHON_DIR)
	@echo "Compilando módulo Python..."
	@if [ -z "$(PYTHON_INCLUDES)" ]; then \
		echo "ERRO: pybind11 não encontrado. Instale com: pip install pybind11"; \
		exit 1; \
	fi
	$(CXX) $(CXXFLAGS) -shared -fPIC $(INCLUDES) $(PYTHON_INCLUDES) \
		-o $@ $<
	@echo "Módulo Python compilado: $@"

install: python
	@echo "Módulo instalado em: $(PYTHON_DIR)/"
	@ls -la $(PYTHON_MODULE)

# ============================================================================
# DIRECTORIES
# ============================================================================

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BIN_DIR): $(BUILD_DIR)
	mkdir -p $(BIN_DIR)

$(OBJ_DIR): $(BUILD_DIR)
	mkdir -p $(OBJ_DIR)

# ============================================================================
# CLEAN
# ============================================================================

clean:
	@echo "Limpando arquivos compilados..."
	rm -rf $(BUILD_DIR)
	rm -f $(PYTHON_DIR)/*.so
	rm -f $(PYTHON_DIR)/__pycache__/*.pyc
	@echo "Limpeza concluída."

# ============================================================================
# DISTRIBUTION
# ============================================================================

dist: clean
	@echo "Criando distribuição..."
	tar -czvf restricao_orcamentaria.tar.gz \
		cpp/ python/ tests/ exemplos/ \
		Makefile CMakeLists.txt README.md
	@echo "Distribuição criada: restricao_orcamentaria.tar.gz"
