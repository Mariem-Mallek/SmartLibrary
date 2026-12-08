
#include "stack.h"

// Creation d'une pile vide
stack createStack(void)
{
    return NULL;
}

// Verification si la pile est vide
int isEmptyStack(stack s)
{
    return (s == NULL);
}

// Ajout d'une operation au sommet de la pile
stack push(stack s, Operation x)
{
    stack newNode = malloc(sizeof(StackNode));

    if (newNode == NULL)
    {
        printf("Erreur d'allocation de memoire.\n");
        return s;
    }

    newNode->info = x;
    newNode->next = s;

    return newNode;
}

// Suppression de l'operation au sommet de la pile
stack pop(stack s)
{
    if (isEmptyStack(s))
        return s;

    stack temp = s;

    s = s->next;

    free(temp);

    return s;
}

// Consultation de l'operation au sommet de la pile
Operation topStack(stack s)
{
    return s->info;
}

// Liberation de la memoire de la pile
stack freeStack(stack s)
{
    while (!isEmptyStack(s))
    {
        s = pop(s);
    }

    return NULL;
}

