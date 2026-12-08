#!/usr/bin/env python3
"""
oled_preview.py — gera um PNG ilustrativo da tela da OLED (128x64) do
Dashboard IoT, reproduzindo o layout de desenhar() do .ino com dados simulados.

Uso: python tools/oled_preview.py [-o docs/prints/oled.png]
"""
import argparse
import math
from PIL import Image, ImageDraw, ImageFont

W, H, ESCALA = 128, 64, 6


def dados_simulados(n=300):
    """60 s a 200 ms: LDR com uma sombra passando, pot sendo girado devagar."""
    ldr, pot = [], []
    for i in range(n):
        sombra = 35 * math.exp(-((i - 170) / 25) ** 2)
        ldr.append(int(max(0, min(100, 62 + 6 * math.sin(i / 9) - sombra))))
        pot.append(int(max(0, min(100, 15 + 70 * (i / n)))))
    return ldr, pot


def indice_decimado(coluna, colunas, n):  # igual a historico.cpp
    if n == 0 or colunas == 0 or coluna >= colunas:
        return -1
    if n <= colunas:
        vazias = colunas - n
        return -1 if coluna < vazias else coluna - vazias
    return coluna * (n - 1) // (colunas - 1)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-o", "--saida", default="docs/prints/oled.png")
    a = ap.parse_args()

    tela = Image.new("1", (W, H), 0)
    d = ImageDraw.Draw(tela)
    fnt = ImageFont.load_default()  # fonte bitmap pequena, parecida com a 5x7 da Adafruit GFX
    ldr, pot = dados_simulados()

    d.text((0, -1), "192.168.0.42", fill=1, font=fnt)
    d.text((110, -1), "c2", fill=1, font=fnt)
    d.text((0, 9), f"LDR {ldr[-1]:3d}%   POT {pot[-1]:3d}%", fill=1, font=fnt)
    d.line([(0, 19), (W - 1, 19)], fill=1)

    y0, alt = 21, H - 21
    ant = None
    for x in range(W):
        i = indice_decimado(x, W, len(ldr))
        if i < 0:
            continue
        yl = y0 + alt - 1 - ldr[i] * (alt - 1) // 100
        yp = y0 + alt - 1 - pot[i] * (alt - 1) // 100
        if ant is not None:
            d.line([(x - 1, ant), (x, yl)], fill=1)  # LDR contínuo
        if x % 2 == 0:
            d.point((x, yp), fill=1)                 # pot pontilhado
        ant = yl

    # "pixels" azul-claro sobre fundo preto, com moldura do módulo
    rgb = Image.new("RGB", (W, H), (8, 10, 14))
    rgb.paste((150, 220, 255), mask=tela)
    rgb = rgb.resize((W * ESCALA, H * ESCALA), Image.NEAREST)
    borda = 24
    final = Image.new("RGB", (rgb.width + 2 * borda, rgb.height + 2 * borda), (30, 34, 40))
    final.paste(rgb, (borda, borda))
    final.save(a.saida)
    print("PNG:", a.saida)


if __name__ == "__main__":
    main()
