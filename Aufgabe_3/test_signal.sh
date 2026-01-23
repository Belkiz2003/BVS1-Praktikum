#!/bin/bash
# DATEI: test_signal.sh
# ZWECK: Automatisiertes Testen von Aufgabe 3

echo "=== 1. Kompilieren von signal_info.c ==="
gcc -o signal_info signal_info.c

if [ $? -ne 0 ]; then
    echo "Fehler beim Kompilieren!"
    exit 1
fi

echo "=== 2. Programm im Hintergrund starten ==="
./signal_info &
PID=$!
echo "Prozess läuft mit PID: $PID"

# Kurze Pause, damit das Programm sicher gestartet ist
sleep 1

echo ""
echo "=== 3. Sende Signal 1: SIGUSR1 ==="
kill -SIGUSR1 $PID
sleep 1

echo ""
echo "=== 4. Sende Signal 2: SIGINT (Simuliert Strg+C) ==="
kill -SIGINT $PID
sleep 1

echo ""
echo "=== 5. Sende Signal 3: SIGTERM (Sollte das Programm beenden) ==="
kill -SIGTERM $PID
sleep 1

# Prüfen, ob der Prozess noch existiert
if ps -p $PID > /dev/null; then
    echo "ACHTUNG: Prozess läuft immer noch! (Fehler)"
    kill -9 $PID # Aufräumen
else
    echo "ERFOLG: Prozess hat sich wie erwartet beendet."
fi

echo ""
echo "=== Test beendet ==="