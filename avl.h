#ifndef AVL_H
#define AVL_H

#include "graph.h"

#define AVL_MAX_NAME_LEN MAX_NAME_LEN

//structures
typedef struct AVLNode {
    char locationName[AVL_MAX_NAME_LEN];
    int height;                           /// height of the subtree rooted here
    struct Node *left, *right, *parent;   /// parent enables upward traversal
} NODE;

typedef struct AVL {
    NODE *root;
    int  nodeCount;
} AVL;

//function definitions
AVL *createAVL(void);
void freeAVL(AVL **tree);

int avlInsert(AVL *tree, const char *name, int vertexIndex);
int avlRemove(AVL *tree, const char *name);
int avlFind(const AVL *tree, const char *name);
int avlContains(const AVL *tree, const char *name);

void printAVL(const AVL *tree);
int avlGetNodeCount(const AVL *tree);
int avlIsEmpty(const AVL *tree);








#endif

