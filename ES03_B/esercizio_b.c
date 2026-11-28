#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    // Variabili nel processo padre inizializzate prima della fork()
    int num1 = 6;
    int num2 = 4;
    int ris = 0;
    int operazione = 2; // 1 = somma, 2 = moltiplicazione

    int status;
    pid_t pid = fork();

    if (pid < 0) {
        perror("Errore nella fork");
        exit(1);
    }

    if (pid == 0) {
        // --- PROCESSO FIGLIO ---
        if (operazione == 1) {
            ris = num1 + num2;
            printf("[FIGLIO] Somma: %d + %d = %d\n", num1, num2, ris);
        } else if (operazione == 2) {
            ris = num1 * num2;
            printf("[FIGLIO] Moltiplicazione: %d * %d = %d\n", num1, num2, ris);
        } else {
            printf("[FIGLIO] Operazione non valida!\n");
            exit(255);
        }

        // Restituisce il risultato come exit status
        exit(ris);
    } else {
        // --- PROCESSO PADRE ---
        printf("[PADRE] Attendo la terminazione del figlio (PID %d)...\n", pid);
        wait(&status);

        if (WIFEXITED(status)) {
            int exit_status = WEXITSTATUS(status);
            printf("[PADRE] Figlio terminato. Exit status ricevuto: %d\n", exit_status);
        }
    }

    return 0;
}
