#include "queue.h"

// Creation d'une file vide
queue createQueue()
{
    queue q;

    q.front = NULL;
    q.rear = NULL;

    return q;
}

// Verification si la file est vide
int isEmptyQueue(queue q)
{
    return (q.front == NULL);
}

// Ajout d'un noeud a la fin de la file
queue enqueue(queue q, tree x)
{
    QueueNode *newNode;

    newNode = (QueueNode *)malloc(sizeof(QueueNode));

    if (newNode == NULL)
    {
        printf("Erreur d'allocation de la memoire.\n");
        exit(EXIT_FAILURE);
    }

    newNode->info = x;
    newNode->next = NULL;

    if (isEmptyQueue(q))
    {
        q.front = newNode;
        q.rear = newNode;
    }
    else
    {
        q.rear->next = newNode;
        q.rear = newNode;
    }

    return q;
}

// Suppression du premier element de la file
queue dequeue(queue q)
{
    if (isEmptyQueue(q))
        return q;

    QueueNode *temp = q.front;

    q.front = q.front->next;

    free(temp);

    if (q.front == NULL)
        q.rear = NULL;

    return q;
}

// Recuperation du premier element sans le supprimer
tree frontQueue(queue q)
{
    if (isEmptyQueue(q))
        return NULL;

    return q.front->info;
}

