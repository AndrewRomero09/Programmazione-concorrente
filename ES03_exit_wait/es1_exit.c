#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    printf("[SISTEMA] Avvio procedura di verifica...\n");

    // Caso 1: Parametro mancante
    if (argc != 2) {
        printf("[ERRORE] Devi inserire un PIN. Uso: %s <pin>\n", argv[0]);
        exit(10); 
    }

    int pin = atoi(argv[1]);

    // Caso 2: PIN errato
    if (pin != 1234) {
        printf("[ACCESSO NEGATO] Il PIN %d non è valido!\n", pin);
        exit(20); 
    }

    // Caso 3: PIN corretto
    printf("[ACCESSO CONSENTITO] Benvenuto nel sistema!\n");
    exit(0); 
}
