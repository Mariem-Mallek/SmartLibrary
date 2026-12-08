#include "tree.h"
#include "queue.h"

// Creation d'un arbre vide
tree createTree()
{
    return NULL;
}

// --------------------------------------------------------------------------------------------------------------

// Verification si l'arbre est vide
int isEmptyTree(tree t)
{
    return (t == NULL);
}

// --------------------------------------------------------------------------------------------------------------

// Insertion d'un livre dans l'arbre
tree insert(tree t, Book x)
{
    if (t == NULL)
    {
        t = (tree)malloc(sizeof(Node));

        if (t == NULL)
        {
            printf("Erreur d'allocation de memoire.\n");
            return NULL;
        }

        t->info = x;
        t->left = NULL;
        t->right = NULL;
    }
    else if (x.isbn < t->info.isbn)
    {
        t->left = insert(t->left, x);
    }
    else if (x.isbn > t->info.isbn)
    {
        t->right = insert(t->right, x);
    }
    else
    {
        printf("Erreur : ISBN existe deja.\n");
    }

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Recherche recursive d'un livre par son ISBN
tree search(tree t, int isbn)
{
    if (t == NULL)
        return NULL;

    if (isbn == t->info.isbn)
        return t;

    if (isbn < t->info.isbn)
        return search(t->left, isbn);

    return search(t->right, isbn);
}

// --------------------------------------------------------------------------------------------------------------

// Recherche recursive du livre ayant le plus petit ISBN
Book minimum(tree t)
{
    if (t->left == NULL)
        return t->info;

    return minimum(t->left);
}

// --------------------------------------------------------------------------------------------------------------

// Recherche recursive du livre ayant le plus grand ISBN
Book maximum(tree t)
{
    if (t->right == NULL)
        return t->info;

    return maximum(t->right);
}

// --------------------------------------------------------------------------------------------------------------

/* Suppression recursive d'un livre par son ISBN */
tree removeBook(tree t, int isbn)
{
    // Cas d'un arbre vide ou d'un livre introuvable
    if (t == NULL)
        return NULL;

    // Recherche dans le sous-arbre gauche
    if (isbn < t->info.isbn)
    {
        t->left = removeBook(t->left, isbn);
    }

    // Recherche dans le sous-arbre droit
    else if (isbn > t->info.isbn)
    {
        t->right = removeBook(t->right, isbn);
    }

    // Le livre a ete trouve
    else
    {
        // Cas 1 : le noeud est une feuille
        if (t->left == NULL && t->right == NULL)
        {
            free(t);
            return NULL;
        }

        // Cas 2 : le noeud possede uniquement un enfant droit
        else if (t->left == NULL)
        {
            tree temp = t->right;
            free(t);
            return temp;
        }

        // Cas 2 : le noeud possede uniquement un enfant gauche
        else if (t->right == NULL)
        {
            tree temp = t->left;
            free(t);
            return temp;
        }

        // Cas 3 : le noeud possede deux enfants
        else
        {
            Book min = minimum(t->right);

            t->info = min;

            t->right = removeBook(t->right, min.isbn);
        }
    }

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Affichage des informations d'un livre
void displayBook(Book b)
{
    printf("ISBN : %d\n", b.isbn);
    printf("Titre : %s\n", b.title);
    printf("Auteur : %s\n", b.author);
    printf("Exemplaires disponibles : %d\n", b.copies);
    printf("Exemplaires empruntés : %d\n", b.borrowed);
    printf("Nombre total d'exemplaires : %d\n", b.copies + b.borrowed);
    printf("--------------------------------\n");
}

// --------------------------------------------------------------------------------------------------------------

// Parcours infixe de l'arbre
void inorder(tree t)
{
    if (t != NULL)
    {
        inorder(t->left);
        displayBook(t->info);
        inorder(t->right);
    }
}

// --------------------------------------------------------------------------------------------------------------

// Parcours prefixe de l'arbre
void preorder(tree t)
{
    if (t != NULL)
    {
        displayBook(t->info);
        preorder(t->left);
        preorder(t->right);
    }
}

// --------------------------------------------------------------------------------------------------------------

// Parcours postfixe de l'arbre
void postorder(tree t)
{
    if (t != NULL)
    {
        postorder(t->left);
        postorder(t->right);
        displayBook(t->info);
    }
}

// --------------------------------------------------------------------------------------------------------------

// Calcul recursif de la hauteur de l'arbre
int height(tree t)
{
    if (t == NULL)
        return -1;

    int hLeft = height(t->left);
    int hRight = height(t->right);

    if (hLeft > hRight)
        return 1 + hLeft;
    else
        return 1 + hRight;
}

// --------------------------------------------------------------------------------------------------------------

// Calcul recursif du nombre de noeuds
int nodeCount(tree t)
{
    if (t == NULL)
        return 0;

    return 1 + nodeCount(t->left) + nodeCount(t->right);
}

// --------------------------------------------------------------------------------------------------------------

// Liberation recursive de la memoire de l'arbre
tree freeTree(tree t)
{
    if (t != NULL)
    {
        freeTree(t->left);
        freeTree(t->right);
        free(t);
    }

    return NULL;
}

// --------------------------------------------------------------------------------------------------------------

// Parcours en largeur de l'arbre
void breadthFirst(tree t)
{
    // Verification si l'arbre est vide
    if (isEmptyTree(t))
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    // Creation de la file et ajout de la racine
    queue q = createQueue();
    q = enqueue(q, t);

    int level = 0;
    int currentCount = 1;
    int nextCount = 0;

    while (!isEmptyQueue(q))
    {
        printf("Niveau %d : ", level);

        // Parcours des noeuds du niveau actuel
        for (int i = 0; i < currentCount; i++)
        {
            tree current = frontQueue(q);
            q = dequeue(q);

            printf("%d ", current->info.isbn);

            // Ajout de l'enfant gauche
            if (current->left != NULL)
            {
                q = enqueue(q, current->left);
                nextCount++;
            }

            // Ajout de l'enfant droit
            if (current->right != NULL)
            {
                q = enqueue(q, current->right);
                nextCount++;
            }
        }

        // Passage au niveau suivant
        printf("\n");

        currentCount = nextCount;
        nextCount = 0;
        level++;
    }
}

// --------------------------------------------------------------------------------------------------------------

// Calcul recursif du nombre d'exemplaires disponibles
int totalCopies(tree t)
{
    if (t == NULL)
        return 0;

    return t->info.copies
           + totalCopies(t->left)
           + totalCopies(t->right);
}

// --------------------------------------------------------------------------------------------------------------

// Calcul recursif du nombre d'exemplaires empruntes
int totalBorrowed(tree t)
{
    if (t == NULL)
        return 0;

    return t->info.borrowed
           + totalBorrowed(t->left)
           + totalBorrowed(t->right);
}

// --------------------------------------------------------------------------------------------------------------

// Recherche recursive des livres par auteur
int searchByAuthor(tree t, char author[])
{
    if (t == NULL)
        return 0;

    int count = 0;

    // Recherche dans le sous-arbre gauche
    count = searchByAuthor(t->left, author);

    // Verification de l'auteur du livre actuel
    if (strcmp(t->info.author, author) == 0)
    {
        displayBook(t->info);
        count++;
    }

    // Recherche dans le sous-arbre droit
    count = count + searchByAuthor(t->right, author);

    return count;
}

// --------------------------------------------------------------------------------------------------------------

// Recherche recursive dans un intervalle d'ISBN
int searchByRange(tree t, int a, int b)
{
    if (t == NULL)
        return 0;

    int count = 0;

    // Recherche dans le sous-arbre gauche
    if (t->info.isbn > a)
    {
        count = searchByRange(t->left, a, b);
    }

    // Verification si l'ISBN appartient a l'intervalle
    if (t->info.isbn >= a && t->info.isbn <= b)
    {
        displayBook(t->info);
        count++;
    }

    // Recherche dans le sous-arbre droit
    if (t->info.isbn < b)
    {
        count = count + searchByRange(t->right, a, b);
    }

    return count;
}

// --------------------------------------------------------------------------------------------------------------

// Sauvegarde recursive des livres par parcours prefixe
int savePreorder(tree t, FILE *file)
{
    if (t == NULL)
        return 1;

    // Enregistrement du livre actuel
    if (fprintf(file, "%d;%s;%s;%d;%d\n",
                t->info.isbn,
                t->info.title,
                t->info.author,
                t->info.copies,
                t->info.borrowed) < 0)
    {
        return 0;
    }

    // Sauvegarde du sous-arbre gauche
    if (!savePreorder(t->left, file))
        return 0;

    // Sauvegarde du sous-arbre droit
    if (!savePreorder(t->right, file))
        return 0;

    return 1;
}

// --------------------------------------------------------------------------------------------------------------

#define MAX_ROWS 20
#define MAX_COLS 160

// Insertion d'un ISBN dans la matrice
void placeISBN(char matrix[MAX_ROWS][MAX_COLS],
               int row, int col, int isbn)
{
    char value[20];

    sprintf(value, "%d", isbn);

    int start = col - strlen(value) / 2;

    for (int i = 0; value[i] != '\0'; i++)
    {
        int pos = start + i;

        if (pos >= 0 && pos < MAX_COLS - 1)
            matrix[row][pos] = value[i];
    }
}

// --------------------------------------------------------------------------------------------------------------

// Positionnement recursif des noeuds et des branches
void drawTree(tree t, char matrix[MAX_ROWS][MAX_COLS],
              int row, int col, int gap)
{
    if (t == NULL || row >= MAX_ROWS - 1)
        return;

    // Positionnement du noeud actuel
    placeISBN(matrix, row, col, t->info.isbn);

    // Positionnement du fils gauche
    if (t->left != NULL)
    {
        matrix[row + 1][col - gap / 2] = '/';

        drawTree(t->left, matrix,
                 row + 2, col - gap, gap / 2);
    }

    // Positionnement du fils droit
    if (t->right != NULL)
    {
        matrix[row + 1][col + gap / 2] = '\\';

        drawTree(t->right, matrix,
                 row + 2, col + gap, gap / 2);
    }
}


// --------------------------------------------------------------------------------------------------------------

// Affichage vertical de l'arbre
void displayTree(tree t)
{
    if (t == NULL)
    {
        printf("Le catalogue est vide.\n");
        return;
    }

    int h = height(t);

    // Verification de la taille de l'arbre
    if (h > 4)
    {
        printf("Arbre trop profond pour cet affichage.\n");
        return;
    }

    char matrix[MAX_ROWS][MAX_COLS];

    // Initialisation de la matrice avec des espaces
    for (int i = 0; i < MAX_ROWS; i++)
    {
        for (int j = 0; j < MAX_COLS - 1; j++)
            matrix[i][j] = ' ';

        matrix[i][MAX_COLS - 1] = '\0';
    }

    // Calcul de l'espacement initial
    int gap = 4;

    for (int i = 1; i < h; i++)
        gap = gap * 2;

    // Construction de l'arbre dans la matrice
    drawTree(t, matrix, 0, 70, gap);

    // Affichage de la matrice
    for (int i = 0; i <= 2 * h; i++)
    {
        int j = MAX_COLS - 2;

        while (j >= 0 && matrix[i][j] == ' ')
        {
            matrix[i][j] = '\0';
            j--;
        }

        printf("%s\n", matrix[i]);
    }
}

// --------------------------------------------------------------------------------------------------------------

// Verification recursive de l'equilibre de l'arbre
int isBalanced(tree t)
{
    if (t == NULL)
        return 1;

    // Calcul de la hauteur des deux sous-arbres
    int hLeft = height(t->left);
    int hRight = height(t->right);

    // Verification de l'equilibre du noeud actuel
    if (abs(hLeft - hRight) > 1)
        return 0;

    // Verification recursive des deux sous-arbres
    return isBalanced(t->left) && isBalanced(t->right);
}

// --------------------------------------------------------------------------------------------------------------

// Stockage des noeuds dans un tableau par parcours infixe
void storeInorder(tree t, tree array[], int *index)
{
    if (t == NULL)
        return;

    // Parcours du sous-arbre gauche
    storeInorder(t->left, array, index);

    // Stockage du noeud actuel
    array[*index] = t;
    (*index)++;

    // Parcours du sous-arbre droit
    storeInorder(t->right, array, index);
}

// --------------------------------------------------------------------------------------------------------------

// Construction recursive d'un arbre equilibre
tree buildBalancedTree(tree array[], int start, int end)
{
    // Cas d'arret
    if (start > end)
        return NULL;

    // Calcul de la position du milieu
    int mid = start + (end - start) / 2;

    // Selection du noeud du milieu comme racine
    tree root = array[mid];

    // Construction du sous-arbre gauche
    root->left = buildBalancedTree(array, start, mid - 1);

    // Construction du sous-arbre droit
    root->right = buildBalancedTree(array, mid + 1, end);

    return root;
}

// --------------------------------------------------------------------------------------------------------------

// Reequilibrage de l'arbre
tree balanceTree(tree t)
{
    if (t == NULL)
        return NULL;

    // Calcul du nombre de noeuds
    int n = nodeCount(t);

    // Allocation dynamique du tableau
    tree *array = malloc(n * sizeof(tree));

    if (array == NULL)
    {
        printf("Erreur d'allocation de memoire.\n");
        return t;
    }

    // Stockage des noeuds dans l'ordre croissant
    int index = 0;
    storeInorder(t, array, &index);

    // Reconstruction de l'arbre equilibre
    t = buildBalancedTree(array, 0, n - 1);

    // Liberation du tableau
    free(array);

    return t;
}

// --------------------------------------------------------------------------------------------------------------

// Recherche avec comptage des noeuds visites
tree searchWithCount(tree t, int isbn, int *count)
{
    if (t == NULL)
        return NULL;

    // Comptage du noeud visite
    (*count)++;

    // Verification de l'ISBN
    if (isbn == t->info.isbn)
        return t;

    // Recherche dans le sous-arbre gauche
    if (isbn < t->info.isbn)
        return searchWithCount(t->left, isbn, count);

    // Recherche dans le sous-arbre droit
    return searchWithCount(t->right, isbn, count);
}

// --------------------------------------------------------------------------------------------------------------

// Recherche recursive des livres par mot-cle dans le titre
int searchByTitle(tree t, char keyword[])
{
    if (t == NULL)
        return 0;

    int count = 0;

    // Recherche dans le sous-arbre gauche
    count = searchByTitle(t->left, keyword);

    // Verification du titre
    if (strstr(t->info.title, keyword) != NULL)
    {
        displayBook(t->info);
        count++;
    }

    // Recherche dans le sous-arbre droit
    count = count + searchByTitle(t->right, keyword);

    return count;
}

//------------------------------------------------------------------------------------------------------------------

// Recherche recursive des livres par mot-cle dans le nom de l'auteur
int searchByAuthorPartial(tree t, char keyword[])
{
    if (t == NULL)
        return 0;

    int count = 0;

    // Recherche dans le sous-arbre gauche
    count = searchByAuthorPartial(t->left, keyword);

    // Verification du nom de l'auteur
    if (strstr(t->info.author, keyword) != NULL)
    {
        displayBook(t->info);
        count++;
    }

    // Recherche dans le sous-arbre droit
    count = count + searchByAuthorPartial(t->right, keyword);

    return count;
}

//------------------------------------------------------------------------------------------------------------------

// Recherche recursive selon la disponibilite des livres
int searchByAvailability(tree t, int available)
{
    if (t == NULL)
        return 0;

    int count = 0;

    // Recherche dans le sous-arbre gauche
    count = searchByAvailability(t->left, available);

    // Verification de la disponibilite du livre
    if ((available == 1 && t->info.copies > 0) ||
        (available == 0 && t->info.copies == 0))
    {
        displayBook(t->info);
        count++;
    }

    // Recherche dans le sous-arbre droit
    count = count + searchByAvailability(t->right, available);

    return count;
}




