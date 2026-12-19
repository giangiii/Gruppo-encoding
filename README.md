"scanf(" %99[^\n]", stringa);" --> Legge al massimo 99 caratteri e si fema quando ha un \n cioè un invio e li mette in stringha

scanf(" %999[^\n]", codice); --> Legge al massimo 999 caratteri e si fema quando ha un \n cioè un invio e li mette in codice


while (stringa[dim] != '\0') {
    dim++;
}
Finchè nell'array stringha non trova un "\0" incremaenta dim di 1

while (codice[dimCodice] != '\0') {
    dimCodice++;
}
Finchè nell'array codice non trova un "\0" incremaenta dimCodice di 1

int numero = (unsigned char)c;
numero si salca come il codice ascii di c es. 'A'=65

for (int i = 7; i >= 0; i--) {
    bit[i] = numero % 2;
    numero = numero / 2;
}

il ciclo parte a sette per cosi coprire tutte le posizioni del bit di 8 spazzi e mano a mano scende 

bit[i] = numero % 2; --> serve per mettere 0 o 1 nella posizione bit[i] a seconda se il resto è 1 o zero di numero % 2

numero = numero / 2; --> serve per dopo per non dividere per 13 ma per il suo diviso 2 al prossimo giro

for (int i = 0; i < 8; i++) {
    bitConParita[i] = bit[i];
    if (bit[i] == 1) {
        conta_uno++;
    }
}
Facciamo un for per leggere ogni posizione del array bit e controllare se ci sono degli 1, se si incrementiamo conta_uno alla fine controlliamo se conta_uno è pari o dispari se si nell'array di 8 posizioni mettimao nell'ulima se pari 0, se dispari 1

for (int j = 0; j < 9; j++) {
    printf("%d", bit9[j]);
}

stampiano sul terminale il codice binario

if (scanf(" %99[^\n]", stringa) != 1) {
    return 1;
}
mettiamo != 1 perchè scanf come funzione restituisce un risualto 1,0 o EOF 
se da 1 è tutto ok (dim < 99 o 999) 
se da 0 tutto quello che ha letto non è valido (dim > 99 o 999)
se da EOF ha superato la fine del input (99 o 999)

for (int i = 0; i < dim; i = i + 9) {
    int uni = 0;
    int byte = 0;
    int peso = 128;
...}
uni conta gli uno che trova
byte serve per ricostruire il carattere
peso indica il peso binario del bit, partendo da 128

if (codice[i + j] == '1') {
    byte = byte + peso;
    uni++;...}
codice[i+j] è il blocco + la posizione nel blocco es. siamo nel 2 blocco(i=9) e secondo bit (j = 1) qundi fa codice[9+1]
se trova 1 aggiunge a byte il peso corrente 

peso = peso / 2 --> alla fine di ogni bit il peso dimezza perche la posizione è più piccola 128 → 64 → 32 → 16 → 8 → 4 → 2 → 1

Nel esempio di 01000001 abbiamo questo calcolo nel for:
0×128 + 1×64 + 0×32 + 0×16 + 0×8 + 0×4 + 0×2 + 1×1
= 64 + 1
= 65

int paritaAttesa = uni % 2;
Qui vediamo teoricamente quale sia il bit di parita facendo uni % 2 e sarebbe il bit di parità teorico 

int paritaLetta = codice[i + 8] - '0';
Invece qua si vede il bitt di parità reale che abbiamo infatti i-8 va a trovare l'ultima posizione del blocco di ogni lettera

Il "- '0'" serve per avere un numero intero e non un char infatti 
'0' - '0' = 0
'1' - '0' = 1

Esempio di sitazione:

Abbiamo il blocco 010000010
uni = 2
paritaAttesa = 2 % 2 = 0
codice[i + 8] = '0'
paritaLetta = '0' - '0' = 0
infine si fa la verifica che siano uguali

printf("%c", (char)byte); --> Serve per trasformare il byte in char , dal codice ascii al char


IMPORTANTE IL PROGRAMMA FA UN BIT DI PARITà PER OGNI BLOCCO DI 8 BIT (UNA LETTERA)