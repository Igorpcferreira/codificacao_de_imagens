@echo off
setlocal

if not exist output mkdir output

echo Compilando teste-bmp.c...
gcc src\teste-bmp.c -o output\teste-bmp.exe
if errorlevel 1 goto erro

echo Compilando base64.c...
gcc src\base64.c -o output\base64.exe
if errorlevel 1 goto erro

pushd output
echo Gerando a imagem BMP...
teste-bmp.exe
if errorlevel 1 goto erro_local

echo Gerando o HTML com Base64...
base64.exe imagem.bmp imagem_base64.html
if errorlevel 1 goto erro_local

echo.
echo Processo concluido com sucesso.
echo Arquivos gerados:
echo - output\imagem.bmp
echo - output\imagem_base64.html
popd
pause
exit /b 0

:erro_local
popd

:erro
echo Ocorreu um erro durante a execucao.
pause
exit /b 1
