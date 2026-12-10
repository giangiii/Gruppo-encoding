#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void codifica(char v[], int dim) {
    int precedente = -1;
    int conta = 0;

    for (int i = 0; i < dim; i++) {
        unsigned char c = v[i];
        for (int b = 7; b >= 0; b--) {
            int bit = (c >> b) & 1;
            if (bit == precedente) {
                conta++;
            }
            else {
                if (conta > 0) {
                    printf("%d%c", conta, precedente == 0 ? '#' : '@');
                }
                precedente = bit;
                conta = 1;
            }
        }
    }
    if (conta > 0) {
        printf("%d%c", conta, precedente == 0 ? '#' : '@');
    }
    printf("\n");
}

void decodifica(char v[], int dim) {
    int i = 0;
    int byte = 0;
    int nBit = 0;

    while (i < dim) {
        int conta = 0;
        while (i < dim && v[i] >= '0' && v[i] <= '9') {
            conta = conta * 10 + (v[i] - '0');
            i++;
        }

        if (conta == 0 || i >= dim) {
            printf("\nErrore: manca il numero o il simbolo.\n");
            return;
        }

        int bit;
        if (v[i] == '#') {
            bit = 0;
        }
        else if (v[i] == '@') {
            bit = 1;
        }
        else {
            printf("\nErrore: simbolo '%c' non valido.\n", v[i]);
            return;
        }
        i++;

        for (int j = 0; j < conta; j++) {
            byte = byte * 2 + bit;
            nBit++;
            if (nBit == 8) {
                printf("%c", byte);
                byte = 0;
                nBit = 0;
            }
        }
    }

    if (nBit != 0) {
        printf("\nErrore: il numero di bit non e' multiplo di 8.\n");
        return;
    }
    printf("\n");
}

int main(void) {
    char stringa[100];
    char codice[2000];
    int dim = 0;
    int dimCodice = 0;

    printf("Inserisci una frase: ");
    if (scanf(" %99[^\n]", stringa) != 1) {
        return 1;
    }
    while (stringa[dim] != '\0') {
        dim++;
    }

    codifica(stringa, dim);

    printf("Inserisci una stringa codificata: ");
    if (scanf(" %1999[^\n]", codice) != 1) {
        return 1;
    }
    while (codice[dimCodice] != '\0') {
        dimCodice++;
    }

    decodifica(codice, dimCodice);

    return 0;
}
