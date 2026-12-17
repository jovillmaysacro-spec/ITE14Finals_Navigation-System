#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "avl.h"


//AVL Creation Related Functions
AVL *createAVL(void) {
     AVL *tree = (AVL *) malloc(sizeof(AVL));
    if (tree == NULL) {
        printf("Error: AVL tree is unsuccessfully allocated.\n");
        return NULL;
    }
    tree->root = NULL;
    tree->nodeCount = 0;
    return tree;
}


static NODE* createNode(const char *name, int vertexIndex){
     if (name == NULL || name[0] == '\0' || vertexIndex < 0) {
        return NULL;
    }

    NODE *newNode = malloc(sizeof(*newNode));
    if (newNode == NULL) {
        printf("Warning: AVL node allocation failed.\n");
        return NULL;
    }

    strncpy(newNode->locationName, name, AVL_MAX_NAME_LEN - 1);
    newNode->locationName[AVL_MAX_NAME_LEN - 1] = '\0';
    newNode->vertexIndex = vertexIndex;
    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;

}






//=================AVL CALCULATIONS====================


static int nodeHeight(const NODE *node) {
    return node == NULL ? 0 : node->height;

}

static int maxHeight(int leftHeight, int rightHeight) {
     return leftHeight > rightHeight ? leftHeight : rightHeight;
}



static int getBalance(const NODE *node){
     return node == NULL
               ? 0
               : nodeHeight(node->left) - nodeHeight(node->right);

}


static void updateHeight(NODE *node){
     if (node != NULL) {
        node->height =
            1 + maxHeight(nodeHeight(node->left),
                          nodeHeight(node->right));
    }

}




//========ROTATIONS===========

static NODE *rotateLeft(NODE *x)
{
    if (x == NULL || x->right == NULL) {
        return x;
    }

    NODE *newRoot = x->right;
    NODE *movedSubtree = newRoot->left;

    newRoot->left = x;
    x->right = movedSubtree;

    updateHeight(x);
    updateHeight(newRoot);

    return newRoot;
}

static NODE *rotateRight(NODE *y){
    if (y == NULL || y->left == NULL) {
        return y;
    }

NODE *newRoot = y->left;
NODE *movedSubtree = newRoot->right;

newRoot->right = y;
y->left = movedSubtree;

updateHeight(y);
updateHeight(newRoot);

return newRoot;

}





//=========NODE INSERTing 
static NODE *insertNode(NODE *root, const char *name,
int vertexIndex, int *inserted)
{
if (root == NULL) {
NODE *newNode = createNode(name, vertexIndex);
 if (newNode != NULL && inserted != NULL) {
        *inserted = 1;
    }

    return newNode;
}

int comparison = strcmp(name, root->locationName);

if (comparison < 0) {
    root->left = insertNode(root->left, name,
                            vertexIndex, inserted);
} else if (comparison > 0) {
    root->right = insertNode(root->right, name,
                             vertexIndex, inserted);
} else {
    if (inserted != NULL) {
        *inserted = 0;
    }

    printf("Warning: Duplicate location \"%s\" rejected.\n", name);
    return root;
}

if (inserted == NULL || !*inserted) {
    return root;
}

updateHeight(root);

int balance = getBalance(root);

// Left-left
if (balance > 1 &&
    strcmp(name, root->left->locationName) < 0) {
    return rotateRight(root);
}

// Right-right
if (balance < -1 &&
    strcmp(name, root->right->locationName) > 0) {
   return  rotateLeft(root);
}

// Left-right
if (balance > 1 &&
    strcmp(name, root->left->locationName) > 0) {
    root->left = rotateLeft(root->left);
    return rotateRight(root);
}

// Right-left
if (balance < -1 &&
    strcmp(name, root->right->locationName) < 0) {
    root->right = rotateRight(root->right);
     return rotateLeft(root);
}

return root;


}

//========AVL OPERATIONS===================


