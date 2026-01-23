/*
 * DATEI: echo_client.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 5 (TCP Client)
 *
 * BESCHREIBUNG:
 * Verbindet sich zu localhost:5555, sendet eine Eingabezeile und
 * gibt die Antwort aus.
 * * KORREKTUR-INFO:
 * - Verwendung von write() statt send().
 * - Verwendung von read() statt recv().
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5555
#define SERVER_IP "127.0.0.1" // Localhost
#define BUFFER_SIZE 1024

int main() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    char message[BUFFER_SIZE] = {0};

    printf("=== Echo Client gestartet ===\n");

    // 1. Socket erstellen
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket-Erstellung fehlgeschlagen");
        return -1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // IP konvertieren
    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("Ungültige Adresse / Adresse nicht unterstützt");
        return -1;
    }

    // 2. Verbinden
    printf("[Client] Verbinde zu %s:%d...\n", SERVER_IP, PORT);
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Verbindung fehlgeschlagen");
        return -1;
    }

    // 3. Eingabe lesen
    printf("Bitte Nachricht eingeben: ");
    if (fgets(message, BUFFER_SIZE, stdin) == NULL) {
        perror("Fehler bei der Eingabe");
        close(sock);
        return -1;
    }

    // 4. Senden (mit write wie gefordert)
    ssize_t bytes_sent = write(sock, message, strlen(message));
    if (bytes_sent < 0) {
        perror("Fehler beim Senden (write)");
        close(sock);
        return -1;
    }
    printf("[Client] Gesendet: %s", message); // message hat meist \n am Ende

    // 5. Empfangen (mit read wie gefordert)
    ssize_t bytes_received = read(sock, buffer, BUFFER_SIZE - 1);
    if (bytes_received > 0) {
        buffer[bytes_received] = '\0'; // Wichtig für printf
        printf("[Client] Server antwortet: %s", buffer);
    } else {
        printf("[Client] Keine Antwort oder Server geschlossen.\n");
    }

    // 6. Schließen
    close(sock);

    return 0;
}