#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX 65 // Tamanho máximo para representar um binário de 64 bits + \0

// Função para converter decimal para binário
void decimalParaBinario(unsigned int numero, char *resultado) {
    int i = 0;
    if (numero == 0) {
        strcpy(resultado, "0");
        return;
    }
    while (numero > 0) {
        resultado[i++] = (numero % 2) + '0';
        numero /= 2;
    }
    resultado[i] = '\0';

    // Reverter a string
    for (int j = 0; j < i / 2; j++) {
        char temp = resultado[j];
        resultado[j] = resultado[i - j - 1];
        resultado[i - j - 1] = temp;
    }
}

// Função para converter decimal para hexadecimal
void decimalParaHexadecimal(unsigned int numero, char *resultado) {
    char hex[] = "0123456789ABCDEF";
    int i = 0;

    if (numero == 0) {
        strcpy(resultado, "0");
        return;
    }

    while (numero > 0) {
        resultado[i++] = hex[numero % 16];
        numero /= 16;
    }
    resultado[i] = '\0';

    // Reverter
    for (int j = 0; j < i / 2; j++) {
        char temp = resultado[j];
        resultado[j] = resultado[i - j - 1];
        resultado[i - j - 1] = temp;
    }
}

// Função para converter binário para decimal
unsigned int binarioParaDecimal(const char *binario) {
    unsigned int resultado = 0;
    while (*binario) {
        resultado = resultado * 2 + (*binario - '0');
        binario++;
    }
    return resultado;
}

// Função para converter hexadecimal para decimal
unsigned int hexadecimalParaDecimal(const char *hex) {
    unsigned int resultado = 0;
    while (*hex) {
        char c = toupper(*hex);
        if (c >= '0' && c <= '9')
            resultado = resultado * 16 + (c - '0');
        else if (c >= 'A' && c <= 'F')
            resultado = resultado * 16 + (c - 'A' + 10);
        else {
            printf("Caractere inválido no hexadecimal!\n");
            return 0;
        }
        hex++;
    }
    return resultado;
}

// Menu principal
int main() {
    int opcao;
    char entrada[MAX];
    unsigned int numeroDecimal;
    char resultado[MAX];

    do {
        printf("\n===== Conversor de Base Numérica =====\n");
        printf("1. Binário para Decimal\n");
        printf("2. Hexadecimal para Decimal\n");
        printf("3. Decimal para Binário\n");
        printf("4. Decimal para Hexadecimal\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                printf("Digite o número binário: ");
                scanf("%s", entrada);
                numeroDecimal = binarioParaDecimal(entrada);
                printf("Decimal: %u\n", numeroDecimal);
                break;
            case 2:
                printf("Digite o número hexadecimal: ");
                scanf("%s", entrada);
                numeroDecimal = hexadecimalParaDecimal(entrada);
                printf("Decimal: %u\n", numeroDecimal);
                break;
            case 3:
                printf("Digite o número decimal: ");
                scanf("%u", &numeroDecimal);
                decimalParaBinario(numeroDecimal, resultado);
                printf("Binário: %s\n", resultado);
                break;
            case 4:
                printf("Digite o número decimal: ");
                scanf("%u", &numeroDecimal);
                decimalParaHexadecimal(numeroDecimal, resultado);
                printf("Hexadecimal: %s\n", resultado);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opção inválida!\n");
        }

    } while (opcao != 0);

    return 0;
}
