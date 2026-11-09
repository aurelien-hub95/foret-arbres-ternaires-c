/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"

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

float computeXMin(t_rameau *r)
{
    float xmin= r->x;
    for (int i = 0; i < r->nb_fils; i++){
        float mbis = computeXMin(r->p_fils[i]);
        if(mbis < xmin){
            xmin = mbis;
        }
    }
    return xmin;
}
float computeXMax(t_rameau *r)
{
    float xmax = r->x;
    for (int i = 0; i < r->nb_fils; i++){
        float mter = computeXMax(r->p_fils[i]);
        if (mter > xmax){
            xmax = mter;
        }
    }
    return xmax;
}