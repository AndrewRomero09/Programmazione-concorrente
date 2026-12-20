#include <stdio.h>
#include <unistd.h>
#include <signal.h>

int segnale_ricevuto = 0;

void handler_generico(int sig) {
    segnale_ricevuto = sig;
}

int main() {
    signal(SIGINT, handler_generico);
    signal(SIGUSR1, handler_generico);
    signal(SIGUSR2, handler_generico);

    printf("Programma in attesa di segnale (PID: %d). Premi CTRL-C o invia SIGUSR1...\n", getpid());
    
    pause(); // Si sospende finché non arriva uno dei segnali gestiti

    printf("\nSegnale ricevuto (numero: %d). Riprendo l'esecuzione e termino normalmente.\n", segnale_ricevuto);
    return 0;
}
