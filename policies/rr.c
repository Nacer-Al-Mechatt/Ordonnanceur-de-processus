#include "../include/scheduler.h"

void policy_rr(Simulateur* sim) {
    static int last_idx = -1;
    
    if (sim->processus_running != -1) {
        if (sim->quantum_restant <= 0) {
            sim->processus[sim->processus_running].etat = ETAT_READY;
            sim->processus_running = -1;
            sim->quantum_restant = QUANTUM;
            printf("[T=%d] RR: quantum expire pour %s\n", sim->temps_courant, 
                   sim->processus[sim->processus_running].nom);
        } else {
            return;
        }
    }
    
    int nb_ready = 0;
    for (int i = 0; i < sim->nb_processus; i++) {
        if (sim->processus[i].etat == ETAT_READY && 
            sim->processus[i].arrivee <= sim->temps_courant) {
            nb_ready++;
        }
    }
    
    if (nb_ready == 0) return;
    
    for (int i = 1; i <= sim->nb_processus; i++) {
        int idx = (last_idx + i) % sim->nb_processus;
        if (sim->processus[idx].etat == ETAT_READY && 
            sim->processus[idx].arrivee <= sim->temps_courant) {
            sim->processus_running = idx;
            sim->processus[idx].etat = ETAT_RUNNING;
            last_idx = idx;
            sim->quantum_restant = QUANTUM;
            printf("[T=%d] RR: %s selectionne (quantum=%d)\n", 
                   sim->temps_courant, sim->processus[idx].nom, QUANTUM);
            return;
        }
    }
}