/*
 * DATEI: scheduler_sim.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 1 (Scheduling-Simulation)
 *
 * BESCHREIBUNG:
 * Simuliert die Scheduling-Strategien FIFO, SJF und VRR (Round Robin).
 *
 * KOMPILIEREN: gcc -o scheduler_sim scheduler_sim.c
 * AUSFÜHREN: ./scheduler_sim
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ANZ_JOBS 5
#define QUANTUM 2

typedef struct {
    int id;
    int ankunft;
    int bedienzeit;
    int restzeit;
    int endezeit;
    bool erledigt;
} Job;

void reset_jobs(Job quelle[], Job ziel[], int n) {
    for(int i = 0; i < n; i++) {
        ziel[i] = quelle[i];
        ziel[i].restzeit = quelle[i].bedienzeit;
        ziel[i].erledigt = false;
        ziel[i].endezeit = 0;
    }
}

void print_tabelle(Job jobs[], int n, const char* algorithmus_name) {
    printf("--- Ergebnisse: %s ---\n", algorithmus_name);
    printf("ID | Ankunft | Bedien(Ts)| Ende | Durchlauf(Tr)| Warte(Tw) | Fließgrad\n");
    printf("---|---------|-----------|------|--------------|-----------|----------\n");
    
    float summe_tr = 0, summe_tw = 0, summe_flies = 0;
    int t_gesamt = 0;

    for(int i = 0; i < n; i++) {
        int tr = jobs[i].endezeit - jobs[i].ankunft;
        int tw = tr - jobs[i].bedienzeit;
        float fliess = (float)tr / jobs[i].bedienzeit;

        summe_tr += tr;
        summe_tw += tw;
        summe_flies += fliess;
        if(jobs[i].endezeit > t_gesamt) t_gesamt = jobs[i].endezeit;

        printf(" %d | %7d | %9d | %4d | %12d | %9d | %9.2f\n", 
               jobs[i].id, jobs[i].ankunft, jobs[i].bedienzeit, 
               jobs[i].endezeit, tr, tw, fliess);
    }
    printf("\nDurchschn. Tr: %.2f | Durchschn. Tw: %.2f | Durchschn. Fließgrad: %.2f\n\n", 
           summe_tr / n, summe_tw / n, summe_flies / n);
}

void run_fifo(Job jobs[], int n) {
    int zeit = 0;
    for(int i = 0; i < n; i++) {
        if(zeit < jobs[i].ankunft) zeit = jobs[i].ankunft;
        zeit += jobs[i].bedienzeit;
        jobs[i].endezeit = zeit;
    }
    print_tabelle(jobs, n, "FIFO");
}

void run_sjf(Job jobs[], int n) {
    int zeit = 0, erledigte = 0;
    while(erledigte < n) {
        int idx = -1, min_ts = INT_MAX;
        for(int i = 0; i < n; i++) {
            if(!jobs[i].erledigt && jobs[i].ankunft <= zeit && jobs[i].bedienzeit < min_ts) {
                min_ts = jobs[i].bedienzeit;
                idx = i;
            }
        }
        if(idx != -1) {
            zeit += jobs[idx].bedienzeit;
            jobs[idx].endezeit = zeit;
            jobs[idx].erledigt = true;
            erledigte++;
        } else zeit++;
    }
    print_tabelle(jobs, n, "SJF (Non-Preemptive)");
}

void run_vrr(Job jobs[], int n) {
    int zeit = 0, erledigte = 0;
    int queue[1000], head = 0, tail = 0;
    bool in_queue[ANZ_JOBS] = {false};

    // Initiale Jobs bei Zeit 0
    for(int i=0; i<n; i++) {
        if(jobs[i].ankunft == 0) { queue[tail++] = i; in_queue[i] = true; }
    }

    while(erledigte < n) {
        if(head == tail) {
            zeit++;
            for(int i=0; i<n; i++) {
                if(!in_queue[i] && jobs[i].ankunft <= zeit) { queue[tail++] = i; in_queue[i] = true; }
            }
            continue;
        }

        int curr = queue[head++];
        int run = (jobs[curr].restzeit > QUANTUM) ? QUANTUM : jobs[curr].restzeit;
        
        zeit += run;
        jobs[curr].restzeit -= run;

        // Neue Jobs einfügen bevor der alte zurückkommt
        for(int i=0; i<n; i++) {
            if(!in_queue[i] && jobs[i].ankunft <= zeit) { queue[tail++] = i; in_queue[i] = true; }
        }

        if(jobs[curr].restzeit > 0) queue[tail++] = curr;
        else {
            jobs[curr].endezeit = zeit;
            jobs[curr].erledigt = true;
            erledigte++;
        }
    }
    print_tabelle(jobs, n, "Virtuelles Round Robin (Q=2)");
}

int main() {
    Job daten[ANZ_JOBS] = {{1,0,5},{2,1,3},{3,2,8},{4,3,6},{5,4,2}};
    Job sim[ANZ_JOBS];
    reset_jobs(daten, sim, ANZ_JOBS); run_fifo(sim, ANZ_JOBS);
    reset_jobs(daten, sim, ANZ_JOBS); run_sjf(sim, ANZ_JOBS);
    reset_jobs(daten, sim, ANZ_JOBS); run_vrr(sim, ANZ_JOBS);
    return 0;
}