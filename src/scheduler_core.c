#include "../include/scheduler.h"

void initialiser_simulateur(Simulateur* sim) {
    sim->temps_courant = 0;
    sim->processus_running = -1;
    sim->quantum_restant = QUANTUM;
}

void copier_simulateur(Simulateur* dest, Simulateur* src) {
    dest->nb_processus = src->nb_processus;
    dest->temps_courant = 0;
    dest->processus_running = -1;
    dest->quantum_restant = QUANTUM;
    
    for (int i = 0; i < src->nb_processus; i++) {
        dest->processus[i] = src->processus[i];
        dest->processus[i].etat = ETAT_READY;
        dest->processus[i].cycle_courant = 0;
        dest->processus[i].temps_restant = src->processus[i].cycles[0].duree;
        dest->processus[i].temps_execute = 0;
        dest->processus[i].temps_attente = 0;
        dest->processus[i].temps_reponse = -1;
        dest->processus[i].temps_fin = 0;
        dest->processus[i].premier_CPU = 1;
    }
}

void avancer_temps(Simulateur* sim, int duree) {
    for (int i = 0; i < sim->nb_processus; i++) {
        if (sim->processus[i].etat == ETAT_READY && 
            sim->processus[i].arrivee <= sim->temps_courant) {
            sim->processus[i].temps_attente += duree;
        }
    }
    sim->temps_courant += duree;
}

void gerer_arrivees(Simulateur* sim) {
    for (int i = 0; i < sim->nb_processus; i++) {
        if (sim->processus[i].arrivee == sim->temps_courant && 
            sim->processus[i].cycle_courant == 0 &&
            sim->processus[i].etat == ETAT_READY) {
            printf("[T=%d] %s arrive\n", sim->temps_courant, sim->processus[i].nom);
        }
    }
}

void gerer_IO(Simulateur* sim) {
    for (int i = 0; i < sim->nb_processus; i++) {
        if (sim->processus[i].etat == ETAT_WAIT_IO) {
            sim->processus[i].temps_restant--;
            if (sim->processus[i].temps_restant == 0) {
                sim->processus[i].cycle_courant++;
                if (sim->processus[i].cycle_courant < sim->processus[i].cycles_count) {
                    sim->processus[i].etat = ETAT_READY;
                    sim->processus[i].temps_restant = sim->processus[i].cycles[sim->processus[i].cycle_courant].duree;
                    printf("[T=%d] %s fin IO\n", sim->temps_courant, sim->processus[i].nom);
                }
            }
        }
    }
}

int executer_processus(Simulateur* sim, int idx, int duree) {
    Processus* p = &sim->processus[idx];
    
    if (duree <= 0) {
        printf("[ERREUR] %s: duree=%d invalide!\n", p->nom, duree);
        return 0;
    }
    
    if (p->temps_restant <= 0) {
        printf("[ERREUR] %s: temps_restant=%d invalide!\n", p->nom, p->temps_restant);
        return 0;
    }
    
    if (p->premier_CPU) {
        p->temps_reponse = sim->temps_courant;
        p->premier_CPU = 0;
    }
    
    p->temps_restant -= duree;
    p->temps_execute += duree;
    printf("[T=%d] %s CPU %d", sim->temps_courant, p->nom, duree);
    if (p->temps_restant > 0) {
        printf(" (restant=%d)", p->temps_restant);
    }
    printf("\n");
    
    if (p->temps_restant == 0) {
        p->cycle_courant++;
        if (p->cycle_courant >= p->cycles_count) {
            p->etat = ETAT_TERMINE;
            p->temps_fin = sim->temps_courant + duree;
            printf("[T=%d] %s TERMINE\n", sim->temps_courant + duree, p->nom);
            return 1;  // Processus terminé
        } else if (p->cycles[p->cycle_courant].type == CYCLE_IO) {
            p->etat = ETAT_WAIT_IO;
            p->temps_restant = p->cycles[p->cycle_courant].duree;
            printf("[T=%d] %s IO %d\n", sim->temps_courant + duree, p->nom, p->temps_restant);
            return 0;  // Passage en IO
        } else {
            p->etat = ETAT_READY;
            p->temps_restant = p->cycles[p->cycle_courant].duree;
            return 0;  
        }
    }
    return 0;  // Continue
}

int tous_termines(Simulateur* sim) {
    for (int i = 0; i < sim->nb_processus; i++) {
        if (sim->processus[i].etat != ETAT_TERMINE) {
            return 0;
        }
    }
    return 1;
}

