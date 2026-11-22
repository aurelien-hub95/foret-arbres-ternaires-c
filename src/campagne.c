/* campagne.c : partie 3, étape 1 — une campagne de simulations : R forêts, mesures écrites dans deux fichiers CSV (fichier fourni vide, à compléter) */

#include "campagne.h"
#include "foret.h"
#include <string.h>
#include <stdio.h>
#include <time.h>


t_campagne createCampaign(void)
{
    t_campagne c;

    c.K = 50;
    c.E = 3;
    c.S = 120;
    c.A = 0.25;
    c.R = 1;
    c.graine = 1;
    c.identique = 0;

    strcpy(c.sortie, "output/campagne");
    
    return c;
}


int runCampaign(t_campagne c)
{
    char nom[LONGUEUR_NOM + 20];
    FILE *f_arbres;
    FILE *f_forets;
    clock_t debut = clock();
    int ok = 1;

    sprintf(nom, "%s_arbres.csv", c.sortie);
    f_arbres = fopen(nom, "wt");
    sprintf(nom, "%s_forets.csv", c.sortie);
    f_forets = fopen(nom, "wt");

    if (f_arbres == NULL || f_forets == NULL)
    {
        ok = 0;
    }
    else
    {
        fprintf(f_arbres, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
                c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, H_MAX, P_MAX);
        fprintf(f_arbres, "foret;arbre;rameaux;hauteur;cime;extension;tronque\n");
        fprintf(f_forets, "# K=%d E=%d A=%.3f S=%d R=%d graine=%d identique=%d HMAX=%d P_max=%d\n",
                c.K, c.E, c.A, c.S, c.R, c.graine, c.identique, H_MAX, P_MAX);
        fprintf(f_forets, "foret;rameaux;cime_moy;extension_moy\n");

        for (int r = 0; r < c.R; r++)
        {
            t_foret f = createForest(c.K, c.E, H_MAX, c.A, P_MAX);
            long total = 0;
            double somme_cime = 0.0;
            double somme_extension = 0.0;

            plantForest(&f, c.graine + r, c.identique);
            simulateForest(&f, c.S);

            for (int k = 0; k < f.K; k++)
            {
                t_arbre_foret *a = &f.arbres[k];
                double extension = a->xmax - a->xmin;

                fprintf(f_arbres, "%d;%d;%d;%d;%.3f;%.3f;%d\n", r, k, a->step.arbre.nb_rameaux,
                        a->hauteur, a->cime, extension, a->tronque);
                total += a->step.arbre.nb_rameaux;
                somme_cime += a->cime;
                somme_extension += extension;
            }
            fprintf(f_forets, "%d;%ld;%.4f;%.4f\n", r, total, somme_cime / f.K, somme_extension / f.K);
            printf("foret %d (graine %d) : %ld rameaux\n", r, c.graine + r, total);

            freeForest(&f);
        }
        printf("duree : %.2f s\n", (double) (clock() - debut) / CLOCKS_PER_SEC);
    }
    if (f_arbres != NULL)
    {
        fclose(f_arbres);
    }
    if (f_forets != NULL)
    {
        fclose(f_forets);
    }

    return ok;
}