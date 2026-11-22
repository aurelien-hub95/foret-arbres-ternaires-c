/* main_p3_etape3.c : partie 3, étape 3 — l'outil d'analyse, réglé par la ligne de commande (cible CMake p3_etape_3) (fichier fourni vide, à compléter)
   usage : p3_etape_3 fichier colonne [nombre_de_classes [fichier_svg]]
   exemple : p3_etape_3 output/C1_arbres.csv cime 24 output/C1_cime.svg */

#include "statistiques.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Usage : %s fichier.csv colonne [nb_classes] [fichier.svg]\n", argv[0]);
        return 1;
    }

    const char *fichier = argv[1];
    const char *colonne = argv[2];
    int nb_classes = 20;
    const char *svg = "output/histogramme.svg";

    if (argc >= 4)
        nb_classes = atoi(argv[3]);
    if (argc >= 5)
        svg = argv[4];

    int n;
    double *v = readColumn(fichier, colonne, &n);
    if (v == NULL)
        return 1;

    displaySummary(v, n);

    double min, largeur;
    int *effectifs = computeHistogram(v, n, nb_classes, &min, &largeur);
    displayHistogram(effectifs, nb_classes, min, largeur);
    histoToSVG(effectifs, nb_classes, min, largeur, colonne, svg);

    free(effectifs);
    free(v);
    return 0;
}
