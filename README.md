# La forêt et la lumière

Projet TI301 (Algorithmique et structures de données 2), commun avec le module de probabilités. Il s’agit de simuler en C la pousse de forêts, puis d’analyser les résultats.

**Équipe :** Bardet-Neyrin, Fergani, Mizrahi, Rigault

## Principe

Chaque arbre est une structure d’arbre dont les nœuds sont des rameaux (3 fils au maximum). À chaque saison, les bourgeons peuvent pousser et donner de 1 à 3 rameaux. Dans une forêt, les arbres se font de l’ombre : moins un bourgeon reçoit de lumière, moins il a de chances de pousser et plus ses rameaux sont courts.

## Les trois parties

1. **Un arbre seul** : pousse aléatoire à l’aide d’une file de bourgeons, pousse saison par saison, sauvegarde dans un fichier texte et dessins SVG ou HTML.
2. **Une forêt** : mesures des arbres, grilles d’occupation et de lumière, pousse simultanée.
3. **Analyse** : campagnes de simulations, fichiers CSV, statistiques et histogrammes.

## Compilation et exécution

Prérequis : CLion, ou CMake avec un compilateur C.

Avec **CLion**, ouvrez le dossier du projet, choisissez une cible, puis lancez-la. Le répertoire de travail doit être la racine du projet (`$ProjectFileDir$`), car les programmes lisent dans `data/` et écrivent dans `output/`.

En ligne de commande, depuis la racine :

```bash
cmake -S . -B build
cmake --build build --target etape_1
```

Lancez ensuite l’exécutable produit dans `build/`, en restant à la racine du projet.

## Cibles

| Cibles | Contenu |
| --- | --- |
| `etape_1`, `etape_2`, `etape_4` | Partie 1 (l’étape 3 se teste avec `etape_2`) |
| `p2_etape_1` à `p2_etape_6` | Partie 2 |
| `p3_etape_1` | Campagne de simulations |
| `p3_etape_2` | Histogrammes dans le terminal et en SVG |
| `p3_etape_3` | Analyse d’une colonne d’un fichier CSV |

## Lancer une campagne et l’analyser

```bash
p3_etape_1 --K 50 --E 3 --A 0.25 --S 120 --R 40 --graine 101 --sortie output/C1
p3_etape_3 output/C1_arbres.csv cime 24 output/C1_cime.svg
```

| Paramètre | Rôle | Défaut |
| --- | --- | --- |
| `--K` | Nombre d’arbres par forêt | 50 |
| `--E` | Écartement entre les arbres | 3 |
| `--A` | Lumière retenue par une extrémité de rameau (0 à 1) | 0.25 |
| `--S` | Nombre de saisons | 120 |
| `--R` | Nombre de forêts | 1 |
| `--graine` | Graine de la campagne | 1 |
| `--identique` | Tous les pieds à la même altitude | désactivé |
| `--sortie` | Préfixe des fichiers CSV | `output/campagne` |

Avec la même graine et les mêmes paramètres, les résultats sont identiques.

## Crédits

Sujet conçu par Nicolas Flasque, avec la validation de Federico Zalamea et Brice Juanico pour le module de probabilités.
