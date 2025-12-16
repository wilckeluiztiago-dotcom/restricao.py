#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Visualizador Gráfico - Plotagem com Matplotlib

Autor: Luiz Tiago Wilcke
"""

import tkinter as tk
from tkinter import ttk
import numpy as np

try:
    import matplotlib
    matplotlib.use('TkAgg')
    from matplotlib.backends.backend_tkagg import FigureCanvasTkAgg, NavigationToolbar2Tk
    from matplotlib.figure import Figure
    MATPLOTLIB_DISPONIVEL = True
except ImportError:
    MATPLOTLIB_DISPONIVEL = False


class VisualizadorGrafico(ttk.Frame):
    """
    Visualizador gráfico usando matplotlib.
    
    Exibe:
    - Reta orçamentária
    - Curva de indiferença
    - Ponto ótimo
    - Área do conjunto orçamentário
    """
    
    def __init__(self, parent, cores):
        super().__init__(parent, style='Card.TFrame')
        
        self.cores = cores
        
        if not MATPLOTLIB_DISPONIVEL:
            self._criar_fallback()
            return
        
        self._criar_grafico()
    
    def _criar_fallback(self):
        """Cria interface de fallback quando matplotlib não está disponível."""
        label = ttk.Label(self, 
                         text="⚠ Matplotlib não disponível\n\n"
                              "Instale com: pip install matplotlib",
                         style='TLabel', justify=tk.CENTER)
        label.pack(expand=True)
    
    def _criar_grafico(self):
        """Cria o canvas do matplotlib."""
        # Figura
        self.figura = Figure(figsize=(8, 6), dpi=100, 
                            facecolor=self.cores['bg_secundario'])
        self.ax = self.figura.add_subplot(111)
        self._configurar_eixos()
        
        # Canvas
        self.canvas = FigureCanvasTkAgg(self.figura, master=self)
        self.canvas_widget = self.canvas.get_tk_widget()
        self.canvas_widget.pack(fill=tk.BOTH, expand=True)
        
        # Toolbar
        toolbar_frame = ttk.Frame(self, style='Card.TFrame')
        toolbar_frame.pack(fill=tk.X)
        self.toolbar = NavigationToolbar2Tk(self.canvas, toolbar_frame)
        self.toolbar.update()
    
    def _configurar_eixos(self):
        """Configura a aparência dos eixos."""
        self.ax.set_facecolor(self.cores['bg_secundario'])
        self.ax.tick_params(colors=self.cores['texto'])
        self.ax.spines['bottom'].set_color(self.cores['texto'])
        self.ax.spines['top'].set_color(self.cores['texto'])
        self.ax.spines['left'].set_color(self.cores['texto'])
        self.ax.spines['right'].set_color(self.cores['texto'])
        self.ax.xaxis.label.set_color(self.cores['texto'])
        self.ax.yaxis.label.set_color(self.cores['texto'])
        self.ax.title.set_color(self.cores['texto'])
    
    def plotar_restricao(self, params, resultados):
        """
        Plota a restrição orçamentária e curva de indiferença.
        
        Args:
            params: Dicionário com parâmetros (precoX, precoY, renda, alpha)
            resultados: Dicionário com resultados calculados
        """
        if not MATPLOTLIB_DISPONIVEL:
            return
        
        self.ax.clear()
        self._configurar_eixos()
        
        px = params['precoX']
        py = params['precoY']
        renda = params['renda']
        alpha = params.get('alpha', 0.5)
        
        interX = resultados['interceptoX']
        interY = resultados['interceptoY']
        xOtimo = resultados['xOtimo']
        yOtimo = resultados['yOtimo']
        utilidade = resultados['utilidade']
        
        # Margem para o gráfico
        x_max = interX * 1.2
        y_max = interY * 1.2
        
        # 1. Área do conjunto orçamentário (triângulo sombreado)
        triangulo_x = [0, interX, 0]
        triangulo_y = [0, 0, interY]
        self.ax.fill(triangulo_x, triangulo_y, 
                    alpha=0.15, color=self.cores['sucesso'],
                    label='Conjunto Viável')
        
        # 2. Reta orçamentária
        x_reta = np.linspace(0, interX, 100)
        y_reta = (renda - px * x_reta) / py
        self.ax.plot(x_reta, y_reta, 
                    color=self.cores['destaque'], 
                    linewidth=2.5,
                    label=f'Restrição: {px:.1f}X + {py:.1f}Y = {renda:.1f}')
        
        # 3. Curva de indiferença passando pelo ponto ótimo
        if utilidade > 0 and alpha > 0 and alpha < 1:
            # Para Cobb-Douglas: Y = (U / X^α)^(1/(1-α))
            x_curva = np.linspace(0.01 * x_max, x_max, 200)
            try:
                y_curva = (utilidade / np.power(x_curva, alpha)) ** (1 / (1 - alpha))
                # Filtrar valores válidos
                mask = (y_curva > 0) & (y_curva < y_max * 2)
                self.ax.plot(x_curva[mask], y_curva[mask],
                           color=self.cores['aviso'],
                           linewidth=2,
                           linestyle='--',
                           label=f'Curva Indiferença (U = {utilidade:.5f})')
            except:
                pass
        
        # 4. Ponto ótimo
        self.ax.scatter([xOtimo], [yOtimo], 
                       color=self.cores['sucesso'],
                       s=150, zorder=5, 
                       edgecolors='white', linewidths=2,
                       label=f'Ótimo: ({xOtimo:.5f}, {yOtimo:.5f})')
        
        # 5. Interceptos
        self.ax.scatter([interX], [0], color=self.cores['destaque'], s=80, zorder=5)
        self.ax.scatter([0], [interY], color=self.cores['destaque'], s=80, zorder=5)
        
        # 6. Linhas de referência do ponto ótimo
        self.ax.axhline(y=yOtimo, color=self.cores['texto'], 
                       linestyle=':', alpha=0.3, linewidth=1)
        self.ax.axvline(x=xOtimo, color=self.cores['texto'], 
                       linestyle=':', alpha=0.3, linewidth=1)
        
        # 7. Anotações
        self.ax.annotate(f'I/Px = {interX:.5f}', 
                        xy=(interX, 0), 
                        xytext=(interX + 0.5, 0.5),
                        color=self.cores['texto'],
                        fontsize=9)
        self.ax.annotate(f'I/Py = {interY:.5f}', 
                        xy=(0, interY), 
                        xytext=(0.5, interY + 0.3),
                        color=self.cores['texto'],
                        fontsize=9)
        self.ax.annotate(f'E*', 
                        xy=(xOtimo, yOtimo), 
                        xytext=(xOtimo + 1, yOtimo + 0.5),
                        color=self.cores['sucesso'],
                        fontsize=11, fontweight='bold')
        
        # Configuração final
        self.ax.set_xlabel('Quantidade de X', fontsize=11, color=self.cores['texto'])
        self.ax.set_ylabel('Quantidade de Y', fontsize=11, color=self.cores['texto'])
        self.ax.set_title('Restrição Orçamentária e Equilíbrio do Consumidor', 
                         fontsize=13, fontweight='bold', color=self.cores['texto'])
        
        self.ax.set_xlim(0, x_max)
        self.ax.set_ylim(0, y_max)
        
        self.ax.legend(loc='upper right', fontsize=9, 
                      facecolor=self.cores['bg_secundario'],
                      edgecolor=self.cores['texto'],
                      labelcolor=self.cores['texto'])
        
        self.ax.grid(True, alpha=0.2, color=self.cores['texto'])
        
        self.figura.tight_layout()
        self.canvas.draw()
    
    def salvar_grafico(self, caminho):
        """Salva o gráfico em arquivo."""
        if MATPLOTLIB_DISPONIVEL:
            self.figura.savefig(caminho, 
                               dpi=150, 
                               facecolor=self.cores['bg_secundario'],
                               bbox_inches='tight')
