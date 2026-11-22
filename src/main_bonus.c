#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "especes.h"
#include "sauver_foret.h"

#define HMAX 160
#define P_MAX 20000

void runSpecies(t_espece *e, int K, int E, double A, int S, int R, int graine)
{
    double rameaux = 0, cime = 0, extension = 0;
    int tronques = 0;
    char nom[256];

    for (int r = 0; r < R; r++)
    {
        t_foret f = createForest(K, E, HMAX, A, P_MAX);
        plantForest(&f, graine + r, 0);
        simulateForestSpecies(&f, S, e);
        for (int k = 0; k < K; k++)
        {
            rameaux += f.arbres[k].step.arbre.nb_rameaux;
            cime += f.arbres[k].cime;
            extension += f.arbres[k].xmax - f.arbres[k].xmin;
            tronques += f.arbres[k].tronque;
        }
        if (r == 0)
        {
            sprintf(nom, "output/foret_%s.txt", e->nom);
            saveForest(&f, nom);
        }
        freeForest(&f);
    }
    printf("%-9s : %8.1f rameaux par foret, cime moyenne %7.3f, extension moyenne %7.3f, %d arbre(s) tronque(s)\n",
           e->nom, rameaux / R, cime / (R * K), extension / (R * K), tronques);
}

int main(int argc, char *argv[])
{
    int K = 50, E = 3, S = 60, R = 10, graine = 1;
    double A = 0.25;
    t_espece *choix = NULL;
    int valide = 1;
    int code = 0;

    for (int i = 1; i < argc && valide; i++)
    {
        if (strcmp(argv[i], "--K") == 0 && i + 1 < argc)
        {
            K = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--E") == 0 && i + 1 < argc)
        {
            E = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--A") == 0 && i + 1 < argc)
        {
            A = atof(argv[++i]);
        }
        else if (strcmp(argv[i], "--S") == 0 && i + 1 < argc)
        {
            S = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--R") == 0 && i + 1 < argc)
        {
            R = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--graine") == 0 && i + 1 < argc)
        {
            graine = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--espece") == 0 && i + 1 < argc)
        {
            choix = findSpecies(argv[++i]);
            if (choix == NULL)
            {
                printf("Espece inconnue : %s (standard, cypres, cedre, saule ou bonsai)\n", argv[i]);
                valide = 0;
            }
        }
        else
        {
            printf("Parametre inconnu : %s\n", argv[i]);
            valide = 0;
        }
    }
    if (valide==1)
    {
        printf("K = %d, E = %d, A = %.2f, S = %d, R = %d, graine %d\n", K, E, A, S, R, graine);
        if (choix != NULL)
        {
            runSpecies(choix, K, E, A, S, R, graine);
        }
        else
        {
            for (int i = 0; i < NB_ESPECES; i++)
            {
                runSpecies(getSpecies(i), K, E, A, S, R, graine);
            }
        }
    }
    else
    {
        code = 1;
    }

    return code;
}