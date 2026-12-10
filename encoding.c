#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int lunghezza(const char s[]) {
    int dim = 0;
    while (s[dim] != '\0') {
        dim++;
    }
    return dim;
}

void encoding(const char v[], int dim) {
    int conta = 1;
    for (int i = 0; i < dim; i++) {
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

int decoding(const char v[], int dim) {
    int i = 0;
    while (i < dim) {
        char lettera = v[i];

        if (lettera >= '0' && lettera <= '9') {
            printf("\nErrore: cifra '%c' in posizione %d senza lettera prima.\n", lettera, i);
            return 0;
        }
        i++;

        int conta = 0;
        int haNumero = 0;
        while (i < dim && v[i] >= '0' && v[i] <= '9') {
            conta = conta * 10 + (v[i] - '0');
            haNumero = 1;
            i++;
        }

        if (!haNumero) {
            conta = 1;
        }

        for (int j = 0; j < conta; j++) {
            printf("%c", lettera);
        }
    }
    printf("\n");
    return 1;
}

int contieneCifre(const char s[]) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            return 1;
        }
    }
    return 0;
}

int main(void) {
    char stringa[100];

    printf("Inserisci una parola: ");
    if (scanf("%99s", stringa) != 1) {
        printf("Errore di lettura.\n");
        return 1;
    }

    if (contieneCifre(stringa)) {
        printf("Errore: la parola non deve contenere cifre.\n");
    } else {
        encoding(stringa, lunghezza(stringa));
    }

    char codice[100];

    printf("Inserisci una stringa codificata: ");
    if (scanf("%99s", codice) != 1) {
        printf("Errore di lettura.\n");
        return 1;
    }

    decoding(codice, lunghezza(codice));

    return 0;
}
