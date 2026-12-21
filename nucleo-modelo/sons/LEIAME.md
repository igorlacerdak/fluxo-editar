# Sons

- `bibliotecas.json`: as bibliotecas de som do usuário (só leitura; nada é copiado para indexar). Duas formas de item:
  ```json
  [
    {"nome": "minha-lib", "raiz": "D:/Sons", "catalogo": "D:/Sons/catalogo.json"},
    {"nome": "efeitos", "pasta": "D:/Sons/Efeitos", "licenca": "Mixkit (uso comercial)", "credito": false}
  ]
  ```
  `catalogo.json` (opcional) lista `{"arquivo": "<caminho relativo à raiz>", ...}` com licença e crédito de cada som.
- `indice.json`: gerado por `scripts/indexar_sons.py` (ed-som). Não editar à mão.
- Sons novos baixados pelo fluxo ficam nesta pasta, cada um com um `<arquivo>.json` ao lado (origem, licença, crédito).
- `faltando.md`: o que foi procurado e não achado.
