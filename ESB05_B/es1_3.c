#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

void gestore_multiplo(int sig) {
    if (sig == SIGUSR1) {
        printf("\nSegnale 1 ricevuto - LED VERDE acceso\n");
    } else if (sig == SIGUSR2) {
        printf("\nSegnale 2 ricevuto - LED ROSSO acceso\n");
    } else if (sig == SIGINT) {
        printf("\nTerminazione richiesta dall'utente\n");
        exit(0);
    }
}

int main() {
    signal(SIGUSR1, gestore_multiplo);
    signal(SIGUSR2, gestore_multiplo);
    signal(SIGINT, gestore_multiplo);

    printf("Processo in ascolto (PID: %d)...\n", getpid());

    while (1) {
        pause();
    }
    return 0;
}
