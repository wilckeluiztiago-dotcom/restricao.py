cmake_minimum_required(VERSION 3.14)
project(RestricaoOrcamentaria VERSION 1.0 LANGUAGES CXX)

# C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -O2")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/cpp/include)

# ============================================================================
# STANDALONE C++ EXECUTABLE
# ============================================================================

add_executable(restricao_orcamentaria
    cpp/src/main.cpp
)

target_compile_definitions(restricao_orcamentaria PRIVATE
    PRECISAO_DIGITOS=5
)

# ============================================================================
# PYTHON MODULE (pybind11)
# ============================================================================

# Find Python
find_package(Python3 COMPONENTS Interpreter Development REQUIRED)

# Try to find pybind11
find_package(pybind11 QUIET)

if(pybind11_FOUND)
    message(STATUS "Found pybind11: ${pybind11_DIR}")
    
    pybind11_add_module(nucleo_orcamento
        cpp/bindings/python_bindings.cpp
    )
    
    target_include_directories(nucleo_orcamento PRIVATE
        ${CMAKE_SOURCE_DIR}/cpp/include
    )
    
    # Install the module to python directory
    install(TARGETS nucleo_orcamento
        LIBRARY DESTINATION ${CMAKE_SOURCE_DIR}/python
    )
else()
    message(WARNING "pybind11 not found. Python module will not be built.")
    message(STATUS "Install pybind11: pip install pybind11")
endif()

# ============================================================================
# TESTS
# ============================================================================

enable_testing()

# Test executable
add_executable(test_nucleo
    tests/test_cpp/test_nucleo.cpp
)

target_include_directories(test_nucleo PRIVATE
    ${CMAKE_SOURCE_DIR}/cpp/include
)

add_test(NAME TestNucleo COMMAND test_nucleo)

# ============================================================================
# INSTALL
# ============================================================================

install(TARGETS restricao_orcamentaria
    RUNTIME DESTINATION bin
)

# ============================================================================
# CUSTOM TARGETS
# ============================================================================

# Run the main program
add_custom_target(run
    COMMAND $<TARGET_FILE:restricao_orcamentaria>
    DEPENDS restricao_orcamentaria
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    COMMENT "Executando programa principal..."
)

# Run tests
add_custom_target(check
    COMMAND ${CMAKE_CTEST_COMMAND} --verbose
    DEPENDS test_nucleo
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    COMMENT "Executando testes..."
)

# Build Python module and copy
if(pybind11_FOUND)
    add_custom_target(python_install
        COMMAND ${CMAKE_COMMAND} --install ${CMAKE_BINARY_DIR} --prefix ${CMAKE_SOURCE_DIR}
        DEPENDS nucleo_orcamento
        COMMENT "Instalando módulo Python..."
    )
endif()
