#!/usr/bin/env bash
set -e

mkdir -p output

echo "Compilando teste-bmp.c..."
gcc src/teste-bmp.c -o output/teste-bmp

echo "Compilando base64.c..."
gcc src/base64.c -o output/base64

cd output
echo "Gerando a imagem BMP..."
./teste-bmp

echo "Gerando o HTML com Base64..."
./base64 imagem.bmp imagem_base64.html

echo "Processo concluído com sucesso."
echo "Arquivos gerados:"
echo "- output/imagem.bmp"
echo "- output/imagem_base64.html"
