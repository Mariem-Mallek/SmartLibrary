#ifndef STACK_H
#define STACK_H

#include "tree.h"

// Types d'operations pouvant etre annulees
typedef enum
{
    ADD,
    DELETE,
    BORROW,
    RETURN
} OperationType;

// Informations d'une operation
typedef struct
{
    OperationType type;
    Book book;
} Operation;

// Structure d'un element de la pile
typedef struct StackNode
{
    Operation info;
    struct StackNode *next;
} StackNode;

// Definition de la pile
typedef StackNode *stack;

// Operations de base sur la pile
stack createStack(void);
int isEmptyStack(stack s);
stack push(stack s, Operation x);
stack pop(stack s);
Operation topStack(stack s);
stack freeStack(stack s);

#endif

