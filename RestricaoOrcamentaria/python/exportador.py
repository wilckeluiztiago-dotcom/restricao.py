#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Exportador - Exportação de resultados

Autor: Luiz Tiago Wilcke
"""

import os
import csv
from datetime import datetime


class Exportador:
    """
    Classe para exportar resultados em diversos formatos.
    
    Formatos suportados:
    - CSV (dados tabulares)
    - PDF (relatório completo)
    - PNG/SVG (gráfico)
    - JSON (dados estruturados)
    """
    
    AUTOR = "Luiz Tiago Wilcke"
    
    def __init__(self):
        self.timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    
    def exportar_csv(self, arquivo, params, resultados, cenarios=None):
        """
        Exporta resultados para CSV.
        
        Args:
            arquivo: Caminho do arquivo de saída
            params: Dicionário com parâmetros
            resultados: Dicionário com resultados
            cenarios: Lista opcional de cenários
        """
        with open(arquivo, 'w', newline='', encoding='utf-8') as f:
            writer = csv.writer(f)
            
            # Cabeçalho
            writer.writerow(['# Modelo de Restrição Orçamentária'])
            writer.writerow([f'# Autor: {self.AUTOR}'])
            writer.writerow([f'# Data: {self.timestamp}'])
            writer.writerow([])
            
            # Parâmetros
            writer.writerow(['=== PARÂMETROS ==='])
            writer.writerow(['Parâmetro', 'Valor'])
            writer.writerow(['Preço X (Px)', f"{params['precoX']:.5f}"])
            writer.writerow(['Preço Y (Py)', f"{params['precoY']:.5f}"])
            writer.writerow(['Renda (I)', f"{params['renda']:.5f}"])
            writer.writerow(['Alpha (α)', f"{params.get('alpha', 0.5):.5f}"])
            writer.writerow([])
            
            # Resultados
            writer.writerow(['=== RESULTADOS ==='])
            writer.writerow(['Métrica', 'Valor'])
            for chave, valor in resultados.items():
                if isinstance(valor, float):
                    writer.writerow([chave, f"{valor:.5f}"])
                else:
                    writer.writerow([chave, str(valor)])
            
            # Cenários (se houver)
            if cenarios:
                writer.writerow([])
                writer.writerow(['=== CENÁRIOS ==='])
                writer.writerow(['Nome', 'Px', 'Py', 'Renda', 'X*', 'Y*', 'U*'])
                for c in cenarios:
                    p = c['parametros']
                    r = c['resultados']
                    writer.writerow([
                        c['nome'],
                        f"{p['precoX']:.5f}",
                        f"{p['precoY']:.5f}",
                        f"{p['renda']:.5f}",
                        f"{r['xOtimo']:.5f}",
                        f"{r['yOtimo']:.5f}",
                        f"{r['utilidade']:.5f}"
                    ])
    
    def exportar_pdf(self, arquivo, params, resultados, visualizador=None):
        """
        Exporta relatório completo para PDF.
        
        Requer: reportlab ou matplotlib
        """
        try:
            from reportlab.lib.pagesizes import letter
            from reportlab.pdfgen import canvas
            from reportlab.lib.units import inch
            
            c = canvas.Canvas(arquivo, pagesize=letter)
            width, height = letter
            
            # Título
            c.setFont("Helvetica-Bold", 18)
            c.drawString(1*inch, height - 1*inch, "Modelo de Restrição Orçamentária")
            
            c.setFont("Helvetica", 10)
            c.drawString(1*inch, height - 1.3*inch, f"Autor: {self.AUTOR}")
            c.drawString(1*inch, height - 1.5*inch, f"Data: {self.timestamp}")
            
            # Parâmetros
            y = height - 2.2*inch
            c.setFont("Helvetica-Bold", 12)
            c.drawString(1*inch, y, "PARÂMETROS")
            
            c.setFont("Helvetica", 10)
            y -= 0.3*inch
            c.drawString(1*inch, y, f"Preço X (Px): {params['precoX']:.5f}")
            y -= 0.2*inch
            c.drawString(1*inch, y, f"Preço Y (Py): {params['precoY']:.5f}")
            y -= 0.2*inch
            c.drawString(1*inch, y, f"Renda (I): {params['renda']:.5f}")
            y -= 0.2*inch
            c.drawString(1*inch, y, f"Alpha (α): {params.get('alpha', 0.5):.5f}")
            
            # Resultados
            y -= 0.5*inch
            c.setFont("Helvetica-Bold", 12)
            c.drawString(1*inch, y, "RESULTADOS")
            
            c.setFont("Helvetica", 10)
            campos = [
                ('Intercepto X', 'interceptoX'),
                ('Intercepto Y', 'interceptoY'),
                ('Inclinação', 'inclinacao'),
                ('X Ótimo', 'xOtimo'),
                ('Y Ótimo', 'yOtimo'),
                ('Utilidade', 'utilidade'),
                ('TMS', 'tms'),
                ('Gasto Total', 'gastoTotal')
            ]
            
            for nome, chave in campos:
                y -= 0.2*inch
                valor = resultados.get(chave, 0)
                c.drawString(1*inch, y, f"{nome}: {valor:.5f}")
            
            # Salvar
            c.save()
            
        except ImportError:
            # Fallback: salvar como texto
            with open(arquivo.replace('.pdf', '.txt'), 'w') as f:
                f.write(self._gerar_relatorio_texto(params, resultados))
    
    def exportar_json(self, arquivo, params, resultados, cenarios=None):
        """Exporta para JSON."""
        import json
        
        dados = {
            'meta': {
                'autor': self.AUTOR,
                'timestamp': self.timestamp,
                'versao': '1.0'
            },
            'parametros': params,
            'resultados': resultados
        }
        
        if cenarios:
            dados['cenarios'] = cenarios
        
        with open(arquivo, 'w', encoding='utf-8') as f:
            json.dump(dados, f, indent=2, ensure_ascii=False)
    
    def _gerar_relatorio_texto(self, params, resultados):
        """Gera relatório em formato texto."""
        linhas = [
            "=" * 60,
            "MODELO DE RESTRIÇÃO ORÇAMENTÁRIA",
            "=" * 60,
            f"Autor: {self.AUTOR}",
            f"Data: {self.timestamp}",
            "",
            "--- PARÂMETROS ---",
            f"Preço X (Px):     {params['precoX']:.5f}",
            f"Preço Y (Py):     {params['precoY']:.5f}",
            f"Renda (I):        {params['renda']:.5f}",
            f"Alpha (α):        {params.get('alpha', 0.5):.5f}",
            "",
            "--- RESTRIÇÃO ORÇAMENTÁRIA ---",
            f"Equação: {params['precoX']:.2f}·X + {params['precoY']:.2f}·Y = {params['renda']:.2f}",
            f"Intercepto X:     {resultados['interceptoX']:.5f}",
            f"Intercepto Y:     {resultados['interceptoY']:.5f}",
            f"Inclinação:       {resultados['inclinacao']:.5f}",
            "",
            "--- PONTO ÓTIMO ---",
            f"X* (ótimo):       {resultados['xOtimo']:.5f}",
            f"Y* (ótimo):       {resultados['yOtimo']:.5f}",
            f"Utilidade U*:     {resultados['utilidade']:.5f}",
            f"TMS:              {resultados['tms']:.5f}",
            "",
            "--- GASTOS ---",
            f"Gasto em X:       {resultados['gastoX']:.5f}",
            f"Gasto em Y:       {resultados['gastoY']:.5f}",
            f"Gasto Total:      {resultados['gastoTotal']:.5f}",
            f"% Renda em X:     {resultados['proporcaoX']:.5f}%",
            f"% Renda em Y:     {resultados['proporcaoY']:.5f}%",
            "",
            "=" * 60
        ]
        return "\n".join(linhas)
