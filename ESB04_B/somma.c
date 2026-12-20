#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("[SOMMA] Errore: servono due numeri come argomenti.\n");
        exit(1);
    }

    int num1 = atoi(argv[1]);
    int num2 = atoi(argv[2]);
    int risultato = num1 + num2;

    printf("[SOMMA] La somma di %d + %d è: %d\n", num1, num2, risultato);

    return 0;
}
