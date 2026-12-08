#ifndef QUEUE_H_INCLUDED
#define QUEUE_H_INCLUDED

#include "tree.h"

// Structure d'une cellule de la file
typedef struct QueueNode {
    tree info;
    struct QueueNode *next;
} QueueNode;


// Structure de la file
typedef struct Queue {
    QueueNode *front;
    QueueNode *rear;
} Queue;

typedef Queue queue;

// Prototypes des fonctions de la file
queue createQueue();
int isEmptyQueue(queue q);
queue enqueue(queue q, tree x);
queue dequeue(queue q);
tree frontQueue(queue q);

#endif
