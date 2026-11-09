/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include <stddef.h>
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



int computeHeight(t_rameau *r)
{
    if (r == NULL)
        return -1;

    int max = r->gen;
    for (int i = 0; i < r->nb_fils; i++)
    {
        int h = computeHeight(r->p_fils[i]);
        if (h > max)
            max = h;
    }
    return max;
}

float computeTop(t_rameau *r)
{
    if (r == NULL)
        return 0;

    float max = r->y;
    for (int i = 0; i < r->nb_fils; i++)
    {
        float t = computeTop(r->p_fils[i]);
        if (t > max)
            max = t;
    }
    return max;
}

float computeXMin(t_rameau *r)
{
    float xmin = r->x;                       // candidat : le rameau lui-même

    for (int i = 0; i < r->nb_fils; i++)
    {
        float m = computeXMin(r->p_fils[i]); // minimum du sous-arbre du fils i
        if (m < xmin)
        {
            xmin = m;
        }
    }

    return xmin;
}

float computeXMax(t_rameau *r)
{
    float xmax = r->x;

    for (int i = 0; i < r->nb_fils; i++)
    {
        float m = computeXMax(r->p_fils[i]);
        if (m > xmax)
        {
            xmax = m;
        }
    }

    return xmax;
}