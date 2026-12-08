# Documentação do Dashboard IoT Multissensor

Bem-vindo à documentação completa do **Dashboard IoT Multissensor**, o ESP32 que lê um LDR e um potenciômetro e mostra os dois ao vivo no navegador. Ela foi escrita em **módulos**: cada arquivo trata de um assunto e pode ser lido sozinho, mas a ordem numérica conta a história do projeto do começo ao fim.

A documentação foi pensada para **qualquer leitor**, inclusive quem nunca montou um circuito. Sempre que um termo técnico aparece pela primeira vez, ele é explicado em linguagem do dia a dia.

> **Fonte da verdade:** o código em `sketch_iot_dashboard/`, o esquemático em `Esquemático/` e os testes em `tests/`. Se algo aqui divergir deles, eles valem, e esta documentação deve ser corrigida.

---

## Por onde começar

A Tabela 1 sugere trilhas de leitura conforme o seu objetivo.

**Tabela 1 — Trilhas de leitura**

| Quem é você | O que quer | Leia, nesta ordem |
| --- | --- | --- |
| Maker | Montar e ver funcionando | [01](01-visao-geral.md) → [02](02-guia-de-montagem.md) → [05](05-build-e-ambiente.md) → [07](07-solucao-de-problemas.md) |
| Estudante de eletrônica | Entender o circuito e simular | [03](03-hardware-e-esquematico.md) |
| Desenvolvedor | Entender e alterar o firmware | [04](04-arquitetura.md) → [05](05-build-e-ambiente.md) → [06](06-testes.md) → [09](09-contribuindo.md) |

---

## Mapa dos módulos

| # | Módulo | Do que trata |
| --- | --- | --- |
| 01 | [Visão geral](01-visao-geral.md) | Objetivo, como funciona em alto nível e fluxo dos dados |
| 02 | [Guia de montagem](02-guia-de-montagem.md) | Peças, passo a passo na protoboard e checklist antes de ligar |
| 03 | [Hardware e esquemático](03-hardware-e-esquematico.md) | Cada bloco do esquemático, cálculos dos divisores e simulação no LTspice |
| 04 | [Arquitetura do firmware](04-arquitetura.md) | Módulos `.h/.cpp` puros × `.ino`, protocolo WebSocket e front-end |
| 05 | [Build e ambiente](05-build-e-ambiente.md) | Arduino IDE, core, bibliotecas, `secrets.h`, partição e upload do LittleFS |
| 06 | [Testes](06-testes.md) | O que é testado, como rodar, CI e como adicionar teste |
| 07 | [Solução de problemas](07-solucao-de-problemas.md) | Sintoma → causa → solução |
| 09 | [Contribuindo](09-contribuindo.md) | Fluxo de branch/PR e checklist |

---

## Convenções desta documentação

- **Código e nomes de arquivo** aparecem em `fonte monoespaçada`, por exemplo `historico.cpp`.
- **Links para o código** apontam para o arquivo no repositório, por exemplo [taxa.cpp](../sketch_iot_dashboard/taxa.cpp).
- **Diagramas** usam [Mermaid](https://mermaid.js.org/), que o GitHub desenha automaticamente.
- Tudo em **português (pt-BR)**, como o código, os comentários e as mensagens do firmware.

## Outros documentos do repositório

| Documento | Para quê |
| --- | --- |
| [README.md](../README.md) | Cartão de boas-vindas do projeto (prints, links e autor) |
| [Esquemático/iot_dashboard.asc](../Esquemático/iot_dashboard.asc) | Esquemático LTspice |
| [.github/PULL_REQUEST_TEMPLATE.md](../.github/PULL_REQUEST_TEMPLATE.md) | Template de pull request |
| [post_linkedin.txt](../post_linkedin.txt) | Texto de divulgação |
