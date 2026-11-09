//
// Created by flasque on 14/10/2026.
//

#include "sauver_arbre.h"
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

// étape 4 : sauvegarde de l'arbre a dans le fichier texte nom_fichier
// la sauvegarde doit être effectuée par un PARCOURS EN LARGEUR de l'arbre (file de rameaux, voir queue.h) :
// c'est l'ordre que readTree attend pour relire le fichier
void saveTree(t_arbre a, char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");
    if (!f) return;

    fprintf(f, "%.2f %.2f\n", a.pied->x, a.pied->y);

    t_queue q = createEmptyQueue();
    enqueue(&q, a.pied);

    while (!isEmptyQueue(q)) {
        t_rameau *pere = dequeue(&q);

        for (int i = 0; i < pere->nb_fils; i++) {
            t_rameau *fils = pere->p_fils[i];
            int etat_int = (fils->etat == BOIS) ? 1 : 0;

            fprintf(f, "%d %d %d %.2f %.2f %d %d\n",
                    fils->num,
                    fils->saison,
                    pere->num,
                    fils->dir,
                    fils->longueur,
                    fils->gen,
                    etat_int);

            enqueue(&q, fils);
        }
    }

    fclose(f);
}
