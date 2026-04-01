#include <stdio.h>
#include <stdint.h>

#pragma pack(push, 1) // Garante que a struct não tenha "padding" de memória
typedef struct {
    uint16_t type;              // Tipo do arquivo ("BM")
    uint32_t size;              // Tamanho total do arquivo
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t offset;            // Onde começam os dados da imagem
} BMPFileHeader;

typedef struct {
    uint32_t size;              // Tamanho deste cabeçalho
    int32_t  width;             // Largura em pixels
    int32_t  height;            // Altura em pixels
    uint16_t planes;            // Sempre 1
    uint16_t bit_count;         // 24 para RGB
    uint32_t compression;       // 0 para sem compressão
    uint32_t size_image;        // Tamanho dos dados da imagem
    int32_t  x_pels_per_meter;
    int32_t  y_pels_per_meter;
    uint32_t clr_used;
    uint32_t clr_important;
} BMPInfoHeader;
#pragma pack(pop)

int main() {
    int width = 640;
    int height = 480;
    int padding = (4 - (width * 3) % 4) % 4; // BMP exige que linhas sejam múltiplas de 4 bytes

    BMPFileHeader fileHeader;
    BMPInfoHeader infoHeader;

    // Configurando Cabeçalho do Arquivo
    fileHeader.type = 0x4D42; // "BM" em Little Endian
    fileHeader.offset = sizeof(BMPFileHeader) + sizeof(BMPInfoHeader);
    fileHeader.size = fileHeader.offset + (width * 3 + padding) * height;
    fileHeader.reserved1 = 0;
    fileHeader.reserved2 = 0;

    // Configurando Cabeçalho de Informação
    infoHeader.size = sizeof(BMPInfoHeader);
    infoHeader.width = width;
    infoHeader.height = height;
    infoHeader.planes = 1;
    infoHeader.bit_count = 24;
    infoHeader.compression = 0;
    infoHeader.size_image = (width * 3 + padding) * height;
    infoHeader.x_pels_per_meter = 2835; // ~72 DPI
    infoHeader.y_pels_per_meter = 2835;
    infoHeader.clr_used = 0;
    infoHeader.clr_important = 0;

    FILE *f = fopen("imagem.bmp", "wb");
    if (!f) return 1;

    fwrite(&fileHeader, sizeof(fileHeader), 1, f);
    fwrite(&infoHeader, sizeof(infoHeader), 1, f);

    // Gerando Pixels (Gradiente)
    uint8_t pad_byte = 0;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            uint8_t r = (x * 255) / width;
            uint8_t g = (y * 255) / height;
            uint8_t b = 128;

            // BMP usa ordem BGR (Blue, Green, Red)
            fwrite(&b, 1, 1, f);
            fwrite(&g, 1, 1, f);
            fwrite(&r, 1, 1, f);
        }
        // Escreve o padding se necessário
        fwrite(&pad_byte, 1, padding, f);
    }

    fclose(f);
    printf("Arquivo 'imagem.bmp' gerado com sucesso!\n");

    return 0;
}
