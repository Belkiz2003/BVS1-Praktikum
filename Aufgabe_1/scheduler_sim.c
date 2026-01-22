/*
 * DATEI: scheduler_sim.c
 * MODUL: Betriebssysteme und Verteilte Systeme 1
 * AUFGABE: 1 (Scheduling-Simulation)
 *
 * BESCHREIBUNG:
 * Simuliert die Scheduling-Strategien FIFO, SJF und VRR (Round Robin)
 * für eine feste Liste von Jobs.
 * Berechnet für jeden Algorithmus:
 * - Gesamtlaufzeit (Makespan)
 * - Durchlaufzeit (Turnaround Time, Tr)
 * - Wartezeit (Waiting Time, Tw)
 * - Fließgrad (Normalized Turnaround Time, Tr/Ts)
 *
 * KOMPILIEREN:
 * gcc -o scheduler_sim scheduler_sim.c
 *
 * AUSFÜHREN:
 * ./scheduler_sim
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define ANZ_JOBS 5
#define QUANTUM 2

// Struktur für einen Job (Prozess)
typedef struct {
    int id;             // Job ID (z.B. 1, 2, 3...)
    int ankunft;        // Ankunftszeit (Arrival Time)
    int bedienzeit;     // Ausführungszeit / Burst Time (Ts)
    
    // Simulations-Variablen
    int restzeit;       // Verbleibende Rechenzeit (für Round Robin)
    int startzeit;      // Wann lief der Job zum ersten Mal? (für Reaktionszeit, optional)
    int endezeit;       // Zeitpunkt der Fertigstellung
    bool erledigt;      // Status
} Job;

// --- Funktionsprototypen ---
void reset_jobs(Job quelle[], Job ziel[], int n);
void print_tabelle(Job jobs[], int n, const char* algorithmus_name);
void run_fifo(Job jobs[], int n);
void run_sjf(Job jobs[], int n);
void run_vrr(Job jobs[], int n);

int main() {
    // Testdaten gemäß Aufgabenstellung:
    // Ankunftszeiten: 0, 1, 2, 3, 4
    // Ausführungszeit: 5, 3, 8, 6, 2
    Job original_jobs[ANZ_JOBS] = {
        {1, 0, 5, 0, 0, 0, false}, // Job A
        {2, 1, 3, 0, 0, 0, false}, // Job B
        {3, 2, 8, 0, 0, 0, false}, // Job C
        {4, 3, 6, 0, 0, 0, false}, // Job D
        {5, 4, 2, 0, 0, 0, false}  // Job E
    };

    Job sim_jobs[ANZ_JOBS]; // Arbeitskopie für die jeweilige Simulation

    printf("=== SCHEDULING SIMULATION ===\n");
    printf("Parameter: %d Jobs, VRR-Quantum = %d\n\n", ANZ_JOBS, QUANTUM);

    // 1. FIFO (First-In-First-Out)
    reset_jobs(original_jobs, sim_jobs, ANZ_JOBS);
    run_fifo(sim_jobs, ANZ_JOBS);

    // 2. SJF (Shortest Job First) - Non-Preemptive
    reset_jobs(original_jobs, sim_jobs, ANZ_JOBS);
    run_sjf(sim_jobs, ANZ_JOBS);

    // 3. VRR (Virtuelles Round Robin / hier Round Robin)
    reset_jobs(original_jobs, sim_jobs, ANZ_JOBS);
    run_vrr(sim_jobs, ANZ_JOBS);

    return 0;
}

/*
 * Setzt das Job-Array auf den Startzustand zurück.
 */
void reset_jobs(Job quelle[], Job ziel[], int n) {
    for(int i = 0; i < n; i++) {
        ziel[i] = quelle[i];
        ziel[i].restzeit = quelle[i].bedienzeit;
        ziel[i].erledigt = false;
        ziel[i].endezeit = 0;
    }
}

/*
 * Gibt die berechneten Metriken tabellarisch aus.
 * Formeln gemäß Vorlesung/Übung:
 * Tr (Durchlauf) = Ende - Ankunft
 * Tw (Warte)     = Tr - Bedienzeit
 * Fließgrad      = Tr / Bedienzeit
 */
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
    
    printf("\n");
    printf("Gesamtlaufzeit (T_gesamt): %d\n", t_gesamt);
    printf("Durchschn. Durchlaufzeit:  %.2f\n", summe_tr / n);
    printf("Durchschn. Wartezeit:      %.2f\n", summe_tw / n);
    printf("Durchschn. Fließgrad:      %.2f\n", summe_flies / n);
    printf("==================================================================\n\n");
}

