#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

/* Converte un carattere in 8 bit binari */
void convertiBinario(char c, int bit[]) {
    /*
    Trasforma il carattere in un valore numerico compreso tra 0 e 255.
    In questo modo il carattere viene trattato come il relativo codice ASCII
    indipendentemente dal fatto che il tipo char sia signed o unsigned.
    */
    int numero = (unsigned char)c;

    /*
    Il ciclo parte da 7 per coprire tutte le posizioni di un array di 8 bit.
    Si procede in senso inverso: prima si trova il bit meno significativo
    e lo si salva in bit[7], poi si passa al bit precedente.
    */
    for (int i = 7; i >= 0; i--) {
        /* Il resto della divisione per 2 e' 0 oppure 1. */
        bit[i] = numero % 2;

        /*
        La divisione elimina il bit appena letto. Nel giro successivo
        vengono esaminati i bit rimanenti del numero.
        */
        numero = numero / 2;
    }
}

/* Copia gli 8 bit e aggiunge come nona posizione il bit di parita' pari */
void aggiungiParita(int bit[], int bitConParita[]) {
    int contaUno = 0;

    /*
    Copia ogni posizione dell'array bit nell'array bitConParita.
    Quando trova un 1, incrementa il contatore contaUno.
    */
    for (int i = 0; i < 8; i++) {
        bitConParita[i] = bit[i];

        if (bit[i] == 1) {
            contaUno++;
        }
    }

    /*
    Se il numero di 1 e' pari, il bit di parita' vale 0.
    Altrimenti vale 1: in questo modo il totale degli 1 dei 9 bit
    deve essere sempre pari.
    */
    if (contaUno % 2 == 0) {
        bitConParita[8] = 0;
    }
    else {
        bitConParita[8] = 1;
    }
}

/* Codifica una frase in gruppi binari da 9 bit */
void codifica(char v[], int dim) {
    int bit[8];
    int bit9[9];

    for (int i = 0; i < dim; i++) {
        convertiBinario(v[i], bit);
        aggiungiParita(bit, bit9);

        /*
        Stampa sul terminale i 9 bit relativi al carattere:
        8 bit rappresentano il carattere e 1 bit rappresenta la parita'.
        */
        for (int j = 0; j < 9; j++) {
            printf("%d", bit9[j]);
        }
    }

    printf("\n");
}

/* Decodifica una stringa binaria composta da blocchi da 9 bit */
void decodifica(char codice[], int dim) {
    /*
    Ogni carattere originale e' rappresentato da 9 bit.
    Se la lunghezza non e' un multiplo di 9, i dati sono incompleti.
    */
    if (dim % 9 != 0) {
        printf("\nErrore: la lunghezza non e' multiplo di 9.\n");
        return;
    }

    /*
    i indica l'inizio del blocco corrente.
    Dopo ogni blocco di 9 bit passa al successivo.
    */
    for (int i = 0; i < dim; i = i + 9) {
        int uni = 0;  /* Conta gli 1 nei primi 8 bit del blocco. */
        int byte = 0; /* Ricostruisce il valore numerico del carattere. */

        /*
        Il peso binario parte da 128, perche' il primo bit di un byte
        rappresenta 128. In seguito diminuisce a 64, 32, 16, 8, 4, 2, 1.
        */
        int peso = 128;

        /*
        i identifica il blocco e j identifica la posizione interna al blocco.
        Ad esempio, nel secondo blocco i vale 9 e con j = 1 si esamina codice[10].
        */
        for (int j = 0; j < 8; j++) {
            if (codice[i + j] == '1') {
                /*
                Se trova un '1', aggiunge al risultato il peso di quella
                posizione e incrementa il contatore degli 1.
                */
                byte = byte + peso;
                uni++;
            }
            else if (codice[i + j] != '0') {
                printf("\nErrore: carattere non binario.\n");
                return;
            }

            /*
            Dopo ogni bit il peso viene dimezzato, perche' si passa alla
            posizione binaria meno significativa successiva.
            */
            peso = peso / 2;
        }

        /*
        Se gli 1 nei primi 8 bit sono pari, uni % 2 vale 0.
        Se sono dispari, uni % 2 vale 1. Questo e' il bit di parita'
        teoricamente atteso.
        */
        int paritaAttesa = uni % 2;

        /*
        La posizione i + 8 e' l'ultima posizione del blocco da 9 bit,
        cioe' il bit di parita' reale.
        La sottrazione di '0' trasforma il carattere '0' o '1' nell'intero 0 o 1.
        */
        int paritaLetta = codice[i + 8] - '0';

        /*
        Se il bit di parita' letto non corrisponde a quello previsto,
        la stringa contiene un errore di trasmissione.
        */
        if (paritaLetta != paritaAttesa) {
            printf("\nErrore di parita'.\n");
            return;
        }

        /*
        Trasforma il valore numerico ricostruito nel carattere corrispondente
        e lo stampa sul terminale. Per esempio, byte = 65 diventa 'A'.
        */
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

    /*
    scanf legge al massimo 99 caratteri diversi dal carattere invio.
    Restituisce 1 quando ha letto un elemento valido, 0 se l'input non
    corrisponde al formato richiesto ed EOF se l'input termina.
    */
    if (scanf(" %99[^\n]", stringa) != 1) {
        return 1;
    }

    /* Finche' non trova il terminatore \0, conta i caratteri della frase. */
    while (stringa[dim] != '\0') {
        dim++;
    }

    codifica(stringa, dim);

    printf("Inserisci la stringa binaria (multipli di 9 bit): ");

    /*
    Legge al massimo 999 caratteri fino all'invio e li memorizza in codice.
    != 1 significa che scanf non ha completato la lettura come previsto.
    */
    if (scanf(" %999[^\n]", codice) != 1) {
        return 1;
    }

    /* Conta quanti caratteri sono stati memorizzati nell'array codice. */
    while (codice[dimCodice] != '\0') {
        dimCodice++;
    }

    decodifica(codice, dimCodice);

    return 0;
}
