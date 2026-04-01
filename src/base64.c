#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Tabela padrão Base64
const char base64_table[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

// Função para calcular o tamanho da string Base64 (incluindo padding)
size_t b64_encoded_size(size_t in_size) {
    return ((in_size + 2) / 3) * 4;
}

// Função de codificação Base64
char* base64_encode(const unsigned char* data, size_t input_length) {
    size_t output_length = b64_encoded_size(input_length);
    char* encoded_data = (char*)malloc(output_length + 1);
    if (!encoded_data) return NULL;

    for (size_t i = 0, j = 0; i < input_length;) {
        uint32_t octet_a = i < input_length ? data[i++] : 0;
        uint32_t octet_b = i < input_length ? data[i++] : 0;
        uint32_t octet_c = i < input_length ? data[i++] : 0;

        uint32_t triple = (octet_a << 16) | (octet_b << 8) | octet_c;

        encoded_data[j++] = base64_table[(triple >> 18) & 0x3F];
        encoded_data[j++] = base64_table[(triple >> 12) & 0x3F];
        encoded_data[j++] = (i - 1) * 8 < input_length * 8 + 8 ? base64_table[(triple >> 6) & 0x3F] : '=';
        encoded_data[j++] = (i - 1) * 8 < input_length * 8 ? base64_table[triple & 0x3F] : '=';
    }

    // Ajuste fino do padding baseado no resto da divisão por 3
    if (input_length % 3 >= 1) encoded_data[output_length - 1] = '=';
    if (input_length % 3 == 1) encoded_data[output_length - 2] = '=';

    encoded_data[output_length] = '\0';
    return encoded_data;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Uso: %s entrada.bmp saida.html\n", argv[0]);
        return 1;
    }

    // 1. Leitura do arquivo BMP
    FILE* f_in = fopen(argv[1], "rb");
    if (!f_in) { perror("Erro ao abrir BMP"); return 1; }

    fseek(f_in, 0, SEEK_END);
    long fsize = ftell(f_in);
    fseek(f_in, 0, SEEK_SET);

    unsigned char* buffer = (unsigned char*)malloc(fsize);
    fread(buffer, 1, fsize, f_in);
    fclose(f_in);

    // 2. Codificação
    char* encoded = base64_encode(buffer, fsize);
    if (!encoded) { printf("Erro de memoria\n"); return 1; }

    // 3. Geração do arquivo HTML
    FILE* f_out = fopen(argv[2], "w");
    if (!f_out) { perror("Erro ao criar HTML"); free(buffer); free(encoded); return 1; }

    fprintf(f_out, "<!DOCTYPE html>\n<html>\n<head>\n");
    fprintf(f_out, "<title>Imagem Base64 Gerada em C</title>\n");
    fprintf(f_out, "<style>body{display:flex;flex-direction:column;align-items:center;background:#f0f0f0;font-family:sans-serif;} img{max-width:90%%;box-shadow:0 4px 8px rgba(0,0,0,0.2);margin-top:20px;}</style>\n");
    fprintf(f_out, "</head>\n<body>\n");
    fprintf(f_out, "<h1>Imagem BMP Codificada</h1>\n");
    fprintf(f_out, "<p>Arquivo original: %s (%ld bytes)</p>\n", argv[1], fsize);
    
    // Inserção da imagem com o cabeçalho Data URI
    fprintf(f_out, "<img src=\"data:image/bmp;base64,%s\" />\n", encoded);
    
    fprintf(f_out, "</body>\n</html>");

    fclose(f_out);
    printf("Sucesso! O arquivo '%s' foi gerado e ja pode ser aberto no navegador.\n", argv[2]);

    // Limpeza
    free(buffer);
    free(encoded);

    return 0;
}
