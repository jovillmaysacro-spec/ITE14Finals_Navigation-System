/** AVL Tree (Self-Balancing BST) ADT with Doubly-Linked Node Structure */

#include <stdio.h>
#include <stdlib.h>

#define dt int

/// Define the Node structure; height is stored, not recomputed
typedef struct Node {
    dt data;
    int height;                           /// height of the subtree rooted here
    struct Node *left, *right, *parent;   /// parent enables upward traversal
} NODE;

typedef struct AVL {
    NODE *root;
    int  nodeCount;
} AVL;

/** ================= CONSTRUCTOR ================= */

// Function to create a new AVL tree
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

// Function to create a new node; a fresh node is a leaf of height 0
NODE* createNode(dt data) {
    NODE* newNode = (NODE*)malloc(sizeof(NODE));
    if (newNode == NULL) {
        printf("\nWarning: Allocation fails for data %d.\n", data);
        return NULL;
    }
    newNode->data   = data;
    newNode->height = 0;
    newNode->left   = NULL;
    newNode->right  = NULL;
    newNode->parent = NULL;
    return newNode;
}

/* ================= STATE CHECKS ================= */

int isEmpty(AVL *tree) {
    return (tree->root == NULL);
}

int size(AVL *tree) {
    return tree->nodeCount;
}

/* ================= HEIGHT AND BALANCE ================= */

// Function to read a subtree's height defensively
int getHeight(NODE *node) {
    return (node == NULL) ? -1 : node->height;
}

