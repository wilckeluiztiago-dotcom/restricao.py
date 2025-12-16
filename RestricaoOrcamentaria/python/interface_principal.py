#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Modelo de Restrição Orçamentária - Interface Gráfica Principal

Autor: Luiz Tiago Wilcke
Versão: 1.0

Interface gráfica para análise de restrição orçamentária usando
núcleo matemático em C++ e visualização com matplotlib.
"""

import tkinter as tk
from tkinter import ttk, messagebox, filedialog
import sys
import os

# Adiciona o diretório atual ao path para importar módulos locais
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from painel_parametros import PainelParametros
from visualizador_grafico import VisualizadorGrafico
from painel_resultados import PainelResultados
from gerenciador_cenarios import GerenciadorCenarios
from exportador import Exportador


class InterfacePrincipal(tk.Tk):
    """
    Janela principal da aplicação de Restrição Orçamentária.
    
    Integra todos os componentes:
    - Painel de parâmetros (entrada de dados)
    - Visualizador gráfico (matplotlib)
    - Painel de resultados (valores numéricos)
    - Gerenciador de cenários (comparações)
    """
    
    TITULO = "Modelo de Restrição Orçamentária"
    AUTOR = "Luiz Tiago Wilcke"
    VERSAO = "1.0"
    
    def __init__(self):
        super().__init__()
        
        self.title(f"{self.TITULO} v{self.VERSAO}")
        self.geometry("1400x900")
        self.minsize(1200, 700)
        
        # Cores do tema
        self.cores = {
            'bg': '#1a1a2e',
            'bg_secundario': '#16213e',
            'texto': '#eaeaea',
            'acento': '#0f3460',
            'destaque': '#e94560',
            'sucesso': '#00b894',
            'aviso': '#fdcb6e'
        }
        
        self.configure(bg=self.cores['bg'])
        
        # Configurar estilo
        self._configurar_estilo()
        
        # Criar componentes
        self._criar_menu()
        self._criar_layout()
        self._criar_barra_status()
        
        # Variáveis de estado
        self.cenarios = []
        self.cenario_atual = None
        
        # Inicializar com valores padrão
        self.atualizar_calculos()
        
        # Bind de eventos
        self.bind('<F5>', lambda e: self.atualizar_calculos())
        self.bind('<Control-s>', lambda e: self.salvar_cenario())
        self.bind('<Control-e>', lambda e: self.exportar_resultados())
        
    def _configurar_estilo(self):
        """Configura o estilo visual dos widgets ttk."""
        estilo = ttk.Style()
        estilo.theme_use('clam')
        
        # Frame
        estilo.configure('TFrame', background=self.cores['bg'])
        estilo.configure('Card.TFrame', background=self.cores['bg_secundario'])
        
        # Label
        estilo.configure('TLabel', 
                        background=self.cores['bg'],
                        foreground=self.cores['texto'],
                        font=('Segoe UI', 10))
        estilo.configure('Titulo.TLabel',
                        font=('Segoe UI', 14, 'bold'),
                        foreground=self.cores['destaque'])
        estilo.configure('Resultado.TLabel',
                        font=('Consolas', 11),
                        foreground=self.cores['sucesso'])
        
        # Button
        estilo.configure('TButton',
                        background=self.cores['acento'],
                        foreground=self.cores['texto'],
                        font=('Segoe UI', 10),
                        padding=(10, 5))
        estilo.map('TButton',
                   background=[('active', self.cores['destaque'])])
        
        # Entry
        estilo.configure('TEntry',
                        fieldbackground=self.cores['bg_secundario'],
                        foreground=self.cores['texto'],
                        font=('Consolas', 11))
        
        # Notebook (abas)
        estilo.configure('TNotebook',
                        background=self.cores['bg'])
        estilo.configure('TNotebook.Tab',
                        background=self.cores['acento'],
                        foreground=self.cores['texto'],
                        padding=(15, 8),
                        font=('Segoe UI', 10))
        estilo.map('TNotebook.Tab',
                   background=[('selected', self.cores['destaque'])])
    
    def _criar_menu(self):
        """Cria a barra de menu."""
        self.menu_bar = tk.Menu(self, bg=self.cores['bg_secundario'], 
                                fg=self.cores['texto'])
        self.config(menu=self.menu_bar)
        
        # Menu Arquivo
        menu_arquivo = tk.Menu(self.menu_bar, tearoff=0,
                               bg=self.cores['bg_secundario'],
                               fg=self.cores['texto'])
        menu_arquivo.add_command(label="Novo Cenário", 
                                 command=self.novo_cenario,
                                 accelerator="Ctrl+N")
        menu_arquivo.add_command(label="Salvar Cenário", 
                                 command=self.salvar_cenario,
                                 accelerator="Ctrl+S")
        menu_arquivo.add_separator()
        menu_arquivo.add_command(label="Exportar CSV", 
                                 command=lambda: self.exportar_resultados('csv'))
        menu_arquivo.add_command(label="Exportar PDF", 
                                 command=lambda: self.exportar_resultados('pdf'))
        menu_arquivo.add_command(label="Exportar Gráfico", 
                                 command=lambda: self.exportar_resultados('png'))
        menu_arquivo.add_separator()
        menu_arquivo.add_command(label="Sair", command=self.quit)
        self.menu_bar.add_cascade(label="Arquivo", menu=menu_arquivo)
        
        # Menu Editar
        menu_editar = tk.Menu(self.menu_bar, tearoff=0,
                              bg=self.cores['bg_secundario'],
                              fg=self.cores['texto'])
        menu_editar.add_command(label="Atualizar Cálculos", 
                                command=self.atualizar_calculos,
                                accelerator="F5")
        menu_editar.add_command(label="Limpar Parâmetros", 
                                command=self.limpar_parametros)
        menu_editar.add_separator()
        menu_editar.add_command(label="Preset: Exemplo 1", 
                                command=lambda: self.carregar_preset(1))
        menu_editar.add_command(label="Preset: Exemplo 2", 
                                command=lambda: self.carregar_preset(2))
        menu_editar.add_command(label="Preset: Exemplo 3", 
                                command=lambda: self.carregar_preset(3))
        self.menu_bar.add_cascade(label="Editar", menu=menu_editar)
        
        # Menu Ferramentas
        menu_ferramentas = tk.Menu(self.menu_bar, tearoff=0,
                                   bg=self.cores['bg_secundario'],
                                   fg=self.cores['texto'])
        menu_ferramentas.add_command(label="Comparar Cenários", 
                                     command=self.abrir_comparador)
        menu_ferramentas.add_command(label="Análise de Elasticidade", 
                                     command=self.abrir_elasticidades)
        menu_ferramentas.add_command(label="Simulação de Inflação", 
                                     command=self.simular_inflacao)
        self.menu_bar.add_cascade(label="Ferramentas", menu=menu_ferramentas)
        
        # Menu Ajuda
        menu_ajuda = tk.Menu(self.menu_bar, tearoff=0,
                             bg=self.cores['bg_secundario'],
                             fg=self.cores['texto'])
        menu_ajuda.add_command(label="Documentação", command=self.mostrar_ajuda)
        menu_ajuda.add_command(label="Sobre", command=self.mostrar_sobre)
        self.menu_bar.add_cascade(label="Ajuda", menu=menu_ajuda)
    
    def _criar_layout(self):
        """Cria o layout principal com os painéis."""
        # Container principal
        self.container = ttk.Frame(self, style='TFrame')
        self.container.pack(fill=tk.BOTH, expand=True, padx=10, pady=10)
        
        # Painel esquerdo (parâmetros)
        frame_esquerdo = ttk.Frame(self.container, style='TFrame')
        frame_esquerdo.pack(side=tk.LEFT, fill=tk.Y, padx=(0, 10))
        
        self.painel_parametros = PainelParametros(
            frame_esquerdo, 
            cores=self.cores,
            callback_atualizar=self.atualizar_calculos
        )
        self.painel_parametros.pack(fill=tk.BOTH, expand=True)
        
        # Painel central (gráfico)
        frame_central = ttk.Frame(self.container, style='TFrame')
        frame_central.pack(side=tk.LEFT, fill=tk.BOTH, expand=True, padx=(0, 10))
        
        self.visualizador = VisualizadorGrafico(
            frame_central, 
            cores=self.cores
        )
        self.visualizador.pack(fill=tk.BOTH, expand=True)
        
        # Painel direito (resultados)
        frame_direito = ttk.Frame(self.container, style='TFrame')
        frame_direito.pack(side=tk.RIGHT, fill=tk.Y)
        
        self.painel_resultados = PainelResultados(
            frame_direito, 
            cores=self.cores
        )
        self.painel_resultados.pack(fill=tk.BOTH, expand=True)
    
    def _criar_barra_status(self):
        """Cria a barra de status inferior."""
        self.barra_status = ttk.Frame(self, style='Card.TFrame')
        self.barra_status.pack(side=tk.BOTTOM, fill=tk.X)
        
        self.label_status = ttk.Label(
            self.barra_status,
            text=f" ✓ Pronto | Autor: {self.AUTOR}",
            style='TLabel'
        )
        self.label_status.pack(side=tk.LEFT, padx=10, pady=5)
        
        self.label_cenarios = ttk.Label(
            self.barra_status,
            text="Cenários: 0",
            style='TLabel'
        )
        self.label_cenarios.pack(side=tk.RIGHT, padx=10, pady=5)
    
    def atualizar_status(self, mensagem):
        """Atualiza a mensagem da barra de status."""
        self.label_status.config(text=f" {mensagem}")
        self.update_idletasks()
    
    def atualizar_calculos(self, event=None):
        """
        Atualiza todos os cálculos com os parâmetros atuais.
        """
        try:
            # Obter parâmetros
            params = self.painel_parametros.obter_parametros()
            
            # Validar
            if not self._validar_parametros(params):
                return
            
            # Calcular resultados (usando Python puro como fallback)
            resultados = self._calcular_resultados(params)
            
            # Atualizar visualização
            self.visualizador.plotar_restricao(params, resultados)
            
            # Atualizar painel de resultados
            self.painel_resultados.atualizar(resultados)
            
            self.atualizar_status("✓ Cálculos atualizados com sucesso")
            
        except Exception as e:
            self.atualizar_status(f"✗ Erro: {str(e)}")
            messagebox.showerror("Erro", f"Erro ao calcular: {str(e)}")
    
    def _validar_parametros(self, params):
        """Valida os parâmetros de entrada."""
        if params['precoX'] <= 0:
            messagebox.showwarning("Aviso", "Preço de X deve ser positivo!")
            return False
        if params['precoY'] <= 0:
            messagebox.showwarning("Aviso", "Preço de Y deve ser positivo!")
            return False
        if params['renda'] < 0:
            messagebox.showwarning("Aviso", "Renda não pode ser negativa!")
            return False
        return True
    
    def _calcular_resultados(self, params):
        """
        Calcula os resultados da restrição orçamentária.
        Implementação em Python puro (fallback caso o módulo C++ não esteja disponível).
        """
        import math
        
        px = params['precoX']
        py = params['precoY']
        renda = params['renda']
        alpha = params.get('alpha', 0.5)
        
        # Interceptos
        interX = renda / px
        interY = renda / py
        inclinacao = -px / py
        
        # Cesta ótima (Cobb-Douglas)
        xOtimo = alpha * renda / px
        yOtimo = (1 - alpha) * renda / py
        
        # Utilidade
        if xOtimo > 0 and yOtimo > 0:
            utilidade = (xOtimo ** alpha) * (yOtimo ** (1 - alpha))
        else:
            utilidade = 0
        
        # TMS
        if xOtimo > 0:
            tms = (alpha * yOtimo) / ((1 - alpha) * xOtimo)
        else:
            tms = 0
        
        # Gastos
        gastoX = px * xOtimo
        gastoY = py * yOtimo
        
        return {
            'interceptoX': round(interX, 5),
            'interceptoY': round(interY, 5),
            'inclinacao': round(inclinacao, 5),
            'xOtimo': round(xOtimo, 5),
            'yOtimo': round(yOtimo, 5),
            'utilidade': round(utilidade, 5),
            'tms': round(tms, 5),
            'gastoX': round(gastoX, 5),
            'gastoY': round(gastoY, 5),
            'gastoTotal': round(gastoX + gastoY, 5),
            'proporcaoX': round(gastoX / renda * 100, 5) if renda > 0 else 0,
            'proporcaoY': round(gastoY / renda * 100, 5) if renda > 0 else 0,
            'areaConjunto': round(0.5 * interX * interY, 5)
        }
    
    def novo_cenario(self):
        """Cria um novo cenário a partir dos parâmetros atuais."""
        params = self.painel_parametros.obter_parametros()
        resultados = self._calcular_resultados(params)
        
        nome = f"Cenário {len(self.cenarios) + 1}"
        cenario = {
            'nome': nome,
            'parametros': params.copy(),
            'resultados': resultados.copy()
        }
        self.cenarios.append(cenario)
        self.label_cenarios.config(text=f"Cenários: {len(self.cenarios)}")
        self.atualizar_status(f"✓ {nome} criado")
    
    def salvar_cenario(self):
        """Salva o cenário atual."""
        self.novo_cenario()
    
    def limpar_parametros(self):
        """Limpa os parâmetros para valores padrão."""
        self.painel_parametros.resetar()
        self.atualizar_calculos()
    
    def carregar_preset(self, numero):
        """Carrega um preset de parâmetros."""
        presets = {
            1: {'precoX': 10, 'precoY': 20, 'renda': 200, 'alpha': 0.5},
            2: {'precoX': 5, 'precoY': 10, 'renda': 100, 'alpha': 0.3},
            3: {'precoX': 15, 'precoY': 25, 'renda': 300, 'alpha': 0.6}
        }
        
        if numero in presets:
            self.painel_parametros.definir_parametros(presets[numero])
            self.atualizar_calculos()
            self.atualizar_status(f"✓ Preset {numero} carregado")
    
    def exportar_resultados(self, formato='csv'):
        """Exporta os resultados para arquivo."""
        params = self.painel_parametros.obter_parametros()
        resultados = self._calcular_resultados(params)
        
        exportador = Exportador()
        arquivo = filedialog.asksaveasfilename(
            defaultextension=f".{formato}",
            filetypes=[(f"{formato.upper()}", f"*.{formato}")]
        )
        
        if arquivo:
            if formato == 'csv':
                exportador.exportar_csv(arquivo, params, resultados)
            elif formato == 'pdf':
                exportador.exportar_pdf(arquivo, params, resultados, self.visualizador)
            elif formato == 'png':
                self.visualizador.salvar_grafico(arquivo)
            
            self.atualizar_status(f"✓ Exportado para {arquivo}")
    
    def abrir_comparador(self):
        """Abre janela de comparação de cenários."""
        if len(self.cenarios) < 2:
            messagebox.showinfo("Info", "Crie pelo menos 2 cenários para comparar.")
            return
        
        janela = tk.Toplevel(self)
        janela.title("Comparação de Cenários")
        janela.geometry("800x600")
        janela.configure(bg=self.cores['bg'])
        
        comparador = GerenciadorCenarios(janela, self.cenarios, self.cores)
        comparador.pack(fill=tk.BOTH, expand=True)
    
    def abrir_elasticidades(self):
        """Abre janela de análise de elasticidades."""
        params = self.painel_parametros.obter_parametros()
        
        # Para Cobb-Douglas, elasticidades são conhecidas
        elasticidades = {
            'elasticidadeRendaX': 1.0,
            'elasticidadeRendaY': 1.0,
            'elasticidadePrecoX': -1.0,
            'elasticidadePrecoY': -1.0,
            'elasticidadeCruzada': 0.0
        }
        
        janela = tk.Toplevel(self)
        janela.title("Análise de Elasticidades")
        janela.geometry("500x400")
        janela.configure(bg=self.cores['bg'])
        
        texto = f"""
        ANÁLISE DE ELASTICIDADES
        {"="*40}
        
        Elasticidade-Renda X:    {elasticidades['elasticidadeRendaX']:.5f}
        Elasticidade-Renda Y:    {elasticidades['elasticidadeRendaY']:.5f}
        
        Elasticidade-Preço X:    {elasticidades['elasticidadePrecoX']:.5f}
        Elasticidade-Preço Y:    {elasticidades['elasticidadePrecoY']:.5f}
        
        Elasticidade Cruzada:    {elasticidades['elasticidadeCruzada']:.5f}
        
        INTERPRETAÇÃO (Cobb-Douglas):
        - Bens são normais (elasticidade-renda = 1)
        - Demanda é unitária ao preço
        """
        
        label = ttk.Label(janela, text=texto, style='Resultado.TLabel', 
                         justify=tk.LEFT, font=('Consolas', 11))
        label.pack(padx=20, pady=20)
    
    def simular_inflacao(self):
        """Abre diálogo para simular inflação."""
        janela = tk.Toplevel(self)
        janela.title("Simulação de Inflação")
        janela.geometry("400x300")
        janela.configure(bg=self.cores['bg'])
        
        ttk.Label(janela, text="Taxa de Inflação (%):").pack(pady=10)
        
        entrada = ttk.Entry(janela)
        entrada.insert(0, "5.0")
        entrada.pack(pady=5)
        
        var_ajuste = tk.BooleanVar(value=False)
        ttk.Checkbutton(janela, text="Ajustar renda", 
                       variable=var_ajuste).pack(pady=5)
        
        def aplicar():
            try:
                taxa = float(entrada.get()) / 100
                params = self.painel_parametros.obter_parametros()
                
                params['precoX'] *= (1 + taxa)
                params['precoY'] *= (1 + taxa)
                if var_ajuste.get():
                    params['renda'] *= (1 + taxa)
                
                self.painel_parametros.definir_parametros(params)
                self.atualizar_calculos()
                janela.destroy()
                self.atualizar_status(f"✓ Inflação de {taxa*100:.1f}% aplicada")
            except ValueError:
                messagebox.showerror("Erro", "Taxa inválida")
        
        ttk.Button(janela, text="Aplicar", command=aplicar).pack(pady=20)
    
    def mostrar_ajuda(self):
        """Mostra a documentação."""
        messagebox.showinfo("Documentação", 
            "Modelo de Restrição Orçamentária\n\n"
            "Equação: Px·X + Py·Y = I\n\n"
            "Onde:\n"
            "• Px = Preço do bem X\n"
            "• Py = Preço do bem Y\n"
            "• X = Quantidade do bem X\n"
            "• Y = Quantidade do bem Y\n"
            "• I = Renda disponível\n\n"
            "Teclas de atalho:\n"
            "• F5: Atualizar cálculos\n"
            "• Ctrl+S: Salvar cenário\n"
            "• Ctrl+E: Exportar resultados")
    
    def mostrar_sobre(self):
        """Mostra informações sobre o programa."""
        messagebox.showinfo("Sobre",
            f"{self.TITULO}\n"
            f"Versão: {self.VERSAO}\n\n"
            f"Autor: {self.AUTOR}\n\n"
            "Sistema de análise econômica para\n"
            "estudo de restrição orçamentária,\n"
            "otimização do consumidor e\n"
            "análise de elasticidades.\n\n"
            "Núcleo matemático: C++\n"
            "Interface gráfica: Python/Tkinter")


def main():
    """Função principal."""
    app = InterfacePrincipal()
    app.mainloop()


if __name__ == "__main__":
    main()
