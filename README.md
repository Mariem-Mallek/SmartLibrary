# SmartLibrary

Application de gestion d'une bibliothèque en langage C, basée sur
un arbre binaire de recherche (ABR).

Projet académique d'algorithmique et structures de données réalisé
dans le cadre du Master 1 AIDA à l'Université Paris Dauphine – PSL,
campus de Tunis.

## Objectifs

- Appliquer les concepts d'algorithmique et de structures de données.
- Optimiser la gestion et la recherche des livres.
- Assurer la persistance des données.
- Proposer des fonctionnalités avancées au-delà du cahier des charges.

## Structures de données

| Structure | Utilisation |
|---|---|
| Arbre binaire de recherche (ABR) | Organisation du catalogue par ISBN |
| File FIFO | Parcours en largeur de l'arbre |
| Pile LIFO | Annulation des dernières opérations |
| Tableau dynamique | Rééquilibrage de l'ABR |

## Fonctionnalités principales

- Ajout, recherche et suppression des livres.
- Gestion des emprunts et des restitutions.
- Recherche par auteur et par intervalle d'ISBN.
- Affichage du catalogue par ordre croissant d'ISBN.
- Parcours infixe, préfixe, postfixe et en largeur.
- Visualisation verticale de la structure de l'arbre.
- Statistiques du catalogue.
- Sauvegarde et chargement automatique des données.
- Vérification et sécurisation des saisies utilisateur.

## Fonctionnalités bonus

### Optimisation de l'arbre

- Diagnostic de l'équilibre de l'ABR.
- Rééquilibrage par parcours infixe et sélection récursive
  des éléments médians.
- Analyse comparative des performances avant et après optimisation.

### Annulation des opérations (Undo)

Utilisation d'une pile dynamique LIFO permettant d'annuler :

- L'ajout d'un livre.
- La suppression d'un livre.
- L'emprunt d'un livre.
- La restitution d'un livre.

### Tableau de bord

- Indicateurs généraux du catalogue.
- Taux de disponibilité et d'emprunt.
- Représentation graphique par des barres de progression ASCII.

### Moteur de recherche avancé

- Recherche partielle par titre.
- Recherche partielle par auteur.
- Filtrage des livres disponibles et indisponibles.

## Analyse des performances

Un test réalisé sur un ABR dégénéré de 7 livres a permis
d'obtenir les résultats suivants :

| Indicateur | Avant optimisation | Après optimisation |
|---|---:|---:|
| Hauteur de l'arbre | 6 | 2 |
| Nombre de nœuds visités | 7 | 3 |

Réduction du nombre de nœuds visités : **57,14 %**
pour l'ISBN testé.

## Architecture du projet

```text
SmartLibrary/
├── main.c
├── tree.h
├── tree.c
├── queue.h
├── queue.c
├── stack.h
├── stack.c
├── library.h
├── library.c
├── books.txt
├── SmartLibrary.cbp
├── .gitignore
└── README.md
```

| Module | Responsabilité |
|---|---|
| main | Point d'entrée de l'application |
| tree | Gestion et algorithmes de l'ABR |
| queue | Implémentation de la file FIFO |
| stack | Implémentation de la pile LIFO |
| library | Logique métier et interface utilisateur |
| books.txt | Persistance du catalogue |

## Complexité algorithmique

| Algorithme | Complexité temporelle |
|---|---|
| Insertion | O(h + 1) |
| Recherche par ISBN | O(h + 1) |
| Suppression | O(h + 1) |
| Parcours de l'arbre | O(n) |
| Rééquilibrage | O(n) |
| Recherche avancée | O(n) |
| Empilement et dépilement | O(1) |

Avec n le nombre de nœuds et h la hauteur de l'arbre.

## Compilation et exécution

### Avec Code::Blocks

1. Ouvrir le fichier SmartLibrary.cbp.
2. Compiler le projet avec Build.
3. Exécuter le programme avec Build and Run (F9).

### Avec GCC

```bash
gcc -Wall -Wextra -std=c11 -finput-charset=UTF-8 -fexec-charset=UTF-8 main.c tree.c queue.c stack.c library.c -o SmartLibrary.exe
```

Sous Windows :

```bash
SmartLibrary.exe
```

Le programme doit être exécuté depuis le dossier contenant
le fichier books.txt.

## Technologies utilisées

- Langage C
- GCC / MinGW
- Code::Blocks
- Git et GitHub
- Fichiers texte pour la persistance des données

## Limites et perspectives

- Rééquilibrage déclenché manuellement.
- Historique des annulations limité à la session actuelle.
- ISBN représenté par un entier simplifié.
- Recherche textuelle sensible à la casse.
- Visualisation verticale limitée à une hauteur de 4.

## Auteur

**Mariem Mallek**

Master 1 AIDA — Intelligence Artificielle et Aide à la Décision

Université Paris Dauphine – PSL, campus de Tunis

Année universitaire 2026–2027.
