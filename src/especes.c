#include <string.h>
#include <stdlib.h>
#include "especes.h"
#include "alea.h"
#include "croissance_lumiere.h"

t_espece ESPECES[NB_ESPECES] = {
    {"standard", 10, 30, 60, 80,  0, 1.0},
    {"cypres",    5,  8, 20, 25,  0, 1.2},
    {"cedre",    10, 45, 70, 80,  0, 0.9},
    {"saule",    10, 30, 60, 80, 12, 0.8},
    {"bonsai",   30, 25, 60, 80,  0, 0.4}
};

t_espece *getSpecies(int i)
{
    t_espece *res = NULL;
    if (i >= 0 && i < NB_ESPECES){
        res = &ESPECES[i];
    }
    return res;
}

t_espece *findSpecies(char *nom)
{
    t_espece *res = NULL;
    for (int i = 0; i < NB_ESPECES && res == NULL; i++){
        if (strcmp(ESPECES[i].nom, nom) == 0){
            res = &ESPECES[i];
        }
    }
    return res;
}

float clampSpeciesDirection(float dir, double limite)
{
    if (dir< -limite){
        dir =(float) -limite;
    }
    else if (dir > limite){
        dir = (float) limite;
    }
    return dir;
}

void growBudSpecies(t_arbre_foret *a, t_rameau *b, int n, double lumiere, t_espece *e)
{
    b->p_fils = malloc(n * sizeof(t_rameau *));
    if (b->p_fils == NULL){
        return;
    }
    for (int i = 0; i < n; i++){
        float dir;
        if (i == 0)
        {
            dir = b->dir + randomBetween(-e->prolongement, e->prolongement);
        }
        else
        {
            int cote = randomInt(2);
            float angle = randomBetween(e->lateral_min, e->lateral_max);
            dir = (cote == 0) ? b->dir - angle : b->dir + angle;
        }
        if (e->derive != 0)
        {
            if (dir > 0){
                dir += (float) e->derive;
            }
            else if (dir < 0)
            {
                dir -= (float) e->derive;
            }
        }
        dir = clampSpeciesDirection(dir, e->limite);
        float u = randomBetween(0.7, 1.3);
        float longueur = (float) ((0.5 + 0.5 * lumiere) * u * e->echelle);

        t_rameau *fils = growBranch(&a->step.arbre, b, a->step.saison, dir, longueur);
        b->p_fils[i] = fils;
        if (fils->gen > a->hauteur)
        {
            a->hauteur = fils->gen;
        }
        if (fils->y > a->cime)
        {
            a->cime = fils->y;
        }
        if (fils->x < a->xmin)
        {
            a->xmin = fils->x;
        }
        if (fils->x > a->xmax)
        {
            a->xmax = fils->x;
        }
    }
    b->nb_fils = n;
    a->nb_bourgeons += n - 1;
}

void growSeasonSpecies(t_foret *f, t_arbre_foret *a, t_espece *e)
{
    a->step.saison++;

    if (!a->tronque)
    {
        t_queue G = createEmptyQueue();

        while (!isEmptyQueue(a->step.bourgeons))
        {
            t_rameau *b = dequeue(&a->step.bourgeons);
            double lumiere = getLight(f, b);

            if (canGrowInLight(lumiere))
            {
                int n = howManyBranchesInLight(lumiere);
                growBudSpecies(a, b, n, lumiere, e);
                for (int i = 0; i < b->nb_fils; i++)
                {
                    addToGrid(f, b->p_fils[i]);
                    enqueue(&G, b->p_fils[i]);
                }
            }
            else
            {
                enqueue(&G, b);
            }
        }
        a->step.bourgeons = G;

        if (a->step.arbre.nb_rameaux >= f->P_max)
        {
            a->tronque = 1;
        }
    }
}

void growForestSeasonSpecies(t_foret *f, t_espece *e)
{
    computeLight(f);
    for (int i = 0; i < f->K; i++)
    {
        growSeasonSpecies(f, &f->arbres[i], e);
    }
    f->saison++;
}

void simulateForestSpecies(t_foret *f, int S, t_espece *e)
{
    for (int s = 0; s < S; s++)
    {
        growForestSeasonSpecies(f, e);
    }
}