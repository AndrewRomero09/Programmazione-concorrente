#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // Variabili inizializzate nel processo padre prima delle fork()
    int num1 = 6;
    int num2 = 4;
    int ris = 0;

    int status;
    pid_t pid1, pid2;

    printf("[PADRE - PID %d] Valori iniziali: num1 = %d, num2 = %d\n", getpid(), num1, num2);

    // --- CREAZIONE PRIMO FIGLIO (Moltiplicazione) ---
    pid1 = fork();
    if (pid1 < 0) {
        perror("Errore nella prima fork");
        exit(1);
    }
    if (pid1 == 0) {
        ris = num1 * num2;
        printf("  -> [FIGLIO 1 - PID %d] Eseguo moltiplicazione: %d * %d = %d\n", getpid(), num1, num2, ris);
        exit(ris); // Restituisce 24 al padre
    }

    // --- CREAZIONE SECONDO FIGLIO (Somma) ---
    pid2 = fork();
    if (pid2 < 0) {
        perror("Errore nella seconda fork");
        exit(1);
    }
    if (pid2 == 0) {
        ris = num1 + num2;
        printf("  -> [FIGLIO 2 - PID %d] Eseguo somma: %d + %d = %d\n", getpid(), num1, num2, ris);
        exit(ris); // Restituisce 10 al padre
    }

    // --- PROCESSO PADRE ---
    // Attende la terminazione di entrambi i figli (2 chiamate a wait)
    for (int i = 0; i < 2; i++) {
        pid_t pid_terminato = wait(&status);

        if (WIFEXITED(status)) {
            int valore = WEXITSTATUS(status);
            
            // Riconosce quale figlio ha restituito il risultato confrontando i PID
            if (pid_terminato == pid1) {
                printf("[PADRE] Terminato Figlio 1 (PID %d) -> Risultato moltiplicazione: %d\n", pid_terminato, valore);
            } else if (pid_terminato == pid2) {
                printf("[PADRE] Terminato Figlio 2 (PID %d) -> Risultato somma: %d\n", pid_terminato, valore);
            }
        }
    }

    printf("[PADRE] Tutti i figli sono terminati.\n");
    return 0;
}

