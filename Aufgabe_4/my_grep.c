/*
 * DATEI: my_grep.c
 * AUFGABE: 4 (Prozesse)
 * KOMPILIEREN: gcc -o my_grep my_grep.c
 * HINWEIS: Zum Testen 'test_grep.sh' nutzen oder Text eintippen und STRG+D drücken.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    printf("[Eltern] PID: %d. Erzeuge Kind...\n", getpid());
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork fehlgeschlagen");
        exit(1);
    } else if (pid == 0) {
        // Kindprozess
        // Sucht nach Zeichenkette, die 'c' enthält (Regex .c)
        execlp("grep", "grep", ".c", NULL);
        perror("execlp fehlgeschlagen"); // Nur bei Fehler erreichbar
        exit(1);
    } else {
        // Elternprozess
        wait(NULL); // Auf Kind warten
        printf("[Eltern] Kind beendet.\n");
    }
    return 0;
}