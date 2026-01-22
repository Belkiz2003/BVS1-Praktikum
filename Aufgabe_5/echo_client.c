/*
 * DATEI: echo_client.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 5 (TCP Client)
 *
 * BESCHREIBUNG:
 * Verbindet sich zum Echo-Server auf Localhost:5555.
 * - Liest Text von der Konsole.
 * - Sendet Text an Server.
 * - Empfängt Antwort und gibt sie aus.
 *
 * KOMPILIEREN:
 * gcc -o echo_client echo_client.c
 *
 * AUSFÜHREN:
 * ./echo_client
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
    char message[BUFFER_SIZE];

    // 1. Socket erstellen
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket-Erstellung Fehler");
        return -1;
    }

    // Server-Adresse konfigurieren
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // IP-Adresse von Text in Binärform umwandeln (inet_pton = presentation to network)
    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("Ungültige Adresse / Adresse nicht unterstützt");
        return -1;
    }

    // 2. Verbinden
    printf("[Client] Versuche Verbindung zu %s:%d...\n", SERVER_IP, PORT);
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Verbindung fehlgeschlagen (Ist der Server gestartet?)");
        return -1;
    }

    // 3. Benutzereingabe
    printf("Bitte Nachricht eingeben: ");
    if (fgets(message, BUFFER_SIZE, stdin) == NULL) {
        perror("Fehler beim Lesen der Eingabe");
        return -1;
    }

    // 4. Senden
    send(sock, message, strlen(message), 0);
    printf("[Client] Nachricht gesendet.\n");

    // 5. Empfangen (Echo)
    int valread = read(sock, buffer, BUFFER_SIZE);
    printf("[Client] Antwort vom Server: %s\n", buffer);

    // 6. Schließen
    close(sock);

    return 0;
}