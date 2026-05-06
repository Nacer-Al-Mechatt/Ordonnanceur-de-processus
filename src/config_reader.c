#include "../include/scheduler.h"

void lire_configuration(char* fichier, Simulateur* sim) {
    FILE* f = fopen(fichier, "r");
    if (!f) {
        printf("Erreur: Impossible d'ouvrir %s\n", fichier);
        exit(1);
    }
    
    char ligne[256];
    sim->nb_processus = 0;
    
    while (fgets(ligne, sizeof(ligne), f) && sim->nb_processus < MAX_PROCESSUS) {
        if (ligne[0] == '#' || ligne[0] == '\n' || ligne[0] == '\r') continue;
        
        Processus* p = &sim->processus[sim->nb_processus];
        char* token = strtok(ligne, " ,\n\r");
        if (!token) continue;
        
        strcpy(p->nom, token);
        token = strtok(NULL, " ,\n\r");
        p->arrivee = atoi(token);
        
        p->cycles_count = 0;
        int is_cpu = 1;
        
        while ((token = strtok(NULL, " ,\n\r")) != NULL && p->cycles_count < MAX_CYCLES) {
            int duree = atoi(token);
            if (duree > 0) {
                p->cycles[p->cycles_count].type = is_cpu ? CYCLE_CPU : CYCLE_IO;
                p->cycles[p->cycles_count].duree = duree;
                p->cycles_count++;
            }
            is_cpu = !is_cpu;
        }
        
        sim->nb_processus++;
    }
    fclose(f);
    
    printf("Configuration chargee: %d processus\n", sim->nb_processus);
    for (int i = 0; i < sim->nb_processus; i++) {
        Processus* p = &sim->processus[i];
        printf("  %s (arrivee=%d): ", p->nom, p->arrivee);
        for (int j = 0; j < p->cycles_count; j++) {
            printf("%s%d ", p->cycles[j].type == CYCLE_CPU ? "CPU" : "IO", p->cycles[j].duree);
        }
        printf("\n");
    }
}