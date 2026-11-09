//
// Created by flasque on 14/10/2026.
//

#include <stdlib.h>
#include "croissance_step.h"
#include "croissance.h"

t_arbre_step createTreeStep(float x, float y, int seed) {
    t_arbre_step as;
    as.arbre = createTree(x, y, seed);
    as.bourgeons = createEmptyQueue();
    enqueue(&as.bourgeons, as.arbre.pied);
    as.saison = 0;
    return as;
}

void growTreeStep(t_arbre_step *as) {
    as->saison++;
    t_queue G = createEmptyQueue();

    while (!isEmptyQueue(as->bourgeons)) {
        t_rameau *b = dequeue(&as->bourgeons);

        if (canGrow(95.0f)) {
            int n = howManyBranches(70.0f, 25.0f);
            growBud(&as->arbre, b, n, as->saison);
            for (int i = 0; i < n; i++) {
                enqueue(&G, b->p_fils[i]);
            }
        } else {
            enqueue(&G, b);
        }
    }

    as->bourgeons = G;
}

void clearBuds(t_arbre_step *as) {
    while (!isEmptyQueue(as->bourgeons)) {
        dequeue(&as->bourgeons);
    }
}