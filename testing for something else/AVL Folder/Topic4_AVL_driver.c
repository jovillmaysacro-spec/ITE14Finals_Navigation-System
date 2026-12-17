/** Driver for the AVL ADT — demonstrates rotations, balancing, and validation */

#include "Topic5_AVL_Lib.c"

// Helper to render a separator line
void printDivider(const char *title) {
    printf("\n========== %s ==========\n", title);
}

// Helper to print a single search result
void reportSearch(AVL *tree, dt key) {
    NODE *found = search(tree, key);
    if (found == NULL) {
        printf("Search %d: NOT FOUND\n", key);
    } else {
        printf("Search %d: FOUND (root = %d, height = %d)\n",
               key, tree->root->data, found->height);
    }
}

// Helper to show the tree state and run both invariant checks
void reportState(AVL *tree, const char *label) {
    printf("[%s] height = %d, leaves = %d\n",
           label, height(tree->root), countLeaves(tree->root));
    printf("   balanced: %s, heights consistent: %s\n",
           isBalanced(tree->root) ? "yes" : "NO",
           heightsConsistent(tree->root) ? "yes" : "NO");
}

int main(void) {
    printf("-----------------------------------------------\n");
    printf("|    AVL Tree ADT - Driver Program            |\n");
    printf("-----------------------------------------------\n");

    /** ---------- 1. CREATE ---------- */
    printDivider("Create AVL");
    AVL *tree = createAVL();
    printf("AVL created. Empty: %s, Size: %d\n",
           isEmpty(tree) ? "yes" : "no", size(tree));

    /** ---------- 2. SHOW ALL FOUR ROTATION CASES ---------- */
    printDivider("Rotation Case: Left-Left (single right rotation)");
    int llKeys[] = {30, 20, 10};
    for (int i = 0; i < 3; i++) {
        printf("Insert %d\n", llKeys[i]);
        insert(tree, llKeys[i]);
    }
    printf("Pre-order : "); printPreOrder(tree->root); printf("\n");
    printf("Root is now: %d (expected 20)\n", tree->root->data);
    reportState(tree, "after LL");
    freeAVL(&tree);

    printDivider("Rotation Case: Right-Right (single left rotation)");
    tree = createAVL();
    int rrKeys[] = {10, 20, 30};
    for (int i = 0; i < 3; i++) {
        printf("Insert %d\n", rrKeys[i]);
        insert(tree, rrKeys[i]);
    }
    printf("Pre-order : "); printPreOrder(tree->root); printf("\n");
    printf("Root is now: %d (expected 20)\n", tree->root->data);
    reportState(tree, "after RR");
    freeAVL(&tree);

    printDivider("Rotation Case: Left-Right (double rotation)");
    tree = createAVL();
    int lrKeys[] = {30, 10, 20};
    for (int i = 0; i < 3; i++) {
        printf("Insert %d\n", lrKeys[i]);
        insert(tree, lrKeys[i]);
    }
    printf("Pre-order : "); printPreOrder(tree->root); printf("\n");
    printf("Root is now: %d (expected 20)\n", tree->root->data);
    reportState(tree, "after LR");
    freeAVL(&tree);

    printDivider("Rotation Case: Right-Left (double rotation)");
    tree = createAVL();
    int rlKeys[] = {10, 30, 20};
    for (int i = 0; i < 3; i++) {
        printf("Insert %d\n", rlKeys[i]);
        insert(tree, rlKeys[i]);
    }
    printf("Pre-order : "); printPreOrder(tree->root); printf("\n");
    printf("Root is now: %d (expected 20)\n", tree->root->data);
    reportState(tree, "after RL");
    freeAVL(&tree);

    /** ---------- 3. THE ADVERSARIAL SORTED SEQUENCE ---------- */
    printDivider("Adversarial Input: Sorted Ascending Sequence");
    printf("A plain BST collapses to a chain here. Watch the AVL hold its shape.\n");
    tree = createAVL();
    int sortedKeys[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};
    int sn = sizeof(sortedKeys) / sizeof(sortedKeys[0]);
    for (int i = 0; i < sn; i++) {
        insert(tree, sortedKeys[i]);
    }
    printf("Size   : %d\n", size(tree));
    printf("Height : %d   (a chain would be 9)\n", height(tree->root));
    printf("Root   : %d   (a chain would be 10)\n", tree->root->data);

    /// The theoretical bound: height <= 1.44 * log2(n + 2)
    printf("Bound  : 1.44 * log2(%d + 2) is about 5, so 4 is within guarantee.\n", sn);
    reportState(tree, "sorted input");

    printf("\nIn-order  : "); printInOrder(tree->root);  printf("\n");
    printf("Pre-order : "); printPreOrder(tree->root); printf("\n");

    /** ---------- 4. SEARCH ---------- */
    printDivider("Search Operations");
    reportSearch(tree, 40);
    reportSearch(tree, 99);   /// boundary: absent key

    /** ---------- 5. MIN / MAX ---------- */
    printDivider("Minimum and Maximum");
    NODE *minNode = findMin(tree->root);
    NODE *maxNode = findMax(tree->root);
    if (minNode != NULL) printf("Minimum key: %d\n", minNode->data);
    if (maxNode != NULL) printf("Maximum key: %d\n", maxNode->data);

    /** ---------- 6. DUPLICATE INSERT ---------- */
    printDivider("Boundary: Duplicate Insert");
    printf("Insert duplicate key 50\n");
    insert(tree, 50);   /// should print Warning: Duplicate key rejected.
    printf("Size unchanged: %d\n", size(tree));

    /** ---------- 7. DELETION, ONE CASE AT A TIME ---------- */
    printDivider("Delete - Leaf Case");
    printf("Delete 10 (leaf)\n");
    deleteKey(tree, 10);
    printf("In-order : "); printInOrder(tree->root); printf("\n");
    reportState(tree, "after leaf delete");

    printDivider("Delete - One Child Case");
    printf("Delete 20 (has only right subtree)\n");
    deleteKey(tree, 20);
    printf("In-order : "); printInOrder(tree->root); printf("\n");
    reportState(tree, "after one-child delete");

    printDivider("Delete - Two Children Case");
    printf("Delete 40 (has both children)\n");
    deleteKey(tree, 40);
    printf("In-order : "); printInOrder(tree->root); printf("\n");
    reportState(tree, "after two-child delete");

    printDivider("Delete - Root Case");
    printf("Delete %d (current root)\n", tree->root->data);
    deleteKey(tree, tree->root->data);
    printf("In-order : "); printInOrder(tree->root); printf("\n");
    printf("New root : %d\n", tree->root->data);
    reportState(tree, "after root delete");

    printDivider("Delete - Boundary: Absent Key");
    printf("Delete 999 (absent key)\n");
    deleteKey(tree, 999);   /// should print Warning: Key not found

    /** ---------- 8. DRAIN AND VERIFY AT EVERY STEP ---------- */
    printDivider("Drain Remaining Keys, Verifying Invariants Each Time");
    int probe = 0;
    while (!isEmpty(tree)) {
        dt victim = tree->root->data;
        deleteKey(tree, victim);
        probe++;
        printf("Delete %-4d -> size = %-3d height = %-3d balanced = %s\n",
               victim, size(tree), height(tree->root),
               isBalanced(tree->root) ? "yes" : "NO");
        if (probe > 30) {
            printf("Warning: drain loop guard tripped; aborting.\n");
            break;
        }
    }
    printf("Empty: %s, Size: %d\n",
           isEmpty(tree) ? "yes" : "no", size(tree));

    /** ---------- 9. REBUILD AND FREE ---------- */
    printDivider("Rebuild and Free");
    insert(tree, 10);
    insert(tree, 5);
    insert(tree, 15);
    insert(tree, 3);
    insert(tree, 7);
    printf("In-order   : "); printInOrder(tree->root); printf("\n");
    printf("Size       : %d\n", size(tree));
    reportState(tree, "rebuilt");

    freeAVL(&tree);
    printf("Tree pointer after free: %s\n", tree == NULL ? "NULL" : "non-NULL");

    printDivider("End of Demo");

    return 0;
}
