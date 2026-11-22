#ifndef FORET_ESPECES_H
#define FORET_ESPECES_H

#include "foret.h"

typedef struct s_espece {
    char nom[20];
    double prolongement;
    double lateral_min;
    double lateral_max;
    double limite;
    double derive;
    double echelle;
} t_espece;

#define NB_ESPECES 5

t_espece *getSpecies(int i);
t_espece *findSpecies(char *nom);
float clampSpeciesDirection(float dir, double limite);
void growBudSpecies(t_arbre_foret *a, t_rameau *b, int n, double lumiere, t_espece *e);
void growSeasonSpecies(t_foret *f, t_arbre_foret *a, t_espece *e);
void growForestSeasonSpecies(t_foret *f, t_espece *e);
void simulateForestSpecies(t_foret *f, int S, t_espece *e);

#endif