#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void encoding(char v[], int dim) {
    if (dim <= 0) return;

    int contaChar = 1;

    for (int i = 0; i < dim; i++) {
        // Se non siamo all'ultimo elemento e il prossimo carattere è uguale, incrementa
        if (i + 1 < dim && v[i] == v[i + 1]) {
            contaChar++;
        } else {
            // Fine della sequenza: stampa conteggio e carattere, poi resetta
            printf("%d%c", contaChar, v[i]);
            contaChar = 1;
        }
    }
    printf("\n");
}

int main() {
    char stringa[10] = {'a', 'a', 'a', 'b', 'b', 'c', 'c', 'c', 'c', 'c'};
    encoding(stringa, 10);
    return 0;
}
