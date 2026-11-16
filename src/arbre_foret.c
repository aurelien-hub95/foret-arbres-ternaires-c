/* arbre_foret.c : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#include "arbre_foret.h"
#include <stddef.h>
#include <stddef.h>
#include <stdlib.h>
#include "alea.h"

float clampDirection(float);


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

void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere)
{
    b->p_fils = malloc(n * sizeof(t_rameau *));
    if (b->p_fils == NULL)
        return;

    for (int i = 0; i < n; i++)
    {
        float dir;
        if (i == 0)
        {
            dir = b->dir + randomBetween(-10, 10);
        }
        else
        {
            int cote = randomInt(2);
            float angle = randomBetween(30, 60);
            if (cote == 0)
                dir = b->dir - angle;
            else
                dir = b->dir + angle;
        }
        dir = clampDirection(dir);

        float u = randomBetween(0.7, 1.3);
        float longueur = (0.5 + 0.5 * lumiere) * u;

        t_rameau *fils = growBranch(&a->step.arbre, b, a->step.saison, dir, longueur);
        b->p_fils[i] = fils;

        // mise à jour des mesures avec le nouveau rameau
        if (fils->gen > a->hauteur)
            a->hauteur = fils->gen;
        if (fils->y > a->cime)
            a->cime = fils->y;
        if (fils->x < a->xmin)
            a->xmin = fils->x;
        if (fils->x > a->xmax)
            a->xmax = fils->x;
    }
    b->nb_fils = n;

    // le bourgeon b devient du bois, il est remplacé par n nouveaux bourgeons
    a->nb_bourgeons += n - 1;
}
