#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void convertiBinario(char c, int bit[]) {
    int numero = (unsigned char)c;

    for (int i = 7; i >= 0; i--) {
        bit[i] = numero % 2;
        numero = numero / 2;
    }
}

void aggiungiParita(int bit[], int bitConParita[]) {
    int conta_uno = 0;

    for (int i = 0; i < 8; i++) {
        bitConParita[i] = bit[i];
        if (bit[i] == 1) {
            conta_uno++;
        }
    }

    if (conta_uno % 2 == 0) {
        bitConParita[8] = 0;
    }
    else {
        bitConParita[8] = 1;
    }
}

void codifica(char v[], int dim) {
    int bit[8];
    int bit9[9];

    for (int i = 0; i < dim; i++) {
        convertiBinario(v[i], bit);
        aggiungiParita(bit, bit9);

        for (int j = 0; j < 9; j++) {
            printf("%d", bit9[j]);
        }
    }
    printf("\n");
}

void decodifica(char codice[], int dim) {
    if (dim % 9 != 0) {
        printf("\nErrore: la lunghezza non e' multiplo di 9.\n");
        return;
    }

    for (int i = 0; i < dim; i = i + 9) {
        int uni = 0;
        int byte = 0;
        int peso = 128;

        for (int j = 0; j < 8; j++) {
            if (codice[i + j] == '1') {
                byte = byte + peso;
                uni++;
            }
            else if (codice[i + j] != '0') {
                printf("\nErrore: carattere non binario.\n");
                return;
            }
            peso = peso / 2;
        }

        int paritaAttesa = uni % 2;
        int paritaLetta = codice[i + 8] - '0';

        if (paritaLetta != paritaAttesa) {
            printf("\nErrore di parita'.\n");
            return;
        }

        printf("%c", (char)byte);
    }
    printf("\n");
}

int main() {
    char stringa[100];
    char codice[1000];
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

    printf("Inserisci la stringa binaria (multipli di 9 bit): ");
    if (scanf(" %999[^\n]", codice) != 1) {
        return 1;
    }
    while (codice[dimCodice] != '\0') {
        dimCodice++;
    }

    decodifica(codice, dimCodice);

    return 0;
}
