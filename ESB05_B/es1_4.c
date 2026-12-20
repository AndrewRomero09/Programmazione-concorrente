#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

void timeout_handler(int sig) {
    printf("\nTempo scaduto!\n");
    exit(1);
}

int main() {
    char password[50];

    signal(SIGALRM, timeout_handler);

    printf("Inserisci la password entro 5 secondi: ");
    fflush(stdout);

    alarm(5); // Avvia il timer di 5 secondi
    scanf("%49s", password);
    alarm(0); // Disattiva l'allarme se l'utente ha risposto in tempo

    if (strcmp(password, "segreto123") == 0) {
        printf("Accesso consentito! Password corretta.\n");
    } else {
        printf("Password errata!\n");
    }

    return 0;
}
