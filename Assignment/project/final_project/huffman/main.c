#include "huffman.h"
#include <stdint.h>

int main(){
    const char *input = "Hello, World!";
    char *encoded = NULL;
    size_t enclen = 0;
    char *decoded = NULL;

    printf("Original string: %s\n", input);

    huff_cod(input, &encoded, &enclen);

    printf("Encoded string (in hexadecimal):\n");
    for (size_t i = 0; i < enclen; i++)
    {
        printf("%02X ", (unsigned char)encoded[i]);
    }
    printf("\n");

    huff_dec(encoded, enclen, &decoded);

    printf("Decoded string: %s\n", decoded);

    free(encoded);
    free(decoded);
    return 0;
}