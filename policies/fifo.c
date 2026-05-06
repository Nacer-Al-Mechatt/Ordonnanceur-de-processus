#include "../include/scheduler.h"

void policy_fifo(Simulateur* sim) {
    int choisi = -1;
    int min_arrivee = 999999;
    
    for (int i = 0; i < sim->nb_processus; i++) {
        if (sim->processus[i].etat == ETAT_READY && 
            sim->processus[i].arrivee <= sim->temps_courant) {
            if (sim->processus[i].arrivee < min_arrivee) {
                min_arrivee = sim->processus[i].arrivee;
                choisi = i;
            }
        }
    }
    
    if (choisi != -1) {
        sim->processus_running = choisi;
        sim->processus[choisi].etat = ETAT_RUNNING;
    }
}