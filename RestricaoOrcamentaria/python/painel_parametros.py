#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Painel de Parâmetros - Entrada de dados

Autor: Luiz Tiago Wilcke
"""

import tkinter as tk
from tkinter import ttk


class PainelParametros(ttk.Frame):
    """
    Painel para entrada dos parâmetros da restrição orçamentária.
    
    Campos:
    - Preço de X (Px)
    - Preço de Y (Py)
    - Renda (I)
    - Alpha (α) para Cobb-Douglas
    """
    
    def __init__(self, parent, cores, callback_atualizar=None):
        super().__init__(parent, style='Card.TFrame')
        
        self.cores = cores
        self.callback_atualizar = callback_atualizar
        
        # Variáveis
        self.var_precoX = tk.DoubleVar(value=10.0)
        self.var_precoY = tk.DoubleVar(value=20.0)
        self.var_renda = tk.DoubleVar(value=200.0)
        self.var_alpha = tk.DoubleVar(value=0.5)
        self.var_tipo = tk.StringVar(value="Cobb-Douglas")
        
        self._criar_widgets()
    
    def _criar_widgets(self):
        """Cria os widgets do painel."""
        # Título
        titulo = ttk.Label(self, text="⚙ PARÂMETROS", style='Titulo.TLabel')
        titulo.pack(pady=(10, 20), padx=10)
        
        # Frame de parâmetros
        frame_params = ttk.Frame(self, style='Card.TFrame')
        frame_params.pack(fill=tk.X, padx=10)
        
        # Preço X
        self._criar_campo(frame_params, "Preço X (Px):", self.var_precoX, 0)
        
        # Preço Y
        self._criar_campo(frame_params, "Preço Y (Py):", self.var_precoY, 1)
        
        # Renda
        self._criar_campo(frame_params, "Renda (I):", self.var_renda, 2)
        
        # Separador
        ttk.Separator(self, orient='horizontal').pack(fill=tk.X, pady=15, padx=10)
        
        # Função de Utilidade
        frame_util = ttk.Frame(self, style='Card.TFrame')
        frame_util.pack(fill=tk.X, padx=10)
        
        ttk.Label(frame_util, text="Função de Utilidade:", 
                 style='TLabel').pack(anchor='w')
        
        combo = ttk.Combobox(frame_util, textvariable=self.var_tipo,
                            values=["Cobb-Douglas", "Quase-Linear", "Leontief", "Linear"],
                            state='readonly', width=20)
        combo.pack(fill=tk.X, pady=5)
        combo.bind('<<ComboboxSelected>>', self._on_tipo_changed)
        
        # Alpha
        self._criar_campo(frame_util, "Alpha (α):", self.var_alpha, 0,
                         tooltip="Para Cobb-Douglas: U = X^α * Y^(1-α)")
        
        # Slider para Alpha
        self.slider_alpha = ttk.Scale(frame_util, from_=0.01, to=0.99,
                                      variable=self.var_alpha,
                                      command=self._on_slider_changed)
        self.slider_alpha.pack(fill=tk.X, pady=5)
        
        # Separador
        ttk.Separator(self, orient='horizontal').pack(fill=tk.X, pady=15, padx=10)
        
        # Botões
        frame_botoes = ttk.Frame(self, style='Card.TFrame')
        frame_botoes.pack(fill=tk.X, padx=10, pady=10)
        
        btn_calcular = ttk.Button(frame_botoes, text="📊 Calcular",
                                  command=self._on_calcular)
        btn_calcular.pack(fill=tk.X, pady=5)
        
        btn_reset = ttk.Button(frame_botoes, text="🔄 Resetar",
                              command=self.resetar)
        btn_reset.pack(fill=tk.X, pady=5)
        
        # Equação
        ttk.Separator(self, orient='horizontal').pack(fill=tk.X, pady=15, padx=10)
        
        ttk.Label(self, text="Equação:", style='TLabel').pack(anchor='w', padx=10)
        
        self.label_equacao = ttk.Label(self, text="", style='Resultado.TLabel')
        self.label_equacao.pack(padx=10, pady=5)
        
        self._atualizar_equacao()
    
    def _criar_campo(self, parent, texto, variavel, row, tooltip=None):
        """Cria um campo de entrada com label."""
        frame = ttk.Frame(parent, style='Card.TFrame')
        frame.pack(fill=tk.X, pady=5)
        
        label = ttk.Label(frame, text=texto, style='TLabel')
        label.pack(anchor='w')
        
        entrada = ttk.Entry(frame, textvariable=variavel, width=15,
                           font=('Consolas', 11))
        entrada.pack(fill=tk.X)
        entrada.bind('<Return>', self._on_calcular)
        entrada.bind('<FocusOut>', self._on_calcular)
        
        if tooltip:
            self._criar_tooltip(label, tooltip)
    
    def _criar_tooltip(self, widget, texto):
        """Cria tooltip para um widget."""
        def mostrar(event):
            x, y = widget.winfo_rootx() + 20, widget.winfo_rooty() + 20
            self.tooltip = tk.Toplevel(widget)
            self.tooltip.wm_overrideredirect(True)
            self.tooltip.wm_geometry(f"+{x}+{y}")
            label = tk.Label(self.tooltip, text=texto, 
                            bg=self.cores['aviso'], fg='black',
                            relief='solid', borderwidth=1)
            label.pack()
        
        def esconder(event):
            if hasattr(self, 'tooltip'):
                self.tooltip.destroy()
        
        widget.bind('<Enter>', mostrar)
        widget.bind('<Leave>', esconder)
    
    def _on_tipo_changed(self, event=None):
        """Callback quando o tipo de utilidade muda."""
        self._atualizar_equacao()
        if self.callback_atualizar:
            self.callback_atualizar()
    
    def _on_slider_changed(self, value):
        """Callback quando o slider de alpha muda."""
        self._atualizar_equacao()
    
    def _on_calcular(self, event=None):
        """Callback do botão calcular."""
        self._atualizar_equacao()
        if self.callback_atualizar:
            self.callback_atualizar()
    
    def _atualizar_equacao(self):
        """Atualiza a exibição da equação."""
        try:
            px = self.var_precoX.get()
            py = self.var_precoY.get()
            renda = self.var_renda.get()
            
            equacao = f"{px:.2f}·X + {py:.2f}·Y = {renda:.2f}"
            self.label_equacao.config(text=equacao)
        except:
            pass
    
    def obter_parametros(self):
        """Retorna os parâmetros atuais."""
        return {
            'precoX': self.var_precoX.get(),
            'precoY': self.var_precoY.get(),
            'renda': self.var_renda.get(),
            'alpha': self.var_alpha.get(),
            'tipo': self.var_tipo.get()
        }
    
    def definir_parametros(self, params):
        """Define os parâmetros."""
        if 'precoX' in params:
            self.var_precoX.set(params['precoX'])
        if 'precoY' in params:
            self.var_precoY.set(params['precoY'])
        if 'renda' in params:
            self.var_renda.set(params['renda'])
        if 'alpha' in params:
            self.var_alpha.set(params['alpha'])
        self._atualizar_equacao()
    
    def resetar(self):
        """Reseta para valores padrão."""
        self.var_precoX.set(10.0)
        self.var_precoY.set(20.0)
        self.var_renda.set(200.0)
        self.var_alpha.set(0.5)
        self._atualizar_equacao()
        if self.callback_atualizar:
            self.callback_atualizar()
