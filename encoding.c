#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void encoding(char v[], int dim) {
    int conta = 1;
    for (int i = 0; i < dim; i++) {
        if (v[i] == v[i + 1]) {
            conta++;
        } else {
            printf("%c%d", conta, v[i]);
            conta = 1;
        }
    }
}

int main() {
    char stringa[100];
    int dim = 0;

    printf("Inserisci una parola: ");
    scanf("%s", stringa);


    while (stringa[dim] != '\0') {
        dim++;
    }

    encoding(stringa, dim);
    return 0;
}