/*
 * Algorithmus: FIFO
 * Die Jobs werden strikt nach ihrer Ankunftszeit (Index im Array) abgearbeitet.
 */
void run_fifo(Job jobs[], int n) {
    int zeit = 0;
    for(int i = 0; i < n; i++) {
        // Falls CPU leerläuft (Job noch nicht da)
        if(zeit < jobs[i].ankunft) {
            zeit = jobs[i].ankunft;
        }
        zeit += jobs[i].bedienzeit;
        jobs[i].endezeit = zeit;
        jobs[i].erledigt = true;
    }
    print_tabelle(jobs, n, "FIFO");
}

/*
 * Algorithmus: SJF (Non-Preemptive)
 * Wählt aus den *verfügbaren* Jobs den kürzesten aus.
 * Einmal gestartet, läuft ein Job bis zum Ende durch.
 */
void run_sjf(Job jobs[], int n) {
    int zeit = 0;
    int erledigte = 0;

    while(erledigte < n) {
        int idx_best = -1;
        int min_ts = INT_MAX;

        // Suche kürzesten Job, der schon angekommen ist
        for(int i = 0; i < n; i++) {
            if(!jobs[i].erledigt && jobs[i].ankunft <= zeit) {
                if(jobs[i].bedienzeit < min_ts) {
                    min_ts = jobs[i].bedienzeit;
                    idx_best = i;
                }
                // Bei gleicher Bedienzeit: FIFO-Regel (niedrigerer Index gewinnt)
            }
        }

        if(idx_best != -1) {
            // Job ausführen
            zeit += jobs[idx_best].bedienzeit;
            jobs[idx_best].endezeit = zeit;
            jobs[idx_best].erledigt = true;
            erledigte++;
        } else {
            // Leerlauf
            zeit++;
        }
    }
    print_tabelle(jobs, n, "SJF (Non-Preemptive)");
}

/*
 * Algorithmus: Virtuelles Round Robin (RR)
 * Da keine I/O-Zeiten gegeben sind, entspricht dies Standard-Round-Robin.
 * Quantum = 2.
 * Neue Jobs reihen sich hinten in die Queue ein.
 */
void run_vrr(Job jobs[], int n) {
    int zeit = 0;
    int erledigte = 0;
    
    // Einfache Queue-Simulation:
    // Wir nutzen ein Array von Indizes als Warteschlange.
    // Kapazität sicherheitshalber groß genug (bei vielen Switches).
    int queue[1000]; 
    int q_head = 0;
    int q_tail = 0;

    // Hilfsarray, um zu merken, welche Jobs schon in der Queue waren
    bool in_queue[ANZ_JOBS] = {false};

    // Ersten Job (Zeit 0) hinzufügen, falls vorhanden
    for(int i=0; i<n; i++){
        if(jobs[i].ankunft == 0) {
            queue[q_tail++] = i;
            in_queue[i] = true;
        }
    }

    while(erledigte < n) {
        if(q_head == q_tail) {
            // Queue leer -> Zeit läuft weiter, prüfe auf Ankünfte
            zeit++;
            for(int i=0; i<n; i++) {
                if(!in_queue[i] && jobs[i].ankunft <= zeit) {
                    queue[q_tail++] = i;
                    in_queue[i] = true;
                }
            }
            continue;
        }

        // Job holen
        int current = queue[q_head++];
        
        // Ausführungsdauer bestimmen (Quantum oder Restzeit)
        int run_time = (jobs[current].restzeit > QUANTUM) ? QUANTUM : jobs[current].restzeit;
        
        // Zeit fortschreiben
        zeit += run_time;
        jobs[current].restzeit -= run_time;

        // Prüfen: Welche Jobs sind WÄHREND dieser Ausführung neu angekommen?
        // Wichtig: Diese kommen VOR dem verdrängten Job in die Queue (typisch für RR)
        for(int i=0; i<n; i++) {
            if(!in_queue[i] && jobs[i].ankunft <= zeit) {
                queue[q_tail++] = i;
                in_queue[i] = true;
            }
        }

        if(jobs[current].restzeit > 0) {
            // Job noch nicht fertig -> wieder hinten anstellen
            queue[q_tail++] = current;
        } else {
            // Job fertig
            jobs[current].endezeit = zeit;
            jobs[current].erledigt = true;
            erledigte++;
        }
    }
    print_tabelle(jobs, n, "Virtuelles Round Robin (Q=2)");
}