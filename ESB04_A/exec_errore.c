#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int status;
    int pid = fork();

    if (pid == 0) {
        printf("[Figlio] Provo ad eseguire un comando inesistente...\n");
        // Percorso volutamente sbagliato
        execl("/bin/comando_inesistente", "comando", (char *)0);

        // Poiché execl fallisce, il controllo passa alle righe seguenti
        perror("[Figlio] Errore rilevato");
        exit(112);
    } else {
        wait(&status);
        printf("[Padre] Il figlio è uscito con codice errore: %d\n", WEXITSTATUS(status));
    }

    return 0;
}
