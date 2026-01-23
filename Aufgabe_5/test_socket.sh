#!/bin/bash
# DATEI: test_socket.sh
# ZWECK: Automatisiertes Testen von Aufgabe 5 (mit write/read)

echo "--- 1. Kompilieren ---"
gcc -o echo_server echo_server.c
if [ $? -ne 0 ]; then echo "Fehler bei Server-Kompilierung"; exit 1; fi

gcc -o echo_client echo_client.c
if [ $? -ne 0 ]; then echo "Fehler bei Client-Kompilierung"; exit 1; fi

echo "--- 2. Server starten ---"
./echo_server &
SERVER_PID=$!
echo "Server PID: $SERVER_PID"
sleep 1

echo ""
echo "--- 3. Client ausführen ---"
# Wir pipen den Text hinein, damit fgets ihn liest
echo "Hallo Betriebssysteme!" | ./echo_client

echo ""
echo "--- 4. Cleanup ---"
sleep 1
if ps -p $SERVER_PID > /dev/null; then
    kill $SERVER_PID
    echo "Server beendet."
fi

echo "--- Test Ende ---"