#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSUS 10
#define MAX_NOM 50
#define MAX_CYCLES 20
#define QUANTUM 2

#define CYCLE_CPU 0
#define CYCLE_IO 1
#define ETAT_READY 0
#define ETAT_RUNNING 1
#define ETAT_WAIT_IO 2
#define ETAT_TERMINE 3

typedef struct {
    int type;
    int duree;
} Cycle;

typedef struct {
    char nom[MAX_NOM];
    int arrivee;
    int cycles_count;
    Cycle cycles[MAX_CYCLES];
    int etat;
    int cycle_courant;
    int temps_restant;
    int temps_execute;
    int temps_attente;
    int temps_reponse;
    int temps_fin;
    int premier_CPU;
} Processus;

typedef struct {
    Processus processus[MAX_PROCESSUS];
    int nb_processus;
    int temps_courant;
    int processus_running;
    int quantum_restant;
} Simulateur;

void lire_configuration(char* fichier, Simulateur* sim);
void initialiser_simulateur(Simulateur* sim);
void avancer_temps(Simulateur* sim, int duree);
void gerer_arrivees(Simulateur* sim);
void gerer_IO(Simulateur* sim);
int executer_processus(Simulateur* sim, int idx, int duree);  // Changé: int au lieu de void
int tous_termines(Simulateur* sim);
void afficher_statistiques(Simulateur* sim, char* politique);
void simuler(Simulateur* sim, void (*policy)(Simulateur*), char* nom_policy);
void copier_simulateur(Simulateur* dest, Simulateur* src);

void policy_fifo(Simulateur* sim);
void policy_sjf(Simulateur* sim);
void policy_rr(Simulateur* sim);
void policy_priority(Simulateur* sim);

#endif