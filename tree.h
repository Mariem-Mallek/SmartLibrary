#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure d'un livre
typedef struct Book {
    int isbn;
    char title[60];
    char author[40];
    int copies;
    int borrowed;
} Book;

// Structure d'un noeud de l'arbre
typedef struct Node {
    Book info;
    struct Node *left;
    struct Node *right;
} Node;

typedef Node *tree;

// Prototypes des fonctions de l'arbre
tree createTree();
int isEmptyTree(tree t);
tree insert(tree t, Book x);
tree search(tree t, int isbn);
Book minimum(tree t);
Book maximum(tree t);
tree removeBook(tree t, int isbn);

// Calcul de la hauteur et du nombre de noeuds
int height(tree t);
int nodeCount(tree t);

// Liberation de la memoire
tree freeTree(tree t);

// Affichage des informations d'un livre
void displayBook(Book b);

// Parcours de l'arbre
void inorder(tree t);
void preorder(tree t);
void postorder(tree t);

// Parcours en largeur de l'arbre
void breadthFirst(tree t);

// Calcul du nombre d'exemplaires disponibles et empruntes
int totalCopies(tree t);
int totalBorrowed(tree t);

// Recherche des livres par auteur
int searchByAuthor(tree t, char author[]);

// Recherche des livres dans un intervalle d'ISBN
int searchByRange(tree t, int a, int b);

// Sauvegarde des livres par parcours prefixe
int savePreorder(tree t, FILE *file);

// Visualisation de la structure de l'arbre
void displayTree(tree t);

// Verification de l'equilibre de l'arbre
int isBalanced(tree t);

// Reequilibrage de l'arbre
void storeInorder(tree t, tree array[], int *index);
tree buildBalancedTree(tree array[], int start, int end);
tree balanceTree(tree t);

// Recherche avec comptage des noeuds visites
tree searchWithCount(tree t, int isbn, int *count);

// Recherche avancee par titre et par auteur
int searchByTitle(tree t, char keyword[]);
int searchByAuthorPartial(tree t, char keyword[]);

// Recherche des livres selon leur disponibilite
int searchByAvailability(tree t, int available);

#endif
