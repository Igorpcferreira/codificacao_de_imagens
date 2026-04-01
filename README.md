# Trabalho 5 - Codificação de Imagens

Projeto organizado para atender à atividade **“trabalho 5 - codificação de imagens”**, com base nos arquivos `base64.c` e `teste-bmp.c`.

## Objetivo da atividade

1. Executar o exemplo `base64.c` e descrever o que o programa faz.
2. Explicar o algoritmo de codificação Base64 implementado na função `base64_encode()`.
3. Comparar os dois métodos de codificação de imagens apresentados em `teste-bmp.c` e `base64.c`.

## Estrutura do projeto

```text
entrega_trabalho5/
├── assets/
│   └── imagem_preview.png
├── docs/
│   └── Trabalho_5_Codificacao_de_Imagens_Relatorio.pdf
├── output/
│   ├── imagem.bmp
│   └── imagem_base64.html
├── scripts/
│   ├── executar_exemplo.bat
│   └── executar_exemplo.sh
├── src/
│   ├── base64.c
│   └── teste-bmp.c
├── Makefile
└── README.md
```

## O que cada arquivo faz

### `src/teste-bmp.c`
Gera uma imagem no formato **BMP** diretamente em nível binário.  
O programa monta os cabeçalhos do arquivo, define largura e altura da imagem, calcula o padding exigido pelo formato BMP e escreve os pixels em ordem **BGR**, formando um gradiente.

### `src/base64.c`
Lê um arquivo BMP inteiro em memória, converte os bytes para **Base64** e gera um arquivo **HTML** contendo a imagem embutida em uma **Data URI** (`data:image/bmp;base64,...`).

## Como executar

### Opção 1 — Windows
Execute o arquivo:

```bat
scripts\executar_exemplo.bat
```

### Opção 2 — Linux/macOS
No terminal, execute:

```bash
chmod +x scripts/executar_exemplo.sh
./scripts/executar_exemplo.sh
```

### Opção 3 — Manualmente com GCC

```bash
gcc src/teste-bmp.c -o output/teste-bmp
gcc src/base64.c -o output/base64

cd output
./teste-bmp
./base64 imagem.bmp imagem_base64.html
```

## Fluxo esperado de execução

1. `teste-bmp.c` gera o arquivo `imagem.bmp`.
2. `base64.c` lê `imagem.bmp`.
3. O conteúdo binário do BMP é convertido para Base64.
4. O programa grava o resultado em `imagem_base64.html`.
5. Ao abrir o HTML no navegador, a imagem aparece embutida diretamente no documento.

## Resultados gerados nesta entrega

- `output/imagem.bmp` → **921,654 bytes**
- String Base64 embutida → **1,228,872 caracteres**
- `output/imagem_base64.html` → **1,229,283 bytes**
- Crescimento do conteúdo Base64 em relação ao binário original → **33.33%**

## Resumo conceitual

### Método 1 — `teste-bmp.c`
- Codifica a imagem diretamente como **arquivo BMP binário**
- Mais eficiente em tamanho
- Mais adequado para armazenamento nativo de imagem
- Trabalha com cabeçalho, pixels e padding do formato BMP

### Método 2 — `base64.c`
- Codifica a imagem como **texto Base64**
- Facilita transporte e incorporação em HTML, JSON e outros formatos textuais
- Aumenta o tamanho do conteúdo em aproximadamente **33%**
- É útil quando a imagem precisa ser enviada ou embutida sem depender de um arquivo externo

## Conclusão

Os dois programas tratam a imagem de formas diferentes:

- `teste-bmp.c` **gera a imagem no formato BMP**
- `base64.c` **transforma a imagem já existente em uma representação textual Base64**

Em outras palavras, o primeiro é voltado para **criação/serialização binária da imagem**, enquanto o segundo é voltado para **codificação textual para transporte e incorporação**.

## Documento principal

O relatório formatado da atividade está em:

```text
docs/Trabalho_5_Codificacao_de_Imagens_Relatorio.pdf
```
