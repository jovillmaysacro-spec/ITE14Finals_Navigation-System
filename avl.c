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


//AVL Operations
void freeAVL(AVL **tree) {
     if ((*tree) == NULL) {
        printf("\nThe AVL tree is now freed.\n");
        return;
    }
    if (!isEmpty(*tree)) {
        freeNodes((*tree)->root);
        printf("\nThe AVL tree is now empty.\n");
    }
    free(*tree);
    *tree = NULL;
    printf("\nThe AVL tree is now freed.\n");
}


//=================AVL CALCULATIONS====================


static int nodeHeight(const NODE *node) {

}

static int maxHeight(int leftHeight, int rightHeight) {


}

static void getBalance(const NODE *node){


}


static void updateHeight(NODE *node){

}


//========ROTATIONS===========

static NODE *rotateLeft(NODE *x) {

}

static NODE *rotateRight(NODE *y){

}

//========AVL OPERATIONS===================

int avlInsert(AVL *tree, const char *name, int vertexIndex)
{





}

int avlRemove(AVL *tree, const char *name) {

}


int avlFind(const AVL *tree, const char *name) {


}


int avlContains(const AVL *tree, const char *name) {




}

void printAVL(const AVL *tree) {



}


int avlGetNodeCount(const AVL *tree) {


}

int avlIsEmpty(const AVL *tree) {






}

