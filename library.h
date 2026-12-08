#ifndef LIBRARY_H_INCLUDED
#define LIBRARY_H_INCLUDED

#include "tree.h"
#include "tree.h"
#include "stack.h"

// Gestion des livres
tree addBook(tree t, stack *s);
void findBook(tree t);
tree deleteBook(tree t, stack *s);

// Affichage du catalogue et des statistiques
void displayCatalog(tree t);
void displayStatistics(tree t);

// Gestion des emprunts et des restitutions
void borrowBook(tree t, stack *s);
void returnBook(tree t, stack *s);

// Affichage du menu principal
void displayMenu();

// Simulation de la gestion de la bibliotheque
void simulateLibrary();

// Fonctionnalites de recherche supplementaires
void findBooksByAuthor(tree t);
void findBooksByRange(tree t);

// Sauvegarde et chargement du catalogue
void saveCatalog(tree t);
tree loadCatalog();

// Visualisation de la structure du catalogue
void visualizeCatalog(tree t);

// Lecture securisee d'un entier
int readInteger(int *value);

// Lecture securisee d'une chaine de caracteres
int readString(char value[], size_t size);

// Optimisation du catalogue
tree optimizeCatalog(tree t);

// Analyse comparative des performances
tree analyzePerformance(tree t);

// Annulation de la derniere operation
tree undoOperation(tree t, stack *s);

void displayProgressBar(double percentage);

// Affichage du tableau de bord
void displayDashboard(tree t);

// Moteur de recherche avance
void advancedSearch(tree t);

#endif
