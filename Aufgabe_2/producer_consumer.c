/*
 * DATEI: producer_consumer.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 2 (Semaphoren / Erzeuger-Verbraucher-Problem)
 *
 * BESCHREIBUNG:
 * Implementiert einen Ringpuffer (Größe 5) mit Producer- und Consumer-Thread.
 * Die Synchronisation erfolgt mittels POSIX-Semaphoren, um Race Conditions
 * zu verhindern.
 *
 * KOMPILIEREN:
 * gcc -pthread -o producer_consumer producer_consumer.c
 *
 * AUSFÜHREN:
 * ./producer_consumer
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>     // für usleep()
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 5       // Ringpuffer-Größe (Vorgabe: 5 Slots)
#define LOOPS 20            // Anzahl der items, die produziert/konsumiert werden

// --- Globale Variablen (Shared Memory) ---
int buffer[BUFFER_SIZE];
int in = 0;                 // Schreib-Index (Producer)
int out = 0;                // Lese-Index (Consumer)

// --- Semaphoren ---
sem_t mutex;    // Binärer Semaphor (Mutex) für den kritischen Abschnitt (Puffer-Zugriff)
sem_t empty;    // Zählender Semaphor: Anzahl der FREIEN Plätze
sem_t full;     // Zählender Semaphor: Anzahl der BELEGTEN Plätze

/*
 * PRODUCER (Erzeuger)
 * Erzeugt Daten und legt sie in den Puffer.
 */
void* producer(void* arg) {
    for (int i = 0; i < LOOPS; i++) {
        // 1. Daten erzeugen (simuliert)
        int item = rand() % 100;

        // 2. Warten auf freien Platz (dekrementiert 'empty')
        // Blockiert, wenn Puffer voll ist (empty == 0)
        sem_wait(&empty);

        // 3. Kritischen Abschnitt betreten (exklusiver Zugriff)
        sem_wait(&mutex);

        // --- Schreibvorgang ---
        buffer[in] = item;
        printf("\033[0;32m[Producer]\033[0m Schreibt %2d an Index %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE; // Ringpuffer-Logik
        
        // --- Ende Schreibvorgang ---

        // 4. Kritischen Abschnitt verlassen
        sem_post(&mutex);

        // 5. Signalisieren, dass ein neuer Datensatz da ist (inkrementiert 'full')
        sem_post(&full);

        // Zufällige Pause simulieren
        usleep(rand() % 150000); 
    }
    return NULL;
}

/*
 * CONSUMER (Verbraucher)
 * Entnimmt Daten aus dem Puffer.
 */
void* consumer(void* arg) {
    for (int i = 0; i < LOOPS; i++) {
        // 1. Warten auf Daten (dekrementiert 'full')
        // Blockiert, wenn Puffer leer ist (full == 0)
        sem_wait(&full);

        // 2. Kritischen Abschnitt betreten
        sem_wait(&mutex);

        // --- Lesevorgang ---
        int item = buffer[out];
        printf("\033[0;34m    [Consumer]\033[0m Liest    %2d von Index %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE; // Ringpuffer-Logik
        
        // --- Ende Lesevorgang ---

        // 3. Kritischen Abschnitt verlassen
        sem_post(&mutex);

        // 4. Signalisieren, dass ein Platz frei wurde (inkrementiert 'empty')
        sem_post(&empty);

        // Verarbeitung simulieren
        usleep(rand() % 200000);
    }
    return NULL;
}

int main() {
    pthread_t t_prod, t_cons;

    srand(time(NULL)); // Zufallsgenerator initialisieren
    printf("=== Start: Producer-Consumer Simulation (Puffer: %d) ===\n", BUFFER_SIZE);

    // Semaphoren initialisieren
    // sem_init(sem, pshared, value)
    sem_init(&mutex, 0, 1);             // 1 = Puffer ist frei (nicht gesperrt)
    sem_init(&empty, 0, BUFFER_SIZE);   // 5 = Alle Plätze sind anfangs leer
    sem_init(&full, 0, 0);              // 0 = Anfangs keine Daten vorhanden

    // Threads starten
    if (pthread_create(&t_prod, NULL, producer, NULL) != 0) {
        perror("Fehler bei Producer-Start"); return 1;
    }
    if (pthread_create(&t_cons, NULL, consumer, NULL) != 0) {
        perror("Fehler bei Consumer-Start"); return 1;
    }

    // Warten auf Ende der Threads
    pthread_join(t_prod, NULL);
    pthread_join(t_cons, NULL);

    // Ressourcen freigeben
    sem_destroy(&mutex);
    sem_destroy(&empty);
    sem_destroy(&full);

    printf("=== Simulation beendet ===\n");
    return 0;
}