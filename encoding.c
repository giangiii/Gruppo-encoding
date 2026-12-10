#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void encoding(char v[], int dim) {
    int conta = 1;
    for (int i = 0; i < dim; i++) {
        // Controllo i + 1 < dim per evitare di leggere fuori dai limiti dell'array
        if (i + 1 < dim && v[i] == v[i + 1]) {
            conta++;
        } else {
            if (conta > 1) {
                printf("%c%d", v[i], conta);
            } else {
                printf("%c", v[i]);
            }
            conta = 1;
        }
    }
    printf("\n");
}

void decoding(char v[], int dim) {
    int i = 0;
    while (i < dim) {
        char lettera = v[i];
        i++;

        int conta = 0;
        while (i < dim && v[i] >= '0' && v[i] <= '9') {
            conta = conta * 10 + (v[i] - '0');
            i++;
        }

        // FIX: Se non c'era alcun numero dopo la lettera, significa che compare 1 volta
        if (conta == 0) {
            conta = 1;
        }

        for (int j = 0; j < conta; j++) {
            printf("%c", lettera);
        }
    }
    printf("\n");
}

int main() {
    char stringa[100];
    int dim = 0;

    printf("Inserisci una parola: ");
    scanf("%99s", stringa);

    while (stringa[dim] != '\0') {
        dim++;
    }

    encoding(stringa, dim);

    char codice[100];
    int dimCodice = 0;

    printf("Inserisci una stringa codificata: ");
    scanf("%99s", codice);

    while (codice[dimCodice] != '\0') {
        dimCodice++;
    }

    decoding(codice, dimCodice);

    return 0;
}
