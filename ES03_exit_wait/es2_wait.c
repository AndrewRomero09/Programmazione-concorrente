#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid1, pid2;
    int status;

    printf("[PADRE - PID %d] Avvio generazione figli...\n", getpid());

    // Creazione Primo Figlio
    pid1 = fork();
    if (pid1 == 0) {
        printf("  -> [FIGLIO 1 - PID %d] Calcolo 5 + 7 (impiego 3 sec)...\n", getpid());
        sleep(3);
        int risultato1 = 5 + 7;
        printf("  -> [FIGLIO 1] Finito! Invio risultato %d ed esco.\n", risultato1);
        exit(risultato1); // Restituisce 12
    }

    // Creazione Secondo Figlio
    pid2 = fork();
    if (pid2 == 0) {
        printf("  -> [FIGLIO 2 - PID %d] Calcolo 4 * 6 (impiego 1 sec)...\n", getpid());
        sleep(1);
        int risultato2 = 4 * 6;
        printf("  -> [FIGLIO 2] Finito! Invio risultato %d ed esco.\n", risultato2);
        exit(risultato2); // Restituisce 24
    }

    // Il padre attende entrambi i figli
    for (int i = 0; i < 2; i++) {
        pid_t pid_terminato = wait(&status);

        if (WIFEXITED(status)) {
            int valore_ricevuto = WEXITSTATUS(status);
            printf("[PADRE] Terminato il figlio con PID %d. Valore ricevuto: %d\n", 
                   pid_terminato, valore_ricevuto);
        }
    }

    printf("[PADRE] Tutti i figli sono terminati. Chiusura programma.\n");
    return 0;
}

