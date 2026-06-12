#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/wait.h>

// Définition des ressources selon l'énoncé [cite: 9]
#define NP 5  // Nombre de Paniers
#define NC 3  // Nombre de Cabines
#define NB_BAIGNEURS 6 // Nombre total de processus baigneurs pour le test

sem_t *paniers;
sem_t *cabines;

void baigneur(int id) {
    printf("Baigneur %d : Arrive à la piscine.\n", id);

    // --- ÉTAPE 1 : SE DÉSHABILLER ---
    // Scénario 2 : Prendre un panier d'abord 
    sem_wait(paniers); 
    printf("Baigneur %d : A pris un PANIER.\n", id);

    sem_wait(cabines);
    printf("Baigneur %d : Utilise une CABINE pour se changer.\n", id);
    sleep(1); // Simulation du temps pour se changer [cite: 34]
    
    sem_post(cabines); 
    printf("Baigneur %d : A libéré la CABINE.\n", id);

    // --- ÉTAPE 2 : SE BAIGNER ---
    printf("Baigneur %d : Est en train de SE BAIGNER... 🏊\n", id);
    sleep(2); // [cite: 35]

    // --- ÉTAPE 3 : SE RHABILLER ---
    sem_wait(cabines); // Nécessite une cabine [cite: 36]
    printf("Baigneur %d : Utilise une CABINE pour se rhabiller.\n", id);
    sleep(1);
    
    sem_post(cabines);
    printf("Baigneur %d : A libéré la CABINE.\n", id);

    // Rendre le panier à la fin
    sem_post(paniers);
    printf("Baigneur %d : A rendu son PANIER et quitte la piscine.\n", id);
    
    exit(0);
}

int main() {
    // Initialisation des sémaphores nommés pour Linux
    paniers = sem_open("/sem_paniers", O_CREAT, 0644, NP);
    cabines = sem_open("/sem_cabines", O_CREAT, 0644, NC);

    for (int i = 0; i < NB_BAIGNEURS; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            baigneur(i + 1);
        }
    }

    // Attendre la fin de tous les baigneurs
    for (int i = 0; i < NB_BAIGNEURS; i++) {
        wait(NULL);
    }

    // Nettoyage
    sem_close(paniers);
    sem_close(cabines);
    sem_unlink("/sem_paniers");
    sem_unlink("/sem_cabines");

    printf("\nSimulation terminée.\n");
    return 0;
}