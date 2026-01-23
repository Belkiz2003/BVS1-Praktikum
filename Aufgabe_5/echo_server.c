/*
 * DATEI: echo_server.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 5 (TCP Echo Server)
 *
 * BESCHREIBUNG:
 * Startet einen TCP-Server auf Port 5555.
 * Liest Daten vom Client mittels read() und sendet sie mittels write() zurück.
 * * KORREKTUR-INFO:
 * - Verwendung von write() statt send() gemäß Aufgabenstellung.
 * - Verwendung von read() statt recv().
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5555
#define BUFFER_SIZE 1024

int main() {
    int server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    printf("=== Echo Server gestartet ===\n");

    // 1. Socket erstellen (IPv4, TCP)
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket-Fehler");
        exit(EXIT_FAILURE);
    }

    // Option: Port sofort wiederverwendbar machen
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    // 2. Adresse binden
    // WICHTIG: INADDR_ANY und htons() nutzen, wie gefordert.
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(PORT);       

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind fehlgeschlagen (Port belegt?)");
        exit(EXIT_FAILURE);
    }

    // 3. Listen (Warteschlange)
    if (listen(server_fd, 3) < 0) {
        perror("Listen fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    printf("[Server] Lausche auf Port %d (INADDR_ANY)...\n", PORT);

    // 4. Verbindung akzeptieren (blockierend)
    if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    printf("[Server] Verbindung akzeptiert.\n");

    // 5. Daten lesen und zurückschreiben (Echo)
    // Verwende read() und write() statt recv()/send()
    ssize_t valread = read(client_socket, buffer, BUFFER_SIZE - 1);
    
    if (valread > 0) {
        buffer[valread] = '\0'; // Null-Terminierung sicherstellen
        printf("[Server] Empfangen: %s", buffer); // buffer enthält meist schon Newline von fgets

        // Zurücksenden (Echo)
        ssize_t valwrite = write(client_socket, buffer, valread);
        if (valwrite < 0) {
            perror("Fehler beim Senden (write)");
        } else {
            printf("[Server] Echo gesendet (%ld Bytes).\n", valwrite);
        }
    } else if (valread == 0) {
        printf("[Server] Client hat Verbindung geschlossen.\n");
    } else {
        perror("Fehler beim Lesen (read)");
    }

    // 6. Verbindung schließen
    close(client_socket);
    close(server_fd);
    
    printf("[Server] Beendet.\n");
    return 0;
}