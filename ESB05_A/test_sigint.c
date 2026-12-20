#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int contatore = 0;

// Funzione (handler) eseguita ogni volta che arriva il segnale SIGINT
void gestore_sigint(int sig) {
    contatore++;
    printf("\n[SEGNALE %d] Hai premuto Ctrl+C (%d/3 volte)! Non chiudo ancora.\n", sig, contatore);
    
    if (contatore >= 3) {
        printf("[SISTEMA] Raggiunti 3 tentativi. Terminazione definitiva!\n");
        exit(0);
    }
}

int main() {
    // Associa il segnale SIGINT (Ctrl+C) alla funzione gestore_sigint
    signal(SIGINT, gestore_sigint);

    printf("Programma attivo (PID: %d). Premi Ctrl+C per inviare SIGINT...\n", getpid());

    while (1) {
        printf("Lavoro in corso...\n");
        sleep(2);
    }

    return 0;
}
