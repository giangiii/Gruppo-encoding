#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int convertiBinario(char c) {
    int numero = (int)c;
    int quoziente = 0;
    int r = 0;

    do {
        quoziente = numero / 2;
        r = 
    } while (quoziente != 0);

    int resti[r];

    return NULL;
}

int trasformaBit(char v[], int dim) {
    char charCorrente;
    int codiceBit = 0;

    for (int i = 0; i < dim; i++) {
        charCorrente = v[i];
        codiceBit += convertiBinario(charCorrente);;
    }
}

void codifica(char v[], int dim) {
    int precedente = -1;
    int conta = 0;

    for (int i = 0; i < dim; i++) {
        unsigned char c = (unsigned char)v[i];
        int divisore = 128;

        for (int b = 0; b < 8; b++) {
            int bit = c / divisore;
            c = c % divisore;
            divisore = divisore / 2;

            if (bit == precedente) {
                conta++;
            }
            else {
                if (conta > 0) {
                    if (precedente == 0) {
                        printf("%d#", conta);
                    }
                    else {
                        printf("%d@", conta);
                    }
                }
                precedente = bit;
                conta = 1;
            }
        }
    }

    if (conta > 0) {
        if (precedente == 0) {
            printf("%d#", conta);
        }
        else {
            printf("%d@", conta);
        }
    }
    printf("\n");
}

void decodifica(char v[], int dim) {
    int i = 0;
    int byte = 0;
    int nBit = 0;
    int peso = 128;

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
            if (bit == 1) {
                byte = byte + peso;
            }
            peso = peso / 2;
            nBit++;

            if (nBit == 8) {
                printf("%c", (unsigned char)byte);
                byte = 0;
                nBit = 0;
                peso = 128;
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
