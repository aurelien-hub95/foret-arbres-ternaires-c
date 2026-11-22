/* arbre_foret.h : partie 2, étapes 1 et 3 — l'arbre de la forêt, ses mesures et sa pousse à la lumière (fichier fourni vide, à compléter) */

#ifndef FORET_ARBRE_FORET_H
#define FORET_ARBRE_FORET_H
#include "croissance_step.h"

typedef struct s_arbre_foret {
    t_arbre_step step;    // l'arbre, sa file de bourgeons et sa saison (partie 1, étape 3)
    int id;               // numéro de l'arbre dans la forêt
    int hauteur;          // génération maximale de ses rameaux
    float cime;           // altitude maximale des extrémités de ses rameaux
    float xmin, xmax;     // positions x minimale et maximale des extrémités de ses rameaux
    int nb_bourgeons;     // nombre de bourgeons (le nombre d'éléments de la file)
    int tronque;          // 1 si l'arbre a atteint P_max rameaux : il ne pousse plus
} t_arbre_foret;

int countBranches(t_rameau *r);
int computeHeight(t_rameau *r);
float computeTop(t_rameau *r);
// float computeXMin(t_rameau *r);
// float computeXMax(t_rameau *r);
void computeExtension(t_rameau *r, float *p_xmin, float *p_xmax);
int countBuds(t_rameau *r);         
void freeBranches(t_rameau *r);

t_arbre_foret createForestTree(int id, float x, float y, int seed);
void freeForestTree(t_arbre_foret *a);

void growBudInLight(t_arbre_foret *a, t_rameau *b, int n, double lumiere);
void growSeason(t_arbre_foret *a, double lumiere);


#endif //FORET_ARBRE_FORET_H
