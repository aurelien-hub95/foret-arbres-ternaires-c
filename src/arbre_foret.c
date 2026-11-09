/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include <stddef.h>


void freeBranches(t_rameau *r)
{
    if (r == NULL)
        return;

    for (int i = 0; i < r->nb_fils; i++)
    {
        freeBranches(r->p_fils[i]);
    }
    free(r->p_fils);
    free(r);
}

