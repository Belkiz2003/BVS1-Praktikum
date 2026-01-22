/*
 * DATEI: echo_server.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 5 (TCP Echo Server)
 *
 * BESCHREIBUNG:
 * Startet einen TCP-Server (IPv4) auf Port 5555.
 * - Erzeugt Socket, bindet ihn an alle Interfaces (INADDR_ANY).
 * - Lauscht auf eingehende Verbindungen (listen).
 * - Akzeptiert eine Verbindung (accept).
 * - Liest Daten vom Client und sendet sie direkt zurück (Echo).
 *
 * KOMPILIEREN:
 * gcc -o echo_server echo_server.c
 *
 * AUSFÜHREN:
 * ./echo_server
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

    // 1. Socket erstellen (IPv4, TCP, Standard-Protokoll)
    // AF_INET = IPv4
    // SOCK_STREAM = TCP
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    // Option: Port sofort wiederverwendbar machen (verhindert "Address already in use" Fehler beim Neustart)
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    // 2. Adresse und Port binden
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Auf allen Netzwerkkarten lauschen
    address.sin_port = htons(PORT);       // Host-to-Network Short (Byte Order beachten!)

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    // 3. Auf Verbindungen lauschen (Warteschlange max 3)
    if (listen(server_fd, 3) < 0) {
        perror("Listen fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    printf("[Server] Gestartet auf Port %d. Warte auf Verbindung...\n", PORT);

    // 4. Verbindung akzeptieren (Blockiert, bis Client verbindet)
    if ((client_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Accept fehlgeschlagen");
        exit(EXIT_FAILURE);
    }

    printf("[Server] Client verbunden!\n");

    // 5. Kommunikation: Daten lesen
    // read() liefert die Anzahl der gelesenen Bytes zurück
    int valread = read(client_socket, buffer, BUFFER_SIZE);
    if (valread > 0) {
        printf("[Server] Empfangen: %s", buffer);

        // Daten zurücksenden (Echo)
        send(client_socket, buffer, valread, 0);
        printf("[Server] Echo gesendet.\n");
    }

    // 6. Verbindung schließen
    close(client_socket);
    close(server_fd);
    
    printf("[Server] Beendet.\n");
    return 0;
}