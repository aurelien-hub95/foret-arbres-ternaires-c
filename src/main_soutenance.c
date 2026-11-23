/* main_soutenance.c : tests de la soutenance.
   Dans chaque test, les parametres sont des variables en haut du bloc : on les change, on relance,
   et on compare les resultats. Certains tests comparent aussi plusieurs valeurs d'un parametre.
   Il faut que le dossier output/soutenance existe (a la racine du projet). */

#include <stdio.h>
#include <stdlib.h>
#include "arbre.h"
#include "arbres_utils.h"
#include "croissance.h"
#include "croissance_step.h"
#include "sauver_arbre.h"
#include "arbre_foret.h"
#include "foret.h"
#include "sauver_foret.h"
#include "campagne.h"
#include "statistiques.h"
#include "dessin.h"

// simule une foret avec les parametres donnes et affiche une ligne de resultat
void simuler(int K, int E, int HMAX, double A, int P_max, int graine, int identique, int saisons) {
    t_foret f = createForest(K, E, HMAX, A, P_max);
    long total = 0;
    double somme_cime = 0;
    int nb_tronques = 0;

    plantForest(&f, graine, identique);
    simulateForest(&f, saisons);
    for (int k = 0; k < f.K; k++) {
        total += f.arbres[k].step.arbre.nb_rameaux;
        somme_cime += f.arbres[k].cime;
        nb_tronques += f.arbres[k].tronque;
    }
    printf(
        "K=%d E=%d HMAX=%d A=%.2f P_max=%d graine=%d identique=%d S=%d : %ld rameaux, cime moyenne %.2f, %d arbres tronques\n",
        K, E, HMAX, A, P_max, graine, identique, saisons, total, somme_cime / K, nb_tronques);
    freeForest(&f);
}

