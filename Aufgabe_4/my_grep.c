/*
 * DATEI: my_grep.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 4 (Prozessverwaltung mit fork/exec)
 *
 * BESCHREIBUNG:
 * Dieses Programm demonstriert die Erzeugung eines neuen Prozesses mittels fork().
 * Der Kindprozess nutzt execlp(), um das Programm 'grep' zu laden und
 * nach dem Muster ".c" zu suchen.
 *
 * Der Elternprozess wartet mittels wait(), bis das Kind beendet ist,
 * um Zombie-Prozesse zu verhindern.
 *
 * HINWEIS ZUM VERHALTEN:
 * Da execlp("grep", "grep", ".c", NULL) keine Datei als Argument übergibt,
 * liest grep von der Standardeingabe (STDIN). Das Programm scheint daher
 * zu "hängen", bis man Text eingibt und mit STRG+D (EOF) beendet, oder
 * man leitet Text mittels Pipe hinein (siehe test_grep.sh).
 *
 * KOMPILIEREN:
 * gcc -o my_grep my_grep.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // für fork, execlp
#include <sys/types.h>  // für pid_t
#include <sys/wait.h>   // für wait

int main() {
    printf("[Eltern]  Programm gestartet (PID: %d)\n", getpid());
    printf("[Eltern]  Versuche, Kindprozess zu erzeugen...\n");

    // 1. Prozess duplizieren
    pid_t pid = fork();

    if (pid < 0) {
        // Fehlerfall
        perror("Fehler bei fork");
        exit(EXIT_FAILURE);
    } 
    else if (pid == 0) {
        // --- KINDPROZESS ---
        // Ab hier läuft der Code im neuen Prozess (Kopie des Elternprozesses)
        
        printf("[Kind]    Ich bin der Kindprozess (PID: %d)\n", getpid());
        printf("[Kind]    Führe 'grep .c' aus und ersetze mein Programm...\n");
        
        // Hinweis: Eventuell nicht benötigte File-Deskriptoren schließen,
        // falls dieses Programm Teil einer größeren Pipe-Kette wäre.
        // Hier im Standalone-Betrieb nutzen wir stdin/stdout weiter.

        // 2. Programmcode ersetzen
        // Argumente:
        // 1. Dateiname ("grep") -> wird im PATH gesucht
        // 2. Arg0 ("grep")      -> Name des Programms in der Prozessliste
        // 3. Arg1 (".c")        -> Suchmuster (Regex: beliebiges Zeichen + 'c')
        // 4. NULL               -> Markiert das Ende der Argumentenliste
        execlp("grep", "grep", ".c", NULL);

        // Dieser Code wird NUR erreicht, wenn execlp fehlschlägt!
        perror("[Kind]    Fehler bei execlp");
        exit(EXIT_FAILURE);
    } 
    else {
        // --- ELTERNPROZESS ---
        printf("[Eltern]  Kind erzeugt mit PID %d. Ich warte nun...\n", pid);

        // 3. Auf Beendigung des Kindes warten
        // wait() blockiert, bis ein Kindprozess den Status ändert.
        // Dies verhindert "Zombie"-Prozesse.
        int status;
        wait(&status);

        if (WIFEXITED(status)) {
            printf("[Eltern]  Kind hat sich regulär beendet (Exit-Code: %d).\n", WEXITSTATUS(status));
        } else {
            printf("[Eltern]  Kind wurde abnormal beendet.\n");
        }
    }

    printf("[Eltern]  Ende.\n");
    return 0;
}