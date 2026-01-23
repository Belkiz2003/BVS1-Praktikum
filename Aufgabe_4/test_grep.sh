#!/bin/bash
# DATEI: test_grep.sh
# ZWECK: Testet Aufgabe 4 (my_grep)
# Wir pipen Text in das Programm, damit grep nicht ewig auf Tastatureingabe wartet.

echo "=== 1. Kompilieren ==="
gcc -o my_grep my_grep.c
if [ $? -ne 0 ]; then
    echo "Fehler beim Kompilieren."
    exit 1
fi

echo "=== 2. Ausführung testen ==="
echo "Erklärung: Wir senden eine Liste von Dateinamen an das Programm."
echo "grep soll Zeilen filtern, die '.c' enthalten (Regex: beliebiges Zeichen + c)."
echo "------------------------------------------------------------------"

# Wir simulieren Input. 
# "main.c" passt (enthält .c)
# "header.h" passt nicht
# "image.png" passt nicht
# "test.c" passt
# "backup.conf" passt (enthält 'co', also auch 'c' nach einem Zeichen? 
# Vorsicht: grep ".c" ist Regex. "."=beliebig. "conf" passt auf ".c" wegen "on" -> 'o' ist beliebig, dann 'n'... warte.
# Regex ".c": Ein Zeichen gefolgt von einem literal 'c'.
# in "conf": 'o' ist nicht 'c'.
# in "main.c": '.' gefolgt von 'c'. Passt.
# in "abc": 'b' gefolgt von 'c'. Passt.

input_text="main.c
header.h
image.png
test.c
abc_test"

# Das Programm ausführen und Input übergeben
echo "$input_text" | ./my_grep

echo "------------------------------------------------------------------"
echo "=== Test beendet ==="