#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int status;
    printf("[INIZIO] Prima della fork - PID=%d, PID padre=%d\n", getpid(), getppid());

    int pid = fork();

    if (pid == 0) {
        // Processo figlio
        printf("[Figlio] PID=%d, PID padre=%d -> Sostituisco il codice con 'ls -a'\n", getpid(), getppid());
        execl("/bin/ls", "ls", "-a", (char *)0);

        // Questa parte viene eseguita SOLO se execl fallisce
        perror("execl fallita");
        exit(112);
    } else {
        // Processo padre
        pid_t atteso = wait(&status);
        printf("[Padre] Figlio %d terminato con stato: %d\n", atteso, WEXITSTATUS(status));
    }

    return 0;
}