int main(void) {
    // menu : on tape le numero du test a lancer (1 a 10), un seul test est execute
    setbuf(stdout, NULL);   // affiche le texte tout de suite (utile dans la console CLion)
    int choix;
    printf("Quel test lancer (1 a 10) ? ");
    scanf("%d", &choix);

    /* ---------- PARTIE 1 ---------- */

    // 1 - un arbre en pleine lumiere. Parametres : x, hauteur du pied, graine, nombre de saisons
    if (choix == 1) {
        printf("\n1 - Arbre en pleine lumiere (reference : graine 5, 3 saisons -> 10 rameaux)\n");
        float x = 0;
        float y = 1;
        int graine = 5;
        int saisons = 3;
        double duree = 0.6; // duree d'une saison dans l'animation, en secondes

        t_arbre a = createTree(x, y, graine);
        growTree(&a, saisons);
        printf("graine %d, %d saisons : %d rameaux\n", graine, saisons, a.nb_rameaux);
        drawSvg(a.pied, "output/soutenance/arbre.svg");
        animateSvg(a.pied, "output/soutenance/arbre_animation.svg", duree);
        freeBranches(a.pied);

        printf("-- on change la graine (8 saisons) :\n");
        for (int g = 1; g <= 5; g++) {
            t_arbre b = createTree(x, y, g);
            growTree(&b, 8);
            printf("graine %d : %d rameaux\n", g, b.nb_rameaux);
            freeBranches(b.pied);
        }
        printf("-- on change le nombre de saisons (graine 3) :\n");
        for (int s = 2; s <= 10; s += 2) {
            t_arbre b = createTree(x, y, 3);
            growTree(&b, s);
            printf("%d saisons : %d rameaux\n", s, b.nb_rameaux);
            freeBranches(b.pied);
        }
    }

    // 2 - sauvegarder un arbre dans un fichier, puis le relire. Parametres : graine, saisons, fichier
    if (choix == 2) {
        printf("\n2 - Sauvegarde et relecture\n");
        int graine = 3;
        int saisons = 8;
        char fichier[] = "output/soutenance/arbre.txt";

        t_arbre a = createTree(0, 1, graine);
        growTree(&a, saisons);
        saveTree(a, fichier);
        t_arbre relu = readTree(fichier);
        printf("rameaux : %d avant, %d apres\n", a.nb_rameaux, relu.nb_rameaux);
        printf("cime : %.3f avant, %.3f apres (la sauvegarde arrondit a 2 decimales)\n",
               computeTop(a.pied), computeTop(relu.pied));
        drawSvg(relu.pied, "output/soutenance/arbre_relu.svg");
        freeBranches(a.pied);
        freeBranches(relu.pied);
    }

    // 3 - la pousse saison par saison. Parametres : graine, saisons
    if (choix == 3) {
        printf("\n3 - Pousse saison par saison\n");
        int graine = 3;
        int saisons = 8;

        t_arbre_step a = createTreeStep(0, 1, graine);
        for (int i = 0; i < saisons; i++) {
            growTreeStep(&a);
            printf("saison %d : %d rameaux\n", a.saison, a.arbre.nb_rameaux);
        }
        drawSvg(a.arbre.pied, "output/soutenance/arbre_par_saison.svg");
        clearBuds(&a);
        freeBranches(a.arbre.pied);
    }

    /* ---------- PARTIE 2 ---------- */

    // 4 - les mesures d'un arbre lu dans un fichier. Parametre : le fichier
    if (choix == 4) {
        printf("\n4 - Mesures d'un arbre\n");
        char fichier[] = "data/exemple1.txt"; // essayer aussi data/arbre_petit.txt, arbre_moyen.txt, arbre_grand.txt

        t_arbre a = readTree(fichier);
        float xmin, xmax;
        computeExtension(a.pied, &xmin, &xmax);
        printf("rameaux %d, hauteur %d, cime %.3f, bourgeons %d\n",
               countBranches(a.pied), computeHeight(a.pied), computeTop(a.pied), countBuds(a.pied));
        printf("xmin %.3f, xmax %.3f, extension %.3f\n", xmin, xmax, xmax - xmin);
        freeBranches(a.pied);
    }

    // 5 - un arbre qui pousse avec une lumiere donnee. Parametres : graine, saisons, lumiere
    if (choix == 5) {
        printf("\n5 - Arbre avec une lumiere donnee\n");
        int graine = 1;
        int saisons = 20;
        double lumiere = 0.5;

        t_arbre_foret a = createForestTree(0, 0, 1, graine);
        for (int i = 0; i < saisons; i++) {
            growSeason(&a, lumiere);
        }
        printf("lumiere %.2f : %d rameaux, hauteur %d, cime %.3f, extension %.3f, bourgeons %d\n", lumiere,
               a.step.arbre.nb_rameaux, a.hauteur, a.cime, a.xmax - a.xmin, a.nb_bourgeons);
        drawSvg(a.step.arbre.pied, "output/soutenance/arbre_lumiere.svg");
        freeForestTree(&a);

        printf("-- on change la lumiere (graine %d, %d saisons) :\n", graine, saisons);
        for (int i = 0; i <= 10; i++) {
            t_arbre_foret b = createForestTree(0, 0, 1, graine);
            for (int s = 0; s < saisons; s++) {
                growSeason(&b, i / 10.0);
            }
            printf("lumiere %.1f : %d rameaux, hauteur %d, cime %.3f\n", i / 10.0,
                   b.step.arbre.nb_rameaux, b.hauteur, b.cime);
            freeForestTree(&b);
        }
    }

    // 6 - la grille de lumiere. Parametres : fichier, E (largeur), HMAX (hauteur), A (absorption)
    if (choix == 6) {
        printf("\n6 - Grille de lumiere\n");
        char fichier[] = "data/exemple1.txt";
        int E = 10;
        int HMAX = 8;
        double A = 0.5;

        t_foret f = createForest(1, E, HMAX, A, 20000);
        t_arbre a = readTree(fichier);
        addTreeToGrid(&f, a.pied);
        computeLight(&f);
        printf("occupation (haut vers bas) :\n");
        for (int r = f.HMAX - 1; r >= 0; r--) {
            for (int c = 0; c < f.C; c++) {
                printf("%d ", f.occupation[r][c]);
            }
            printf("\n");
        }
        printf("lumiere (haut vers bas) :\n");
        for (int r = f.HMAX - 1; r >= 0; r--) {
            for (int c = 0; c < f.C; c++) {
                printf("%.3f ", f.lumiere[r][c]);
            }
            printf("\n");
        }
        printf("lumiere a l'extremite du pied : %.5f\n", getLight(&f, a.pied));
        freeBranches(a.pied);
        freeForest(&f);
    }

    // 7 - une foret. Parametres : K, E, HMAX, A, P_max, graine, identique, saisons
    if (choix == 7) {
        printf("\n7 - Foret\n");
        int K = 24;
        int E = 3;
        int HMAX = 160;
        double A = 0.25;
        int P_max = 20000;
        int graine = 1;
        int identique = 0;
        int saisons = 32;

        t_foret f = createForest(K, E, HMAX, A, P_max);
        plantForest(&f, graine, identique);
        simulateForest(&f, saisons);
        for (int k = 0; k < f.K; k++) {
            printf("arbre %d : %d rameaux, hauteur %d, cime %.3f, extension %.3f, tronque %d\n", k,
                   f.arbres[k].step.arbre.nb_rameaux, f.arbres[k].hauteur, f.arbres[k].cime,
                   f.arbres[k].xmax - f.arbres[k].xmin, f.arbres[k].tronque);
        }
        saveForest(&f, "output/soutenance/foret.txt"); // a ouvrir dans le Visualiseur
        freeForest(&f);

        // meme foret, on change UN parametre a la fois (les autres gardent leur valeur ci-dessus)
        printf("-- on change A (absorption) :\n");
        simuler(K, E, HMAX, 0.10, P_max, graine, identique, saisons);
        simuler(K, E, HMAX, 0.25, P_max, graine, identique, saisons);
        simuler(K, E, HMAX, 0.50, P_max, graine, identique, saisons);
        simuler(K, E, HMAX, 0.75, P_max, graine, identique, saisons);
        printf("-- on change E (espacement entre les arbres) :\n");
        simuler(K, 1, HMAX, A, P_max, graine, identique, saisons);
        simuler(K, 3, HMAX, A, P_max, graine, identique, saisons);
        simuler(K, 6, HMAX, A, P_max, graine, identique, saisons);
        printf("-- on change K (nombre d'arbres) :\n");
        simuler(6, E, HMAX, A, P_max, graine, identique, saisons);
        simuler(12, E, HMAX, A, P_max, graine, identique, saisons);
        simuler(24, E, HMAX, A, P_max, graine, identique, saisons);
        printf("-- on change P_max (nombre maximal de rameaux par arbre) :\n");
        simuler(K, E, HMAX, A, 100, graine, identique, saisons);
        simuler(K, E, HMAX, A, 1000, graine, identique, saisons);
        simuler(K, E, HMAX, A, 20000, graine, identique, saisons);
        printf("-- on change HMAX (hauteur de la grille) :\n");
        simuler(K, E, 10, A, P_max, graine, identique, saisons);
        simuler(K, E, 40, A, P_max, graine, identique, saisons);
        simuler(K, E, 160, A, P_max, graine, identique, saisons);
        printf("-- on change la graine :\n");
        simuler(K, E, HMAX, A, P_max, 1, identique, saisons);
        simuler(K, E, HMAX, A, P_max, 2, identique, saisons);
        simuler(K, E, HMAX, A, P_max, 3, identique, saisons);
        printf("-- on change identique (0 : pieds de hauteurs differentes, 1 : pieds identiques) :\n");
        simuler(K, E, HMAX, A, P_max, graine, 0, saisons);
        simuler(K, E, HMAX, A, P_max, graine, 1, saisons);
        printf("-- on change le nombre de saisons :\n");
        simuler(K, E, HMAX, A, P_max, graine, identique, 16);
        simuler(K, E, HMAX, A, P_max, graine, identique, 32);
        simuler(K, E, HMAX, A, P_max, graine, identique, 48);
    }

    /* ---------- PARTIE 3 ---------- */

    // 8 - une campagne. Parametres : K, E, S, A, R (nombre de forets), graine, identique, nom de sortie
    if (choix == 8) {
        printf("\n8 - Campagne\n");
        t_campagne c = createCampaign(); // valeurs par defaut, puis on change celles qu'on veut
        c.K = 24;
        c.E = 3;
        c.S = 32;
        c.A = 0.25;
        c.R = 3;
        c.graine = 1;
        c.identique = 0;
        sprintf(c.sortie, "output/soutenance/campagne");
        runCampaign(c);
    }

    // 9 - histogramme d'une colonne de la campagne. Parametres : colonne, nombre de classes
    //     colonnes de campagne_arbres.csv : rameaux, hauteur, cime, extension, tronque
    if (choix == 9) {
        printf("\n9 - Histogramme d'une colonne de la campagne\n");
        char colonne[] = "cime";
        int nb_classes = 8;

        int n = 0;
        double *v = readColumn("output/soutenance/campagne_arbres.csv", colonne, &n);
        double min, largeur;
        int *effectifs = computeHistogram(v, n, nb_classes, &min, &largeur);
        displaySummary(v, n);
        displayHistogram(effectifs, nb_classes, min, largeur);
        histoToSVG(effectifs, nb_classes, min, largeur, colonne, "output/soutenance/histo_campagne.svg");
        free(effectifs);
        free(v);
    }

    // 10 - le meme calcul sur le fichier de test fourni. Parametres : fichier, colonne, nombre de classes
    if (choix == 10) {
        printf("\n10 - Histogramme du fichier de test\n");
        char fichier[] = "data/test_analyse.csv";
        char colonne[] = "valeur";
        int nb_classes = 3;

        int n = 0;
        double *v = readColumn(fichier, colonne, &n);
        double min, largeur;
        int *effectifs = computeHistogram(v, n, nb_classes, &min, &largeur);
        displaySummary(v, n);
        displayHistogram(effectifs, nb_classes, min, largeur);
        histoToSVG(effectifs, nb_classes, min, largeur, colonne, "output/soutenance/histogramme.svg");
        free(effectifs);
        free(v);
    }

    return 0;
}