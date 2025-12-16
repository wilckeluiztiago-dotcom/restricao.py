#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Painel de Resultados - Exibição de valores numéricos

Autor: Luiz Tiago Wilcke
"""

import tkinter as tk
from tkinter import ttk


class PainelResultados(ttk.Frame):
    """
    Painel para exibição dos resultados numéricos.
    
    Exibe com precisão de 5 dígitos:
    - Interceptos (X e Y)
    - Inclinação
    - Ponto ótimo
    - Utilidade máxima
    - Gastos e proporções
    """
    
    def __init__(self, parent, cores):
        super().__init__(parent, style='Card.TFrame')
        
        self.cores = cores
        self.labels_valores = {}
        
        self._criar_widgets()
    
    def _criar_widgets(self):
        """Cria os widgets do painel."""
        # Título
        titulo = ttk.Label(self, text="📊 RESULTADOS", style='Titulo.TLabel')
        titulo.pack(pady=(10, 15), padx=10)
        
        # Seção: Restrição Orçamentária
        self._criar_secao("RESTRIÇÃO ORÇAMENTÁRIA")
        self._criar_linha("Intercepto X (I/Px)", "interceptoX")
        self._criar_linha("Intercepto Y (I/Py)", "interceptoY")
        self._criar_linha("Inclinação (-Px/Py)", "inclinacao")
        self._criar_linha("Área Conjunto", "areaConjunto")
        
        # Separador
        ttk.Separator(self, orient='horizontal').pack(fill=tk.X, pady=10, padx=10)
        
        # Seção: Ponto Ótimo
        self._criar_secao("PONTO ÓTIMO")
        self._criar_linha("X* (ótimo)", "xOtimo")
        self._criar_linha("Y* (ótimo)", "yOtimo")
        self._criar_linha("Utilidade U*", "utilidade")
        self._criar_linha("TMS", "tms")
        
        # Separador
        ttk.Separator(self, orient='horizontal').pack(fill=tk.X, pady=10, padx=10)
        
        # Seção: Gastos
        self._criar_secao("ANÁLISE DE GASTOS")
        self._criar_linha("Gasto em X", "gastoX")
        self._criar_linha("Gasto em Y", "gastoY")
        self._criar_linha("Gasto Total", "gastoTotal")
        self._criar_linha("% Renda em X", "proporcaoX", sufixo="%")
        self._criar_linha("% Renda em Y", "proporcaoY", sufixo="%")
        
        # Separador
        ttk.Separator(self, orient='horizontal').pack(fill=tk.X, pady=10, padx=10)
        
        # Verificação
        self._criar_secao("VERIFICAÇÃO")
        self.label_verificacao = ttk.Label(self, text="", style='Resultado.TLabel')
        self.label_verificacao.pack(anchor='w', padx=15)
    
    def _criar_secao(self, titulo):
        """Cria um título de seção."""
        label = ttk.Label(self, text=f"▸ {titulo}", style='TLabel',
                         font=('Segoe UI', 10, 'bold'))
        label.pack(anchor='w', padx=10, pady=(10, 5))
    
    def _criar_linha(self, texto, chave, sufixo=""):
        """Cria uma linha de resultado."""
        frame = ttk.Frame(self, style='Card.TFrame')
        frame.pack(fill=tk.X, padx=15, pady=2)
        
        label_nome = ttk.Label(frame, text=f"{texto}:", style='TLabel',
                              width=20, anchor='w')
        label_nome.pack(side=tk.LEFT)
        
        label_valor = ttk.Label(frame, text="0.00000" + sufixo, 
                               style='Resultado.TLabel',
                               font=('Consolas', 11, 'bold'))
        label_valor.pack(side=tk.RIGHT)
        
        self.labels_valores[chave] = (label_valor, sufixo)
    
    def atualizar(self, resultados):
        """
        Atualiza os valores exibidos.
        
        Args:
            resultados: Dicionário com os resultados calculados
        """
        for chave, (label, sufixo) in self.labels_valores.items():
            if chave in resultados:
                valor = resultados[chave]
                # Formata com 5 dígitos de precisão
                texto = f"{valor:.5f}{sufixo}"
                label.config(text=texto)
        
        # Verificação
        if 'gastoTotal' in resultados and 'proporcaoX' in resultados:
            gasto = resultados['gastoTotal']
            propX = resultados['proporcaoX']
            propY = resultados['proporcaoY']
            
            # Verificar se soma das proporções = 100%
            soma = propX + propY
            if abs(soma - 100.0) < 0.01:
                self.label_verificacao.config(
                    text=f"✓ Verificado: {propX:.2f}% + {propY:.2f}% = 100%",
                    foreground=self.cores['sucesso']
                )
            else:
                self.label_verificacao.config(
                    text=f"✗ Poupança: {100 - soma:.2f}%",
                    foreground=self.cores['aviso']
                )
    
    def limpar(self):
        """Limpa todos os valores."""
        for chave, (label, sufixo) in self.labels_valores.items():
            label.config(text=f"0.00000{sufixo}")
        self.label_verificacao.config(text="")
