#!/bin/bash
# DATEI: test_socket.sh
# ZWECK: Automatisiertes Testen von Server und Client für Aufgabe 5

echo "=== 1. Kompilieren ==="
gcc -o echo_server echo_server.c
gcc -o echo_client echo_client.c

if [ $? -ne 0 ]; then
    echo "Fehler beim Kompilieren!"
    exit 1
fi

echo "=== 2. Server im Hintergrund starten ==="
./echo_server &
SERVER_PID=$!
echo "Server läuft mit PID: $SERVER_PID"

# Kurz warten, damit der Server bereit ist
sleep 1

echo ""
echo "=== 3. Client starten (Simulierte Eingabe) ==="
# Wir senden den Text "Hallo Betriebssysteme" an den Client,
# der ihn dann an den Server sendet.
echo "Hallo Betriebssysteme" | ./echo_client

echo ""
echo "=== 4. Aufräumen ==="
# Da unser einfacher Server sich nach einer Verbindung beendet,
# sollte er schon weg sein. Sicherheitshalber prüfen wir das.
sleep 1
if ps -p $SERVER_PID > /dev/null; then
    echo "Server läuft noch, beende ihn..."
    kill $SERVER_PID
else
    echo "Server hat sich wie erwartet beendet."
fi

echo "=== Test beendet ==="