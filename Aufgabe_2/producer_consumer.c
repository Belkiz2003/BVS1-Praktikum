/*
 * DATEI: producer_consumer.c
 * AUFGABE: 2 (Semaphoren)
 * KOMPILIEREN: gcc -pthread -o producer_consumer producer_consumer.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 5
#define LOOPS 15

int buffer[BUFFER_SIZE];
int in = 0, out = 0;
sem_t mutex, empty, full;

void* producer(void* arg) {
    for (int i = 0; i < LOOPS; i++) {
        int item = rand() % 100;
        sem_wait(&empty);
        sem_wait(&mutex);
        
        buffer[in] = item;
        printf("\033[0;32m[Producer]\033[0m Schreibt %2d an Index %d\n", item, in);
        in = (in + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&full);
        usleep(rand() % 100000);
    }
    return NULL;
}

void* consumer(void* arg) {
    for (int i = 0; i < LOOPS; i++) {
        sem_wait(&full);
        sem_wait(&mutex);

        int item = buffer[out];
        printf("\033[0;34m    [Consumer]\033[0m Liest    %2d von Index %d\n", item, out);
        out = (out + 1) % BUFFER_SIZE;

        sem_post(&mutex);
        sem_post(&empty);
        usleep(rand() % 150000);
    }
    return NULL;
}

int main() {
    pthread_t p, c;
    srand(time(NULL));
    sem_init(&mutex, 0, 1);
    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full, 0, 0);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    sem_destroy(&mutex); sem_destroy(&empty); sem_destroy(&full);
    return 0;
}