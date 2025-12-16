#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Gerenciador de Cenários - Comparação de cenários econômicos

Autor: Luiz Tiago Wilcke
"""

import tkinter as tk
from tkinter import ttk


class GerenciadorCenarios(ttk.Frame):
    """
    Gerenciador para comparação de múltiplos cenários econômicos.
    """
    
    def __init__(self, parent, cenarios, cores):
        super().__init__(parent, style='Card.TFrame')
        
        self.cenarios = cenarios
        self.cores = cores
        
        self._criar_widgets()
    
    def _criar_widgets(self):
        """Cria os widgets do gerenciador."""
        # Título
        titulo = ttk.Label(self, text="📈 COMPARAÇÃO DE CENÁRIOS", 
                          style='Titulo.TLabel')
        titulo.pack(pady=10)
        
        # Frame para tabela
        frame_tabela = ttk.Frame(self, style='Card.TFrame')
        frame_tabela.pack(fill=tk.BOTH, expand=True, padx=10, pady=10)
        
        # Treeview
        colunas = ('nome', 'px', 'py', 'renda', 'x_otimo', 'y_otimo', 'utilidade')
        self.tree = ttk.Treeview(frame_tabela, columns=colunas, show='headings',
                                height=15)
        
        # Configurar colunas
        self.tree.heading('nome', text='Cenário')
        self.tree.heading('px', text='Px')
        self.tree.heading('py', text='Py')
        self.tree.heading('renda', text='Renda')
        self.tree.heading('x_otimo', text='X*')
        self.tree.heading('y_otimo', text='Y*')
        self.tree.heading('utilidade', text='U*')
        
        for col in colunas:
            self.tree.column(col, width=100, anchor='center')
        self.tree.column('nome', width=150)
        
        # Scrollbar
        scrollbar = ttk.Scrollbar(frame_tabela, orient=tk.VERTICAL, 
                                 command=self.tree.yview)
        self.tree.configure(yscrollcommand=scrollbar.set)
        
        self.tree.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
        scrollbar.pack(side=tk.RIGHT, fill=tk.Y)
        
        # Preencher dados
        self._preencher_dados()
        
        # Frame para comparação
        frame_comp = ttk.Frame(self, style='Card.TFrame')
        frame_comp.pack(fill=tk.X, padx=10, pady=10)
        
        ttk.Label(frame_comp, text="Selecionar cenários para comparar:", 
                 style='TLabel').pack(anchor='w')
        
        frame_selecao = ttk.Frame(frame_comp, style='Card.TFrame')
        frame_selecao.pack(fill=tk.X, pady=5)
        
        ttk.Label(frame_selecao, text="Cenário 1:", style='TLabel').pack(side=tk.LEFT)
        self.combo1 = ttk.Combobox(frame_selecao, width=20, state='readonly')
        self.combo1['values'] = [c['nome'] for c in self.cenarios]
        if self.cenarios:
            self.combo1.current(0)
        self.combo1.pack(side=tk.LEFT, padx=5)
        
        ttk.Label(frame_selecao, text="Cenário 2:", style='TLabel').pack(side=tk.LEFT, padx=(20, 0))
        self.combo2 = ttk.Combobox(frame_selecao, width=20, state='readonly')
        self.combo2['values'] = [c['nome'] for c in self.cenarios]
        if len(self.cenarios) > 1:
            self.combo2.current(1)
        self.combo2.pack(side=tk.LEFT, padx=5)
        
        ttk.Button(frame_comp, text="Comparar", 
                  command=self._comparar).pack(pady=10)
        
        # Resultado da comparação
        self.texto_resultado = tk.Text(self, height=10, 
                                       bg=self.cores['bg_secundario'],
                                       fg=self.cores['texto'],
                                       font=('Consolas', 10))
        self.texto_resultado.pack(fill=tk.BOTH, expand=True, padx=10, pady=10)
    
    def _preencher_dados(self):
        """Preenche a tabela com os cenários."""
        for c in self.cenarios:
            params = c['parametros']
            res = c['resultados']
            
            self.tree.insert('', tk.END, values=(
                c['nome'],
                f"{params['precoX']:.2f}",
                f"{params['precoY']:.2f}",
                f"{params['renda']:.2f}",
                f"{res['xOtimo']:.5f}",
                f"{res['yOtimo']:.5f}",
                f"{res['utilidade']:.5f}"
            ))
    
    def _comparar(self):
        """Compara dois cenários selecionados."""
        idx1 = self.combo1.current()
        idx2 = self.combo2.current()
        
        if idx1 < 0 or idx2 < 0:
            return
        
        c1 = self.cenarios[idx1]
        c2 = self.cenarios[idx2]
        
        # Calcular variações
        def variacao_pct(v1, v2):
            if abs(v1) < 1e-10:
                return 0
            return ((v2 - v1) / v1) * 100
        
        varX = variacao_pct(c1['resultados']['xOtimo'], c2['resultados']['xOtimo'])
        varY = variacao_pct(c1['resultados']['yOtimo'], c2['resultados']['yOtimo'])
        varU = variacao_pct(c1['resultados']['utilidade'], c2['resultados']['utilidade'])
        
        diffRenda = c2['parametros']['renda'] - c1['parametros']['renda']
        diffPx = c2['parametros']['precoX'] - c1['parametros']['precoX']
        diffPy = c2['parametros']['precoY'] - c1['parametros']['precoY']
        
        resultado = f"""
╔════════════════════════════════════════════════════════════════╗
║              COMPARAÇÃO DE CENÁRIOS                            ║
╠════════════════════════════════════════════════════════════════╣
║  Cenário 1: {c1['nome']:<50}║
║  Cenário 2: {c2['nome']:<50}║
╠════════════════════════════════════════════════════════════════╣
║  DIFERENÇAS ABSOLUTAS:                                         ║
║    Δ Renda:   {diffRenda:>+12.5f}                                    ║
║    Δ Preço X: {diffPx:>+12.5f}                                    ║
║    Δ Preço Y: {diffPy:>+12.5f}                                    ║
╠════════════════════════════════════════════════════════════════╣
║  VARIAÇÕES PERCENTUAIS:                                        ║
║    X Ótimo:   {varX:>+12.5f}%                                   ║
║    Y Ótimo:   {varY:>+12.5f}%                                   ║
║    Utilidade: {varU:>+12.5f}%                                   ║
╚════════════════════════════════════════════════════════════════╝
"""
        
        self.texto_resultado.delete(1.0, tk.END)
        self.texto_resultado.insert(tk.END, resultado)
