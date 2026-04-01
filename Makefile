CC=gcc
SRC_DIR=src
OUT_DIR=output

all: build run

build:
	mkdir -p $(OUT_DIR)
	$(CC) $(SRC_DIR)/teste-bmp.c -o $(OUT_DIR)/teste-bmp
	$(CC) $(SRC_DIR)/base64.c -o $(OUT_DIR)/base64

run: build
	cd $(OUT_DIR) && ./teste-bmp && ./base64 imagem.bmp imagem_base64.html

clean:
	rm -f $(OUT_DIR)/teste-bmp $(OUT_DIR)/base64 $(OUT_DIR)/imagem.bmp $(OUT_DIR)/imagem_base64.html
