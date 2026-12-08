# 09 — Contribuindo

## Fluxo

1. Crie uma branch a partir da `main`: `git switch -c feat/minha-mudanca`.
2. Faça a mudança mantendo a regra: lógica em `.h/.cpp` puro com teste, `.ino` só com hardware e rede.
3. Rode `mingw32-make -C tests` (ou `make -C tests`) e deixe tudo verde.
4. Se mudou o circuito, atualize `Esquemático/iot_dashboard.asc` e gere o print:
   ```bash
   python tools/asc_render.py "Esquemático/iot_dashboard.asc" -o docs/prints/esquematico.png
   ```
   O resultado precisa ter zero erros e zero avisos.
5. Abra um pull request. O template ([.github/PULL_REQUEST_TEMPLATE.md](../.github/PULL_REQUEST_TEMPLATE.md)) pede resumo, tipo, como testar e o checklist.
6. O CI precisa ficar verde antes do merge.

## Checklist do PR

- [ ] `make -C tests` passa
- [ ] O sketch compila (CI)
- [ ] Testado na placa real (descreva o que foi visto)
- [ ] Esquemático `.asc` e `docs/prints/esquematico.png` atualizados, se o hardware mudou
- [ ] README e `docs/` atualizados
- [ ] `secrets.h` não versionado
- [ ] Fotos em `circuit_images/`, se aplicável

## Convenções

- Código, comentários e mensagens em português (pt-BR).
- Nada de `delay()` com rede ativa; use `ControleTaxa`.
- Biblioteca nova no sketch entra também no `sketch.yaml`, com nome exato do Library Manager e versão fixa.
