#include "library.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>


// Ajout d'un nouveau livre dans le catalogue
tree addBook(tree t, stack *s)
{
    Book b;
    b.borrowed = 0;

    // Saisie et verification de l'ISBN
    printf("Entrer l'ISBN : ");

    if (!readInteger(&b.isbn) || b.isbn <= 0)
    {
        printf("ISBN invalide.\n");
        return t;
    }

    // Verification de l'unicite de l'ISBN
    if (search(t, b.isbn) != NULL)
    {
        printf("Erreur : cet ISBN existe déja.\n");
        return t;
    }

    // Saisie et verification du titre
    printf("Entrer le titre : ");

    if (!readString(b.title, sizeof(b.title)))
    {
        printf("Titre invalide.\n");
        return t;
    }

    // Saisie et verification de l'auteur
    printf("Entrer l'auteur : ");

    if (!readString(b.author, sizeof(b.author)))
    {
        printf("Nom de l'auteur invalide.\n");
        return t;
    }

    // Saisie et verification du nombre d'exemplaires
    printf("Entrer le nombre d'exemplaires : ");

    if (!readInteger(&b.copies) || b.copies < 0)
    {
        printf("Nombre d'exemplaires invalide.\n");
        return t;
    }

    // Insertion du livre
    t = insert(t, b);

    if (search(t, b.isbn) != NULL)
    {
        // Enregistrement de l'operation dans la pile
        Operation op;

        op.type = ADD;
        op.book = b;

        stack newStack = push(*s, op);

        if (newStack == *s)
        {
            // Annulation de l'ajout si l'enregistrement echoue
            t = removeBook(t, b.isbn);
            printf("Ajout annulé : operation non enregistrée.\n");
            return t;
        }

        *s = newStack;

        printf("Livre ajouté avec succés.\n");
    }

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Recherche d'un livre par ISBN
void findBook(tree t)
{
    int isbn;
    int count = 0;

    printf("Entrer l'ISBN du livre recherché : ");

    if (!readInteger(&isbn) || isbn <= 0)
    {
        printf("ISBN invalide.\n");
        return;
    }

    // Recherche avec comptage des noeuds visites
    tree result = searchWithCount(t, isbn, &count);

    if (result == NULL)
    {
        printf("Livre introuvable.\n");
    }
    else
    {
        printf("\nLivre trouvé !\n");
        displayBook(result->info);
    }

    // Affichage des performances de la recherche
    printf("Nombre de noeuds visités : %d\n", count);
}

// --------------------------------------------------------------------------------------------------------------

// Suppression d'un livre du catalogue
tree deleteBook(tree t, stack *s)
{
    int isbn;

    printf("Entrer l'ISBN du livre a supprimer : ");

    // Verification de la saisie
    if (!readInteger(&isbn) || isbn <= 0)
    {
        printf("ISBN invalide.\n");
        return t;
    }

    // Recherche du livre
    tree result = search(t, isbn);

    if (result == NULL)
    {
        printf("Livre introuvable.\n");
        return t;
    }

    // Verification des exemplaires empruntes
    if (result->info.borrowed > 0)
    {
        printf("Suppression impossible : des exemplaires sont empruntés.\n");
        return t;
    }

    // Enregistrement de l'operation dans la pile
    Operation op;

    op.type = DELETE;
    op.book = result->info;

    stack newStack = push(*s, op);

    // Verification de l'empilement
    if (newStack == *s)
    {
        printf("Suppression annulée : operation non enregistrée.\n");
        return t;
    }

    // Mise a jour du sommet de la pile
    *s = newStack;

    // Suppression du livre
    t = removeBook(t, isbn);

    printf("Livre supprimé avec succés.\n");

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Emprunt d'un livre
void borrowBook(tree t, stack *s)
{
    int isbn;

    printf("Entrer l'ISBN du livre a emprunter : ");

    // Verification de la saisie
    if (!readInteger(&isbn) || isbn <= 0)
    {
        printf("ISBN invalide.\n");
        return;
    }

    // Recherche du livre
    tree result = search(t, isbn);

    if (result == NULL)
    {
        printf("Livre introuvable.\n");
        return;
    }

    // Verification de la disponibilite du livre
    if (result->info.copies == 0)
    {
        printf("Aucun exemplaire disponible.\n");
        return;
    }

    // Enregistrement de l'operation dans la pile
    Operation op;

    op.type = BORROW;
    op.book = result->info;

    stack newStack = push(*s, op);

    // Verification de l'empilement
    if (newStack == *s)
    {
        printf("Emprunt annulé : operation non enregistrée.\n");
        return;
    }

    // Mise a jour du sommet de la pile
    *s = newStack;

    // Mise a jour des exemplaires
    result->info.copies--;
    result->info.borrowed++;

    printf("Livre emprunté avec succés.\n");
}

// --------------------------------------------------------------------------------------------------------------

// Restitution d'un livre
void returnBook(tree t, stack *s)
{
    int isbn;

    printf("Entrer l'ISBN du livre a restituer : ");

    // Verification de la saisie
    if (!readInteger(&isbn) || isbn <= 0)
    {
        printf("ISBN invalide.\n");
        return;
    }

    // Recherche du livre
    tree result = search(t, isbn);

    if (result == NULL)
    {
        printf("Livre introuvable.\n");
        return;
    }

    // Verification des exemplaires empruntes
    if (result->info.borrowed == 0)
    {
        printf("Aucun exemplaire emprunté.\n");
        return;
    }

    // Enregistrement de l'operation dans la pile
    Operation op;

    op.type = RETURN;
    op.book = result->info;

    stack newStack = push(*s, op);

    // Verification de l'empilement
    if (newStack == *s)
    {
        printf("Restitution annulée : operation non enregistrée.\n");
        return;
    }

    // Mise a jour du sommet de la pile
    *s = newStack;

    // Mise a jour des exemplaires
    result->info.copies++;
    result->info.borrowed--;

    printf("Livre restitué avec succés.\n");
}

// --------------------------------------------------------------------------------------------------------------

// Affichage du catalogue dans l'ordre croissant des ISBN
void displayCatalog(tree t)
{
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    printf("\n========== CATALOGUE ==========\n\n");

    inorder(t);
}

// --------------------------------------------------------------------------------------------------------------

// Affichage des statistiques du catalogue
void displayStatistics(tree t)
{
    // Verification si le catalogue est vide
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    // Calcul des statistiques
    Book min = minimum(t);
    Book max = maximum(t);

    int available = totalCopies(t);
    int borrowed = totalBorrowed(t);

    // Affichage des statistiques generales
    printf("\n========== STATISTIQUES ==========\n");

    printf("Nombre de livres : %d\n", nodeCount(t));
    printf("Hauteur de l'arbre : %d\n", height(t));

    // Diagnostic de l'equilibre de l'arbre
    if (isBalanced(t))
        printf("Etat de l'arbre : Equilibré\n");
    else
        printf("Etat de l'arbre : Desequilibré\n");

    // Affichage des statistiques des exemplaires
    printf("\n--- Gestion des exemplaires ---\n");
    printf("Exemplaires disponibles : %d\n", available);
    printf("Exemplaires empruntes : %d\n", borrowed);
    printf("Nombre total d'exemplaires : %d\n",
           available + borrowed);

    // Affichage du minimum et du maximum
    printf("\n--- Informations sur les ISBN ---\n");
    printf("ISBN minimum : %d\n", min.isbn);
    printf("Titre : %s\n", min.title);

    printf("\nISBN maximum : %d\n", max.isbn);
    printf("Titre : %s\n", max.title);

    printf("==================================\n");
}

// --------------------------------------------------------------------------------------------------------------

// Affichage du menu principal
void displayMenu()
{
    printf("\n========================================\n");
    printf("             SMART LIBRARY\n");
    printf("        Gestion de la bibliotheque\n");
    printf("========================================\n");

    printf("1. Ajouter un livre\n");
    printf("2. Rechercher un livre\n");
    printf("3. Rechercher des livres par auteur\n");
    printf("4. Rechercher par intervalle d'ISBN\n");
    printf("5. Supprimer un livre\n");
    printf("6. Emprunter un livre\n");
    printf("7. Afficher le catalogue\n");
    printf("8. Afficher l'arbre par niveaux\n");
    printf("9. Afficher les statistiques\n");
    printf("10. Restituer un livre\n");
    printf("11. Visualiser la structure de l'arbre\n");
    printf("12. Optimiser l'arbre (Reequilibrage)\n");
    printf("13. Analyser les performances de recherche\n");
    printf("14. Annuler la derniere operation\n");
    printf("15. Afficher le tableau de bord\n");
    printf("16. Recherche avancée\n");

    printf("\n0. Quitter\n");

    printf("========================================\n");
    printf("Entrer votre choix : ");
}

// --------------------------------------------------------------------------------------------------------------

// Simulation de la gestion de la bibliotheque
void simulateLibrary()
{
    // Chargement du catalogue au demarrage
    tree t = loadCatalog();

    // Creation de la pile des operations
    stack s = createStack();

    int choice = -1;

    do
    {
        // Affichage du menu
        displayMenu();

        // Verification de la saisie
        if (!readInteger(&choice))
        {
            // Arret en cas de fin de saisie ou d'erreur
            if (feof(stdin) || ferror(stdin))
                break;

            printf("Choix invalide. Veuillez réessayer.\n");

            choice = -1;
            continue;
        }

        // Execution de l'operation choisie
        switch (choice)
        {
            case 1:
                t = addBook(t, &s);
                break;

            case 2:
                findBook(t);
                break;

            case 3:
                findBooksByAuthor(t);
                break;

            case 4:
                findBooksByRange(t);
                break;

            case 5:
                 t = deleteBook(t, &s);
                break;

            case 6:
                borrowBook(t, &s);
                break;

            case 7:
                displayCatalog(t);
                break;

            case 8:
                printf("\n=== Arbre par niveaux ===\n");
                breadthFirst(t);
                break;

            case 9:
                displayStatistics(t);
                break;

            case 10:
                returnBook(t, &s);
                break;

            case 11:
                visualizeCatalog(t);
                break;

            case 12:
                t = optimizeCatalog(t);
                break;

            case 13:
                t = analyzePerformance(t);
                break;

            case 14:
                t = undoOperation(t, &s);
                break;

            case 15:
                displayDashboard(t);
                break;

            case 16:
                advancedSearch(t);
                break;

            case 0:
                printf("\nFermeture de SmartLibrary.\n");
                printf("Merci et a bientot !\n");
                break;

            default:
                printf("Choix invalide. Veuillez reessayer.\n");
        }

    } while (choice != 0);

    // Sauvegarde du catalogue avant de quitter
    saveCatalog(t);

    // Liberation de toute la memoire du catalogue
    t = freeTree(t);

    // Liberation de la pile des operations
    s = freeStack(s);
}


// Recherche des livres d'un auteur
void findBooksByAuthor(tree t)
{
    char author[40];

    printf("Entrer le nom de l'auteur : ");

    if (!readString(author, sizeof(author)))
    {
        printf("Nom de l'auteur invalide.\n");
        return;
    }

    // Recherche des livres
    printf("\n=== Resultats de la recherche ===\n");

    int count = searchByAuthor(t, author);

    if (count == 0)
        printf("Aucun livre se trouve pour cet auteur.\n");
    else
        printf("Nombre de livres trouvés : %d\n", count);
}


// --------------------------------------------------------------------------------------------------------------

// Recherche des livres dans un intervalle d'ISBN
void findBooksByRange(tree t)
{
    int a, b;

    // Saisie de la borne minimale
    printf("Entrer l'ISBN minimum : ");

    if (!readInteger(&a) || a <= 0)
    {
        printf("ISBN minimum invalide.\n");
        return;
    }

    // Saisie de la borne maximale
    printf("Entrer l'ISBN maximum : ");

    if (!readInteger(&b) || b <= 0)
    {
        printf("ISBN maximum invalide.\n");
        return;
    }

    // Verification de l'intervalle
    if (a > b)
    {
        printf("Intervalle invalide.\n");
        return;
    }

    // Recherche des livres
    printf("\n=== Résultats de la recherche ===\n");

    int count = searchByRange(t, a, b);

    if (count == 0)
        printf("Aucun livre se trouve dans cet intervalle.\n");
    else
        printf("Nombre de livres trouvés : %d\n", count);
}

// --------------------------------------------------------------------------------------------------------------

// Sauvegarde du catalogue dans un fichier
void saveCatalog(tree t)
{
    // Ouverture du fichier en mode ecriture
    FILE *file = fopen("books.txt", "w");

    // Verification de l'ouverture du fichier
    if (file == NULL)
    {
        printf("Erreur lors de l'ouverture du fichier.\n");
        return;
    }

    // Sauvegarde des livres
    int success = savePreorder(t, file);

    // Fermeture du fichier
    if (fclose(file) != 0)
        success = 0;

    if (success)
        printf("Catalogue sauvegardé avec succés.\n");
    else
        printf("Erreur lors de la sauvegarde.\n");
}

// --------------------------------------------------------------------------------------------------------------

// Chargement du catalogue depuis un fichier
tree loadCatalog()
{
    // Initialisation d'un arbre vide
    tree t = createTree();

    // Ouverture du fichier en mode lecture
    FILE *file = fopen("books.txt", "r");

    // Verification de l'ouverture du fichier
    if (file == NULL)
    {
        printf("Aucun catalogue chargé depuis le fichier.\n");
        return t;
    }

    Book b;

    // Lecture des livres enregistres
    while (fscanf(file, " %d;%59[^;];%39[^;];%d;%d",
                  &b.isbn,
                  b.title,
                  b.author,
                  &b.copies,
                  &b.borrowed) == 5)
    {
        // Verification des informations du livre
        if (b.copies >= 0 && b.borrowed >= 0)
        {
            // Insertion du livre dans l'arbre
            t = insert(t, b);
        }
    }

    // Fermeture du fichier
    fclose(file);

    printf("Catalogue chargé depuis le fichier.\n");
    printf("Nombre de livres chargés : %d\n", nodeCount(t));

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Visualisation de la structure du catalogue
void visualizeCatalog(tree t)
{
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    printf("\n========== STRUCTURE DE L'ARBRE ==========\n\n");

    displayTree(t);

    printf("\n========================================\n");
}

// --------------------------------------------------------------------------------------------------------------

// Lecture securisee d'un entier
int readInteger(int *value)
{
    char input[100];
    char *end;
    long number;

    // Lecture de toute la ligne
    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    // Verification de la longueur de la saisie
    if (strchr(input, '\n') == NULL && !feof(stdin))
    {
        int c;

        while ((c = getchar()) != '\n' && c != EOF);

        return 0;
    }

    // Conversion de la chaine en entier
    errno = 0;
    number = strtol(input, &end, 10);

    // Verification de la conversion
    if (end == input || errno == ERANGE)
        return 0;

    // Ignorer les espaces restants
    while (isspace((unsigned char)*end))
        end++;

    // Verification des caracteres restants
    if (*end != '\0')
        return 0;

    // Verification des limites d'un entier
    if (number < INT_MIN || number > INT_MAX)
        return 0;

    *value = (int)number;

    return 1;
}

// --------------------------------------------------------------------------------------------------------------

// Lecture securisee d'une chaine de caracteres
int readString(char value[], size_t size)
{
    char input[200];

    // Lecture de la saisie
    if (fgets(input, sizeof(input), stdin) == NULL)
        return 0;

    // Verification de la longueur de la saisie
    if (strchr(input, '\n') == NULL && !feof(stdin))
    {
        int c;

        while ((c = getchar()) != '\n' && c != EOF);

        return 0;
    }

    // Suppression du retour a la ligne
    input[strcspn(input, "\n")] = '\0';

    // Verification de la longueur
    if (strlen(input) == 0 || strlen(input) >= size)
        return 0;

    // Verification de la presence d'un point-virgule
    if (strchr(input, ';') != NULL)
        return 0;

    // Verification si la chaine contient uniquement des espaces
    int i = 0;

    while (isspace((unsigned char)input[i]))
        i++;

    if (input[i] == '\0')
        return 0;

    // Copie de la chaine valide
    strcpy(value, input);

    return 1;
}

// --------------------------------------------------------------------------------------------------------------

// Optimisation de la structure du catalogue
tree optimizeCatalog(tree t)
{
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return t;
    }

    // Verification de l'equilibre actuel
    if (isBalanced(t))
    {
        printf("L'arbre est déja equilibré.\n");
        return t;
    }

    // Calcul de la hauteur initiale
    int oldHeight = height(t);

    // Reequilibrage de l'arbre
    t = balanceTree(t);

    // Calcul de la nouvelle hauteur
    int newHeight = height(t);

    // Verification du resultat
    if (!isBalanced(t))
    {
        printf("Le reequilibrage a échoué.\n");
        return t;
    }

    printf("\n========== OPTIMISATION DE L'ARBRE ==========\n");

    printf("Hauteur avant : %d\n", oldHeight);
    printf("Hauteur aprés : %d\n", newHeight);
    printf("Nombre de livres : %d\n", nodeCount(t));

    printf("Arbre reequilibré avec succés.\n");

    printf("==========================================\n");

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Analyse comparative des performances de recherche
tree analyzePerformance(tree t)
{
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return t;
    }

    int isbn;
    int countBefore = 0;
    int countAfter = 0;

    printf("Entrer l'ISBN a rechercher : ");

    if (!readInteger(&isbn) || isbn <= 0)
    {
        printf("ISBN invalide.\n");
        return t;
    }

    // Mesure des performances avant reequilibrage
    int heightBefore = height(t);

    tree result = searchWithCount(t, isbn, &countBefore);

    if (result == NULL)
    {
        printf("Livre introuvable.\n");
        return t;
    }

    // Reequilibrage de l'arbre
    t = balanceTree(t);

    // Mesure des performances apres reequilibrage
    int heightAfter = height(t);

    searchWithCount(t, isbn, &countAfter);

    // Calcul du gain de recherche
    double gain = ((double)(countBefore - countAfter)
                   / countBefore) * 100;

    // Affichage des resultats
    printf("\n========== ANALYSE DES PERFORMANCES ==========\n");

    printf("ISBN recherché : %d\n", isbn);
    printf("Nombre de livres : %d\n", nodeCount(t));

    printf("\n--- Avant reequilibrage ---\n");
    printf("Hauteur de l'arbre : %d\n", heightBefore);
    printf("Noeuds visites : %d\n", countBefore);

    printf("\n--- Apres reequilibrage ---\n");
    printf("Hauteur de l'arbre : %d\n", heightAfter);
    printf("Noeuds visites : %d\n", countAfter);

    printf("\n--- Bilan ---\n");
    printf("Gain de recherche : %.2f%%\n", gain);

    if (gain > 0)
        printf("Recherche ameliorée.\n");
    else if (gain == 0)
        printf("Performance de recherche inchangée.\n");
    else
        printf("Recherche moins efficace pour cet ISBN.\n");

    printf("==============================================\n");

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Annulation de la derniere operation
tree undoOperation(tree t, stack *s)
{
    // Verification si la pile est vide
    if (isEmptyStack(*s))
    {
        printf("Aucune opération a annuler.\n");
        return t;
    }

    // Recuperation de la derniere operation
    Operation op = topStack(*s);

    switch (op.type)
    {
        case ADD:

            // Annulation de l'ajout par suppression du livre
            t = removeBook(t, op.book.isbn);

            printf("Ajout du livre %d annulé avec succés.\n",
                   op.book.isbn);
            break;

        case DELETE:

            // Annulation de la suppression par reinsertion du livre
            t = insert(t, op.book);

            // Verification de la reinsertion
            if (search(t, op.book.isbn) == NULL)
            {
                printf("Echec de la reinsertion du livre.\n");
                return t;
            }

            printf("Suppression du livre %d annulée avec succés.\n",
                   op.book.isbn);
            break;

        case BORROW:
        {
            // Recherche du livre concerne
            tree result = search(t, op.book.isbn);

            if (result == NULL)
            {
                printf("Livre introuvable. Annulation impossible.\n");
                return t;
            }

            // Restauration de l'etat avant l'emprunt
            result->info.copies = op.book.copies;
            result->info.borrowed = op.book.borrowed;

            printf("Emprunt du livre %d annulé avec succés.\n",
                   op.book.isbn);

            break;
        }

        case RETURN:
        {
            // Recherche du livre concerne
            tree result = search(t, op.book.isbn);

            if (result == NULL)
            {
                printf("Livre introuvable. Annulation impossible.\n");
                return t;
            }

            // Restauration de l'etat avant la restitution
            result->info.copies = op.book.copies;
            result->info.borrowed = op.book.borrowed;

            printf("Restitution du livre %d annulée avec succés.\n",
                   op.book.isbn);

            break;
        }

        default:
            printf("Operation non prise en charge.\n");
            return t;
    }

    // Suppression de l'operation de la pile
    *s = pop(*s);

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Affichage d'une barre de progression
void displayProgressBar(double percentage)
{
    int width = 40;

    // Calcul du nombre de cases remplies
    int filled = (int)(percentage * width / 100);

    printf("[");

    for (int i = 0; i < width; i++)
    {
        if (i < filled)
            printf("#");
        else
            printf("-");
    }

    printf("] %.2f%%\n", percentage);
}

// --------------------------------------------------------------------------------------------------------------

// Affichage du tableau de bord intelligent
void displayDashboard(tree t)
{
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    // Calcul des indicateurs generaux
    int titles = nodeCount(t);
    int available = totalCopies(t);
    int borrowed = totalBorrowed(t);
    int total = available + borrowed;

    double availabilityRate = 0;
    double borrowingRate = 0;

    // Calcul des taux
    if (total > 0)
    {
        availabilityRate = (double)available / total * 100;
        borrowingRate = (double)borrowed / total * 100;
    }

    printf("\n=============================================\n");
    printf("     SMART LIBRARY - TABLEAU DE BORD\n");
    printf("=============================================\n");

    // Affichage des indicateurs generaux
    printf("\n--- INDICATEURS GENERAUX ---\n\n");

    printf("Nombre de titres           : %d\n", titles);
    printf("Nombre total d'exemplaires : %d\n", total);
    printf("Exemplaires disponibles    : %d\n", available);
    printf("Exemplaires empruntes      : %d\n", borrowed);

    // Affichage des taux
    printf("\n--- INDICATEURS DE DISPONIBILITE ---\n\n");

    printf("Taux de disponibilite :\n");
    displayProgressBar(availabilityRate);

    printf("\nTaux d'emprunt :\n");
    displayProgressBar(borrowingRate);

    printf("\n=============================================\n");
}

//--------------------------------------------------------------------------------------------------------------------

// Moteur de recherche avance
void advancedSearch(tree t)
{
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    int choice;
    int count = 0;
    char keyword[60];

    printf("\n========== RECHERCHE AVANCEE ==========\n");

    printf("1. Rechercher par titre\n");
    printf("2. Rechercher par auteur\n");
    printf("3. Afficher les livres disponibles\n");
    printf("4. Afficher les livres indisponibles\n");
    printf("0. Retour au menu principal\n");

    printf("Entrer votre choix : ");

    // Verification du choix
    if (!readInteger(&choice))
    {
        printf("Choix invalide.\n");
        return;
    }

    if (choice == 0)
        return;

    if (choice < 1 || choice > 4)
    {
        printf("Choix invalide.\n");
        return;
    }

    // Saisie du mot-cle pour les recherches textuelles
    if (choice == 1 || choice == 2)
    {
        printf("Entrer le mot-clé : ");

        if (!readString(keyword, sizeof(keyword)))
        {
            printf("Mot-clé invalide.\n");
            return;
        }
    }

    printf("\n========== RESULTATS ==========\n\n");

    // Execution de la recherche
    switch (choice)
    {
        case 1:
            count = searchByTitle(t, keyword);
            break;

        case 2:
            count = searchByAuthorPartial(t, keyword);
            break;

        case 3:
            count = searchByAvailability(t, 1);
            break;

        case 4:
            count = searchByAvailability(t, 0);
            break;
    }

    // Affichage du nombre de resultats
    if (count == 0)
        printf("Aucun livre trouvé.\n");
    else
        printf("Nombre de livres trouvés : %d\n", count);

    printf("================================\n");
}








