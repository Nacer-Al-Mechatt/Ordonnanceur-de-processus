#include "../include/scheduler.h"

void policy_priority(Simulateur* sim) {
    int choisi = -1;
    int min_burst = 999999;
    
    for (int i = 0; i < sim->nb_processus; i++) {
        if (sim->processus[i].etat == ETAT_READY && 
            sim->processus[i].arrivee <= sim->temps_courant) {
            if (sim->processus[i].temps_restant < min_burst) {
                min_burst = sim->processus[i].temps_restant;
                choisi = i;
            }
        }
    }
    
    if (choisi != -1) {
        sim->processus_running = choisi;
        sim->processus[choisi].etat = ETAT_RUNNING;
    }
}