#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

int main() {
    int stato;
    pid_t pid;
    char comando[80];
    char scelta[10];

    while (1) {
        printf("\n[MINI-SHELL] Inserisci il comando da eseguire (es. ls, pwd, date): ");
        scanf("%s", comando);

        pid = fork();

        if (pid < 0) {
            perror("Errore nella creazione del processo (fork)");
            exit(1);
        }

        if (pid == 0) {
            // --- PROCESSO FIGLIO ---
            // Cerca il comando nel PATH di sistema ed esegue
            execlp(comando, comando, (char *)0);

            // Se arriva qui, significa che execlp ha fallito (comando non trovato)
            perror("[FIGLIO] Errore nell'esecuzione del comando");
            exit(127); // Codice standard Linux per "command not found"
        } else {
            // --- PROCESSO PADRE ---
            wait(&stato); // Attende la terminazione del figlio

            if (WIFEXITED(stato)) {
                int codice_uscita = WEXITSTATUS(stato);
                if (codice_uscita == 0) {
                    printf("[PADRE] Comando '%s' eseguito con successo (exit status: 0).\n", comando);
                } else {
                    printf("[PADRE] Errore! Il comando '%s' è terminato con codice: %d\n", comando, codice_uscita);
                }
            }
        }

        printf("\nVuoi eseguire un altro comando? (si/no): ");
        scanf("%s", scelta);
        if (strcmp(scelta, "si") != 0) {
            printf("Chiusura mini-shell.\n");
            break;
        }
    }

    return 0;
}
