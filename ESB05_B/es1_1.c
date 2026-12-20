#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>

int count = 0;

void handler_sigint(int sig) {
    count++;
    if (count < 3) {
        printf("\nHai premuto CTRL-C! (%d/3)\n", count);
    } else {
        printf("\nArrivederci!\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, handler_sigint);
    printf("Premi CTRL-C (terminerà al 3° tentativo)...\n");

    while (1) {
        pause();
    }
    return 0;
}