int avlInsert(AVL *tree, const char *name, int vertexIndex)
{
     if (tree == NULL ||
        name == NULL ||
        name[0] == '\0' ||
        vertexIndex < 0 ||
        avlFind(tree, name) != -1) {
        return 0;
    }

    int inserted = 0;
    tree->root = insertNode(tree->root, name,
                            vertexIndex, &inserted);

    if (!inserted) {
        return 0;
    }

    tree->nodeCount++;
    return 1;
}

//static helper for avlRemove
static NODE *removeNode(NODE *root, const char *name, int *removed)
{
    if (root == NULL) {
        return NULL;
    }

    int comparison = strcmp(name, root->locationName);

    if (comparison < 0) {
        root->left = removeNode(root->left, name, removed);
    } else if (comparison > 0) {
        root->right = removeNode(root->right, name, removed);
    } else {
        *removed = 1;

        if (root->left == NULL || root->right == NULL) {
            NODE *child = root->left != NULL
                              ? root->left
                              : root->right;

            free(root);
            return child;
        }

        NODE *successor = root->right;
        while (successor->left != NULL) {
            successor = successor->left;
        }

        strncpy(root->locationName, successor->locationName,
                AVL_MAX_NAME_LEN - 1);
        root->locationName[AVL_MAX_NAME_LEN - 1] = '\0';
        root->vertexIndex = successor->vertexIndex;

        root->right =
            removeNode(root->right, successor->locationName, removed);
    }

    if (root == NULL) {
        return NULL;
    }

    updateHeight(root);

    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) {
        return rotateRight(root);
    }

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = rotateLeft(root->left);
        return rotateRight(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0) {
        return rotateLeft(root);
    }

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rotateRight(root->right);
        return rotateLeft(root);
    }

    return root;
}



int avlRemove(AVL *tree, const char *name) {
    if (tree == NULL || name == NULL || name[0] == '\0') {
        return 0;
    }

    int removed = 0;
    tree->root = removeNode(tree->root, name, &removed);

    if (removed) {
        if (tree->nodeCount > 0) {
            tree->nodeCount--;
        }
        return 1;
    }

    return 0;
}




int avlFind(const AVL *tree, const char *name) {
    if (tree == NULL || name == NULL || name[0] == '\0') {
    return -1;
}
    NODE *current = tree->root;

while (current != NULL) {
    int comparison = strcmp(name, current->locationName);

    if (comparison == 0) {
        return current->vertexIndex;
    }

    if (comparison < 0) {
        current = current->left;
    } else {
        current = current->right;
    }
}

return -1;

}


int avlContains(const AVL *tree, const char *name) {
     if (tree == NULL || name == NULL || name[0] == '\0') {
        return 0;
    }

    NODE *current = tree->root;

    while (current != NULL) {
        int comparison = strcmp(name, current->locationName);

        if (comparison == 0) {
            return 1;
        }

        if (comparison < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return 0;
}

static void printAVLInOrder(const NODE *node)
{
    if (node == NULL) {
        return;
    }

    printAVLInOrder(node->left);

    printf("%s -> vertex %d\n",
           node->locationName,
           node->vertexIndex);

    printAVLInOrder(node->right);
}

void printAVL(const AVL *tree)
{
    if (tree == NULL || tree->root == NULL) {
        printf("AVL is empty.\n");
        return;
    }

    printf("AVL locations:\n");
    printAVLInOrder(tree->root);
}

int avlGetNodeCount(const AVL *tree)
{
    if (tree == NULL) {
        return 0;
    }

    return tree->nodeCount;
}

int avlIsEmpty(const AVL *tree)
{
    return tree == NULL ||
           tree->root == NULL ||
           tree->nodeCount == 0;
}

//===========memory management=========

static void freeNodes(NODE *root)
{
if (root == NULL) {
return;
}
freeNodes(root->left);
freeNodes(root->right);
free(root);
}

void freeAVL(AVL **tree)
{
    if (tree == NULL || *tree == NULL) {
        return;
    }

    freeNodes((*tree)->root);
    free(*tree);
    *tree = NULL;
}



