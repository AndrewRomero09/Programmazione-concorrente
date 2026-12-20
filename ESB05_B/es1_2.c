#include <stdio.h>
#include <unistd.h>
#include <signal.h>

void handler_ignora(int sig) {
    printf("\nSIGINT ricevuto ma ignorato!\n");
}

int main() {
    // Intercetta SIGINT stampando l'avviso (in alternativa: signal(SIGINT, SIG_IGN);)
    signal(SIGINT, handler_ignora);

    printf("SIGINT ignorato per 10 secondi. Prova a premere CTRL-C...\n");

    unsigned int tempo_rimanente = 10;
    while (tempo_rimanente > 0) {
        tempo_rimanente = sleep(tempo_rimanente);
    }

    // Ripristina il comportamento di default
    signal(SIGINT, SIG_DFL);
    printf("\nComportamento default ripristinato. CTRL-C ora terminerà il programma.\n");

    while (1) {
        pause();
    }
    return 0;
}
