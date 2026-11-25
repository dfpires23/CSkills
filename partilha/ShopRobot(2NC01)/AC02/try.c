#include <stdio.h>
#include <stdlib.h>
#include "decrypt_data.h"

int main(int argc, char **argv)
{
    char out[256];
    unsigned int key;

    if (argc != 3) {
        fprintf(stderr, "Uso: %s <texto> <chave>\n", argv[0]);
        return 1;
    }

    key = (unsigned int)strtoul(argv[2], NULL, 10);
    if (decrypt_data(argv[1], key, out))
        printf("%s\n", out);
    else
        printf("falhou: caractere fora de ! a z\n");
    return 0;
}
