/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include <stddef.h>

int countBranches(t_rameau *r)
{
    int total = 1;
    for (int i = 0; i < r->nb_fils; i++)
        total += countBranches(r->p_fils[i]);
    return total;
}


int countBuds(t_rameau *r)
{
    if (r->nb_fils == 0)
        return 1;

    int total = 0;
    for (int i = 0; i < r->nb_fils; i++)
        total += countBuds(r->p_fils[i]);
    return total;
}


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


t_arbre_foret createForestTree(int id, float x, float y, int seed)
{
    t_arbre_foret tree;
    tree.id = id;
    tree.step = createTreeStep(x, y, seed);
    tree.hauteur = computeHeight(tree.step.arbre.pied);
    
}