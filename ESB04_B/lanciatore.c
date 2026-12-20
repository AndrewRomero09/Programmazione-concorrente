#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int status;
    pid_t pid = fork();

    if (pid < 0) {
        perror("Errore nella fork");
        exit(1);
    }

    if (pid == 0) {
        // Processo figlio: esegue ./somma passando "15" e "27"
        execl("./somma", "somma", "15", "27", (char *)0);

        // Eseguito solo se execl fallisce (es. se ./somma non è stato compilato)
        perror("Errore nell'avvio di ./somma");
        exit(1);
    } else {
        // Processo padre: attende la terminazione di ./somma
        wait(&status);
        printf("Calcolo completato\n");
    }

    return 0;
}
