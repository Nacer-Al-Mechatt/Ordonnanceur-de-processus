#include "../include/scheduler.h"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <fichier_config>\n", argv[0]);
        printf("Exemple: %s examples/processus.config\n", argv[0]);
        return 1;
    }
    
    Simulateur original;
    lire_configuration(argv[1], &original);
    
    Simulateur sim_fifo, sim_sjf, sim_rr, sim_prio;
    
    copier_simulateur(&sim_fifo, &original);
    copier_simulateur(&sim_sjf, &original);
    copier_simulateur(&sim_rr, &original);
    copier_simulateur(&sim_prio, &original);
    
    printf("\n");
    
    printf("      === SIMULATEUR D'ORDONNANCEMENT DE PROCESSUS ===        \n");
    
    
    simuler(&sim_fifo, policy_fifo, "FIFO");
    simuler(&sim_sjf, policy_sjf, "SJF");
    simuler(&sim_rr, policy_rr, "Round-Robin");
    simuler(&sim_prio, policy_priority, "Priority");
    
    
    printf("              === FIN DE LA SIMULATION ===                     \n");
    
    
    return 0;
}