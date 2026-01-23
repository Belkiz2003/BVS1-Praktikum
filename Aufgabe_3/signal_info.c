/*
 * DATEI: signal_info.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 3 (UNIX-Signale)
 *
 * BESCHREIBUNG:
 * Registriert Signal-Handler für SIGINT, SIGTERM und SIGUSR1 mittels sigaction(2).
 * Zählt eingehende Signale hoch und beendet sich nach dem dritten Empfang.
 *
 * SICHERHEITSHINWEIS:
 * Im Signal-Handler wird _exit() statt exit() verwendet, um Async-Signal-Safety
 * zu gewährleisten. printf() wird hier aus pragmatischen Gründen für die Ausgabe
 * genutzt (in Produktionscode würde man write() bevorzugen).
 *
 * KOMPILIEREN:
 * gcc -o signal_info signal_info.c
 */

#define _POSIX_C_SOURCE 200809L // POSIX-Standard aktivieren

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

/* * Globale Zählervariable.
 * 'volatile sig_atomic_t' garantiert atomaren Zugriff und verhindert Optimierungsfehler.
 */
volatile sig_atomic_t signal_counter = 0;

/*
 * Der Signal-Handler
 */
void my_handler(int sig_nr) {
    // 1. Zähler erhöhen
    signal_counter++;

    // 2. Signalnamen bestimmen
    const char *sig_name = "UNKNOWN";
    switch(sig_nr) {
        case SIGINT:  sig_name = "SIGINT";  break;
        case SIGTERM: sig_name = "SIGTERM"; break;
        case SIGUSR1: sig_name = "SIGUSR1"; break;
    }

    // Ausgabe (Signalname und Nummer wie gefordert)
    printf("\n>>> Signal empfangen: %s (Nummer: %d)\n", sig_name, sig_nr);
    printf(">>> Globaler Zähler: %d\n", signal_counter);

    // 3. Abbruchbedingung prüfen (nach dem 3. Signal)
    if(signal_counter >= 3) {
        printf("--> Limit erreicht (3 Signale). Programm beendet sich kontrolliert.\n");
        
        // WICHTIG: _exit() nutzen statt exit(), um Deadlocks mit Puffer-Flush zu vermeiden.
        _exit(EXIT_SUCCESS); 
    }
}

int main() {
    printf("--- Programm signal_info gestartet (PID: %d) ---\n", getpid());
    printf("Warte auf Signale (SIGINT, SIGTERM, SIGUSR1)...\n");
    printf("Tipp: Nutze 'kill -SIGUSR1 %d' in einem anderen Terminal.\n\n", getpid());

    struct sigaction sa;

    // Struktur sicherheitshalber komplett nullen
    memset(&sa, 0, sizeof(sa));

    // Handler setzen
    sa.sa_handler = my_handler;

    // Maske leeren (keine zusätzlichen Signale blockieren)
    sigemptyset(&sa.sa_mask);

    // SA_RESTART: Unterbrochene Systemaufrufe (wie read/pause) automatisch neu starten
    sa.sa_flags = SA_RESTART;

    // Signale registrieren (mit Fehlerbehandlung)
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("Fehler bei SIGINT");
        exit(EXIT_FAILURE);
    }
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("Fehler bei SIGTERM");
        exit(EXIT_FAILURE);
    }
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("Fehler bei SIGUSR1");
        exit(EXIT_FAILURE);
    }

    // Endlosschleife: Warten auf Signale
    while(1) {
        pause(); // Legt den Prozess schlafen, spart CPU
    }

    return 0;
}