void afficher_statistiques(Simulateur* sim, char* politique) {
    printf("\n=== STATISTIQUES %s ===\n", politique);
    printf("%-10s | %7s | %7s | %6s | %7s\n", 
           "Processus", "Arrivee", "Reponse", "Fin", "Attente");
    printf("------------------------------------------------\n");
    
    float attente_moyenne = 0;
    for (int i = 0; i < sim->nb_processus; i++) {
        Processus* p = &sim->processus[i];
        attente_moyenne += p->temps_attente;
        printf("%-10s | %7d | %7d | %6d | %7d\n", 
               p->nom, p->arrivee, p->temps_reponse, p->temps_fin, p->temps_attente);
    }
    
    printf("\nTemps total: %d\n", sim->temps_courant);
    printf("Temps d'attente moyen: %.2f\n", attente_moyenne / sim->nb_processus);
}

void simuler(Simulateur* sim, void (*policy)(Simulateur*), char* nom_policy) {
    initialiser_simulateur(sim);
    
    printf("\n========== %s ==========\n", nom_policy);
    
    int MAX_TEMPS = 200;      
    int MAX_ITER = 1000;      
    
    int iteration = 0;
    int dernier_temps = 0;
    int compteur_blocage = 0;
    
    while (!tous_termines(sim)) {
        iteration++;
        
        if (iteration > MAX_ITER) {
            printf("\n[ARRET FORCE] Trop d'iterations (%d) pour %s !\n", iteration, nom_policy);
            break;
        }
        
        if (sim->temps_courant > MAX_TEMPS) {
            printf("\n[ARRET FORCE] Temps maximum atteint (%d) pour %s !\n", sim->temps_courant, nom_policy);
            break;
        }
        
        if (sim->temps_courant == dernier_temps) {
            compteur_blocage++;
            if (compteur_blocage > 100) {
                printf("\n[ARRET FORCE] Blocage detecte (temps bloque a %d) pour %s !\n", 
                       sim->temps_courant, nom_policy);
                break;
            }
        } else {
            compteur_blocage = 0;
            dernier_temps = sim->temps_courant;
        }
        
        gerer_arrivees(sim);
        gerer_IO(sim);
        
        if (sim->processus_running == -1) {
            policy(sim);
        }
        
        if (sim->processus_running == -1) {
            int prochain = 999999;
            for (int i = 0; i < sim->nb_processus; i++) {
                if (sim->processus[i].etat == ETAT_WAIT_IO && 
                    sim->processus[i].temps_restant < prochain && 
                    sim->processus[i].temps_restant > 0) {
                    prochain = sim->processus[i].temps_restant;
                } else if (sim->processus[i].arrivee > sim->temps_courant &&
                          sim->processus[i].arrivee - sim->temps_courant < prochain) {
                    prochain = sim->processus[i].arrivee - sim->temps_courant;
                }
            }
            if (prochain < 999999 && prochain > 0) {
                printf("[T=%d] Inactivite %d\n", sim->temps_courant, prochain);
                avancer_temps(sim, prochain);
            }
            continue;
        }
        
        Processus* p = &sim->processus[sim->processus_running];
        
        if (p->temps_restant <= 0) {
            printf("[T=%d] ERREUR: %s a temps_restant=%d! Passage force.\n", 
                   sim->temps_courant, p->nom, p->temps_restant);
            sim->processus_running = -1;
            continue;
        }
        
        int duree = p->temps_restant;
        
        if (strcmp(nom_policy, "Round-Robin") == 0 && duree > sim->quantum_restant) {
            duree = sim->quantum_restant;
        }
        
        if (duree <= 0) {
            printf("[T=%d] ERREUR: duree=%d pour %s! Correction a 1.\n", 
                   sim->temps_courant, duree, p->nom);
            duree = 1;
        }
        
        executer_processus(sim, sim->processus_running, duree);
        avancer_temps(sim, duree);
        
        if (strcmp(nom_policy, "Round-Robin") == 0) {
            sim->quantum_restant -= duree;
        }
        
        if (p->etat != ETAT_RUNNING) {
            sim->processus_running = -1;
            if (strcmp(nom_policy, "Round-Robin") == 0) {
                sim->quantum_restant = QUANTUM;
            }
        }
    }
    
    afficher_statistiques(sim, nom_policy);
}