/*
 * DATEI: signal_info.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 3 (UNIX-Signale)
 *
 * BESCHREIBUNG:
 * Registriert Signal-Handler für SIGINT, SIGTERM und SIGUSR1 mittels sigaction(2).
 * Zählt eingehende Signale hoch und beendet sich nach dem dritten Empfang.
 *
 * KOMPILIEREN:
 * gcc -o signal_info signal_info.c
 *
 * AUSFÜHREN (Manuell):
 * ./signal_info
 */

#define _POSIX_C_SOURCE 200809L // POSIX-Standard aktivieren

#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>
#include <string.h>

// Globale Variable für den Zähler.
// 'volatile sig_atomic_t' ist der einzig sichere Typ für den Zugriff
// aus einem Signal-Handler heraus (verhindert Race Conditions und Optimierungsfehler).
volatile sig_atomic_t signal_counter = 0;

/*
 * Der Signal-Handler
 * Wird vom Betriebssystem aufgerufen, wenn ein registriertes Signal eintrifft.
 */
void my_handler(int sig_nr) {
    // Zähler inkrementieren
    signal_counter++;

    // Signalnamen bestimmen
    // Hinweis: In Produktionscode sollte man 'write' statt 'printf' nutzen,
    // da printf nicht "async-signal-safe" ist. Für diese Übung ist printf jedoch üblich.
    const char *name = "UNBEKANNT";
    switch(sig_nr) {
        case SIGINT:  name = "SIGINT";  break;
        case SIGTERM: name = "SIGTERM"; break;
        case SIGUSR1: name = "SIGUSR1"; break;
    }

    printf("\n>>> Signal empfangen: %s (Nummer: %d)\n", name, sig_nr);
    printf(">>> Aktueller Zählerstand: %d\n", signal_counter);

    // Abbruchbedingung prüfen
    if(signal_counter >= 3) {
        printf(">>> Limit erreicht (3 Signale). Programm beendet sich.\n");
        exit(0);
    }
}

int main() {
    printf("--- Prozess gestartet (PID: %d) ---\n", getpid());
    printf("Warte auf Signale (SIGINT, SIGTERM, SIGUSR1)...\n");
    printf("Tipp: Nutze 'kill -SIGUSR1 %d' in einem anderen Terminal.\n\n", getpid());

    struct sigaction sa;

    // Speicherbereich von sa mit 0 initialisieren
    memset(&sa, 0, sizeof(sa));

    // Handler-Funktion setzen
    sa.sa_handler = my_handler;

    // Maske leeren (keine zusätzlichen Signale blockieren während der Handler läuft)
    sigemptyset(&sa.sa_mask);

    // SA_RESTART sorgt dafür, dass Systemaufrufe (wie read/pause) neu gestartet werden,
    // falls sie durch ein Signal unterbrochen wurden.
    sa.sa_flags = SA_RESTART;

    // Registrierung der Signale
    // Fehlerbehandlung ist wichtig für robuste Systemprogrammierung
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("Fehler bei SIGINT");
        exit(1);
    }
    if (sigaction(SIGTERM, &sa, NULL) == -1) {
        perror("Fehler bei SIGTERM");
        exit(1);
    }
    if (sigaction(SIGUSR1, &sa, NULL) == -1) {
        perror("Fehler bei SIGUSR1");
        exit(1);
    }

    // Hauptschleife: CPU-schonendes Warten
    while(1) {
        pause(); // Legt den Prozess schlafen, bis ein Signal kommt
    }

    return 0;
}