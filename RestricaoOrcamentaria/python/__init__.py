#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Modelo de Restrição Orçamentária - Pacote Python

Autor: Luiz Tiago Wilcke
Versão: 1.0

Sistema de análise econômica para estudo de restrição orçamentária,
otimização do consumidor, curvas de indiferença e análise de elasticidades.

Equação fundamental: Px·X + Py·Y = I

Componentes:
- interface_principal: Janela principal da aplicação
- painel_parametros: Entrada de parâmetros
- visualizador_grafico: Plotagem com matplotlib
- painel_resultados: Exibição de resultados numéricos
- gerenciador_cenarios: Comparação de cenários
- exportador: Exportação de resultados
"""

__author__ = "Luiz Tiago Wilcke"
__version__ = "1.0"
__license__ = "MIT"

# Tentar importar o módulo C++ compilado
try:
    from .nucleo_orcamento import *
    NUCLEO_CPP_DISPONIVEL = True
except ImportError:
    NUCLEO_CPP_DISPONIVEL = False

# Importar módulos Python
from .interface_principal import InterfacePrincipal
from .painel_parametros import PainelParametros
from .visualizador_grafico import VisualizadorGrafico
from .painel_resultados import PainelResultados
from .gerenciador_cenarios import GerenciadorCenarios
from .exportador import Exportador

__all__ = [
    'InterfacePrincipal',
    'PainelParametros',
    'VisualizadorGrafico',
    'PainelResultados',
    'GerenciadorCenarios',
    'Exportador',
    'NUCLEO_CPP_DISPONIVEL'
]


def main():
    """Função principal para iniciar a aplicação."""
    app = InterfacePrincipal()
    app.mainloop()


if __name__ == "__main__":
    main()