// Function to recompute a node's height from its children
void updateHeight(NODE *node) {
    if (node == NULL) {
        return;
    }
    int leftHeight  = getHeight(node->left);
    int rightHeight = getHeight(node->right);
    node->height = (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

// Function to compute the balance factor: left height minus right height
int balanceFactor(NODE *node) {
    if (node == NULL) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

/* ================= ROTATIONS ================= */

// Function to rotate a subtree left; returns the new subtree root
NODE* rotateLeft(NODE *pivot) {
    NODE *newRoot = pivot->right;
    NODE *movedSubtree = newRoot->left;

    /// Reattach the moved subtree to the pivot
    pivot->right = movedSubtree;
    if (movedSubtree != NULL) {
        movedSubtree->parent = pivot;
    }

    /// Place the pivot under the new root
    newRoot->left = pivot;
    newRoot->parent = pivot->parent;
    pivot->parent = newRoot;

    /// Fix the link from the old parent, if any
    if (newRoot->parent != NULL) {
        if (newRoot->parent->left == pivot) {
            newRoot->parent->left = newRoot;
        } else {
            newRoot->parent->right = newRoot;
        }
    }

    updateHeight(pivot);
    updateHeight(newRoot);
    return newRoot;
}

// Function to rotate a subtree right; returns the new subtree root
NODE* rotateRight(NODE *pivot) {
    NODE *newRoot = pivot->left;
    NODE *movedSubtree = newRoot->right;

    /// Reattach the moved subtree to the pivot
    pivot->left = movedSubtree;
    if (movedSubtree != NULL) {
        movedSubtree->parent = pivot;
    }

    /// Place the pivot under the new root
    newRoot->right = pivot;
    newRoot->parent = pivot->parent;
    pivot->parent = newRoot;

    /// Fix the link from the old parent, if any
    if (newRoot->parent != NULL) {
        if (newRoot->parent->left == pivot) {
            newRoot->parent->left = newRoot;
        } else {
            newRoot->parent->right = newRoot;
        }
    }

    updateHeight(pivot);
    updateHeight(newRoot);
    return newRoot;
}

// Function to restore balance at a node after a structural change
NODE* rebalance(NODE *node) {
    updateHeight(node);
    int bf = balanceFactor(node);

    /// ---- Left heavy ----
    if (bf > 1) {
        /// Left-Right case: rotate the left child left first
        if (balanceFactor(node->left) < 0) {
            node->left = rotateLeft(node->left);
        }
        return rotateRight(node);   /// Left-Left or fixed Left-Right
    }

    /// ---- Right heavy ----
    if (bf < -1) {
        /// Right-Left case: rotate the right child right first
        if (balanceFactor(node->right) > 0) {
            node->right = rotateRight(node->right);
        }
        return rotateLeft(node);    /// Right-Right or fixed Right-Left
    }

    return node;   /// already balanced
}

/* ================= SEARCH ================= */

// Function to search for a key; returns the node or NULL
NODE* search(AVL *tree, dt key) {
    NODE *scn = tree->root;   /// scan from root downward
    while (scn != NULL) {
        if (key == scn->data) {
            return scn;
        }
        if (key < scn->data) {
            scn = scn->left;
        } else {
            scn = scn->right;
        }
    }
    return NULL;
}

/* ================= INSERT ================= */

// Helper: walk upward from a node, rebalancing every ancestor
void rebalanceUpward(AVL *tree, NODE *node) {
    NODE *scn = node;
    while (scn != NULL) {
        NODE *newSubtreeRoot = rebalance(scn);
        if (newSubtreeRoot->parent == NULL) {
            tree->root = newSubtreeRoot;   /// rotation reached the top
        }
        scn = newSubtreeRoot->parent;
    }
}

// Function to insert a new key; duplicates are rejected
void insert(AVL *tree, dt data) {
    NODE *newNode = createNode(data);
    if (newNode == NULL) {
        return;
    }
    if (tree->root == NULL) {
        tree->root = newNode;
        tree->nodeCount++;
        return;
    }

    NODE *scn = tree->root;
    NODE *parent = NULL;
    while (scn != NULL) {
        parent = scn;
        if (data == scn->data) {
            printf("Warning: Duplicate key %d rejected.\n", data);
            free(newNode);
            return;
        }
        if (data < scn->data) {
            scn = scn->left;
        } else {
            scn = scn->right;
        }
    }
    newNode->parent = parent;
    if (data < parent->data) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
    tree->nodeCount++;

    /// Restore the AVL invariant from the new leaf upward
    rebalanceUpward(tree, newNode);
}

/* ================= MINIMUM / MAXIMUM ================= */

// Function to find the node holding the smallest key
NODE* findMin(NODE *subtree) {
    if (subtree == NULL) {
        printf("Warning: Subtree is empty.\n");
        return NULL;
    }
    NODE *scn = subtree;
    while (scn->left != NULL) {   /// lookahead; leftmost node holds the min
        scn = scn->left;
    }
    return scn;
}

// Function to find the node holding the largest key
NODE* findMax(NODE *subtree) {
    if (subtree == NULL) {
        printf("Warning: Subtree is empty.\n");
        return NULL;
    }
    NODE *scn = subtree;
    while (scn->right != NULL) {  /// lookahead; rightmost node holds the max
        scn = scn->right;
    }
    return scn;
}

/* ================= DELETION ================= */

// Helper: replace one subtree with another (transplant) and fix parent link
void transplant(AVL *tree, NODE *target, NODE *replacement) {
    if (target->parent == NULL) {
        tree->root = replacement;               /// target was the root
    } else if (target == target->parent->left) {
        target->parent->left = replacement;
    } else {
        target->parent->right = replacement;
    }
    if (replacement != NULL) {
        replacement->parent = target->parent;
    }
}

// Function to delete a key; handles leaf, one-child, and two-child cases
void deleteKey(AVL *tree, dt key) {
    NODE *target = search(tree, key);
    if (target == NULL) {
        printf("Warning: Key %d not found; deletion fails.\n", key);
        return;
    }

    /// Remember where rebalancing must begin
    NODE *rebalanceStart = NULL;

    /// Case 1: no left child
    if (target->left == NULL) {
        rebalanceStart = target->parent;
        transplant(tree, target, target->right);
    }
    /// Case 2: no right child
    else if (target->right == NULL) {
        rebalanceStart = target->parent;
        transplant(tree, target, target->left);
    }
    /// Case 3: two children - replace with in-order successor
    else {
        NODE *successor = findMin(target->right);
        if (successor->parent != target) {
            rebalanceStart = successor->parent;
            transplant(tree, successor, successor->right);
            successor->right = target->right;
            successor->right->parent = successor;
        } else {
            rebalanceStart = successor;
        }
        transplant(tree, target, successor);
        successor->left = target->left;
        successor->left->parent = successor;
    }

    free(target);
    tree->nodeCount--;

    /// Restore the AVL invariant from the site of removal upward
    if (rebalanceStart != NULL) {
        rebalanceUpward(tree, rebalanceStart);
    }
}

/* ================= TRAVERSALS ================= */

// In-order: left, node, right - produces sorted output
void printInOrder(NODE *node) {
    if (node == NULL) {
        return;
    }
    printInOrder(node->left);
    printf("%d ", node->data);
    printInOrder(node->right);
}

// Pre-order: node, left, right - useful for showing rotation effects
void printPreOrder(NODE *node) {
    if (node == NULL) {
        return;
    }
    printf("%d ", node->data);
    printPreOrder(node->left);
    printPreOrder(node->right);
}

// Post-order: left, right, node
void printPostOrder(NODE *node) {
    if (node == NULL) {
        return;
    }
    printPostOrder(node->left);
    printPostOrder(node->right);
    printf("%d ", node->data);
}

/* ================= STRUCTURAL PROPERTIES ================= */

// Function to compute the height of a subtree (edges on the longest path)
int height(NODE *node) {
    if (node == NULL) {
        return -1;   /// empty subtree has height -1 by convention
    }
    int leftHeight  = height(node->left);
    int rightHeight = height(node->right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

// Function to count leaves in a subtree
int countLeaves(NODE *node) {
    if (node == NULL) {
        return 0;
    }
    if (node->left == NULL && node->right == NULL) {
        return 1;
    }
    return countLeaves(node->left) + countLeaves(node->right);
}

// Function to verify the AVL invariant; returns 1 if valid, 0 otherwise
int isBalanced(NODE *node) {
    if (node == NULL) {
        return 1;
    }
    int bf = balanceFactor(node);
    if (bf > 1 || bf < -1) {
        printf("Warning: Balance violated at node %d (bf = %d).\n",
               node->data, bf);
        return 0;
    }
    return isBalanced(node->left) && isBalanced(node->right);
}

// Function to verify stored heights match computed heights
int heightsConsistent(NODE *node) {
    if (node == NULL) {
        return 1;
    }
    int computed = (getHeight(node->left) > getHeight(node->right)
                    ? getHeight(node->left) : getHeight(node->right)) + 1;
    if (node->height != computed) {
        printf("Warning: Stale height at node %d (stored %d, actual %d).\n",
               node->data, node->height, computed);
        return 0;
    }
    return heightsConsistent(node->left) && heightsConsistent(node->right);
}

/* ================= MEMORY MANAGEMENT ================= */

// Function to free all nodes in post-order to ensure children free first
void freeNodes(NODE *node) {
    if (node == NULL) {
        return;
    }
    freeNodes(node->left);
    freeNodes(node->right);
    free(node);
}

// Function to free the entire AVL tree; nulls the caller's pointer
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
