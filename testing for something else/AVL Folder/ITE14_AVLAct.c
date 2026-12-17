#include <stdio.h>
#include <stdlib.h>
#include "Topic5_AVL_Lib.c"


///helper functions for the driver

void reportCase(const char *label, dt *keys, int n) {
printf("\n========== %s ==========\n", label);
AVL *tree = createAVL();

for (int i = 0; i < n; i++) {
    printf("Insert %d\n", keys[i]);
    insert(tree, keys[i]);
}

printf("Pre-order : "); printPreOrder(tree->root); printf("\n");
printf("In-order : "); printInOrder(tree->root);
printf("\n");
printf("Root: %d\n", tree->root->data);
printf("Height: %d\n", height(tree->root));
printf("Balanced : %s\n", isBalanced(tree->root) ? "yes" : "NO");
printf("Heights ok: %s\n", heightsConsistent(tree->root) ? "yes" : "NO");

freeAVL(&tree);

}



//main driver code

int main(){
   

    ///====Task 1=====///
    int LR_keys[] = {20, 60, 50, 30, 10};
    int LL_keys[] = {50, 30, 10, 80, 20};
    int RR_keys[] = {40, 30, 10, 20, 50};

    reportCase("Left - Left Case Rotation Test", LL_keys, 5);
    reportCase("Right-Right Case Rotation Test", RR_keys, 5 );
    reportCase("Left - Right Case Rotation", LR_keys, 5);
    //reportCase("Right - Left Case Rotation")






 return 0;

}