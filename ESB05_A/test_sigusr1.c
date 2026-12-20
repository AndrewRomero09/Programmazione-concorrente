#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

// Handler vuoto necessario per risvegliare pause() senza terminare il processo
void sveglia_figlio(int sig) {
    printf("  -> [FIGLIO] Ricevuto segnale SIGUSR1 (%d)! Mi sono svegliato.\n", sig);
}

int main() {
    pid_t pid = fork();

    if (pid < 0) {
        perror("Errore fork");
        exit(1);
    }

    if (pid == 0) {
        // --- PROCESSO FIGLIO ---
        signal(SIGUSR1, sveglia_figlio);
        printf("  -> [FIGLIO PID %d] Mi metto in attesa con pause()...\n", getpid());
        
        pause(); // Sospende il processo finché non arriva un segnale gestito
        
        printf("  -> [FIGLIO] Eseguo il mio compito e termino.\n");
        exit(0);
    } else {
        // --- PROCESSO PADRE ---
        printf("[PADRE PID %d] Preparo i dati per 3 secondi prima di sbloccare il figlio...\n", getpid());
        sleep(3);
        
        printf("[PADRE] Invio SIGUSR1 al figlio (PID %d)...\n", pid);
        kill(pid, SIGUSR1); // Invia il segnale al figlio
        
        wait(NULL); // Attende la chiusura del figlio
        printf("[PADRE] Figlio terminato. Fine programma.\n");
    }

    return 0;
}

