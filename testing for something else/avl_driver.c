/*
 * avl_driver.c - test driver for avl.c / avl.h
 *
 * Build:  gcc -Wall -Wextra -g avl_driver.c avl.c -o avl_driver
 * Run:    ./avl_driver
 * Leaks:  gcc -g -fsanitize=address,undefined avl_driver.c avl.c -o avl_driver
 *         (or valgrind --leak-check=full ./avl_driver)
 *
 * avl.h includes graph.h (for MAX_NAME_LEN), so graph.h must be in the
 * same folder. graph.c is NOT needed to build this driver.
 *
 * The driver reads the tree through the public NODE/AVL structs to check
 * the real AVL rules after every operation:
 *   1. binary-search-tree order
 *   2. every stored height is correct
 *   3. every balance factor is -1, 0 or 1
 *   4. nodeCount matches the number of nodes actually in the tree
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "graph.h"
#include "avl.h"
#include "avl.c"

#define BIG 500

static int passed = 0;
static int failed = 0;

static void check(const char *label, int condition)
{
    if (condition) {
        printf("  PASS: %s\n", label);
        passed++;
    } else {
        printf("  FAIL: %s\n", label);
        failed++;
    }
}

/* ---------- helpers that inspect the tree ---------- */

static int verify(const NODE *n, const char *lo, const char *hi,
                  int *ok, int *count)
{
    if (n == NULL) {
        return 0;
    }

    (*count)++;

    if (lo != NULL && strcmp(n->locationName, lo) <= 0) *ok = 0;
    if (hi != NULL && strcmp(n->locationName, hi) >= 0) *ok = 0;

    int lh = verify(n->left,  lo, n->locationName, ok, count);
    int rh = verify(n->right, n->locationName, hi, ok, count);
    int h  = 1 + (lh > rh ? lh : rh);

    if (n->height != h) *ok = 0;
    if (abs(lh - rh) > 1) *ok = 0;

    return h;
}

static int treeValid(const AVL *t)
{
    int ok = 1;
    int count = 0;
    verify(t->root, NULL, NULL, &ok, &count);
    return ok && count == t->nodeCount;
}

static int treeHeight(const AVL *t)
{
    return t->root ? t->root->height : 0;
}

static void collect(const NODE *n, const char **out, int *k)
{
    if (n == NULL) return;
    collect(n->left, out, k);
    out[(*k)++] = n->locationName;
    collect(n->right, out, k);
}

static int sortedInOrder(const AVL *t)
{
    const char *names[BIG + 10];
    int k = 0;

    if (t->nodeCount > BIG + 10) return 0;
    collect(t->root, names, &k);
    if (k != t->nodeCount) return 0;

    for (int i = 1; i < k; i++) {
        if (strcmp(names[i - 1], names[i]) >= 0) return 0;
    }
    return 1;
}

/* ---------- helpers that build data ---------- */

static void nameFor(char *buf, size_t size, int i)
{
    snprintf(buf, size, "Loc%04d", i);   /* "Loc0007" -> vertex index 7 */
}

static void shuffle(int *a, int n)
{
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tmp = a[i];
        a[i] = a[j];
        a[j] = tmp;
    }
}

static int insertOrder(AVL *t, const int *order, int n)
{
    char name[32];
    int ok = 1;
    for (int i = 0; i < n; i++) {
        nameFor(name, sizeof name, order[i]);
        if (!avlInsert(t, name, order[i])) ok = 0;
    }
    return ok;
}

static int findAll(const AVL *t, int n)
{
    char name[32];
    for (int i = 0; i < n; i++) {
        nameFor(name, sizeof name, i);
        if (avlFind(t, name) != i) return 0;
    }
    return 1;
}

static void rotationCase(const char *label,
                         const char *a, const char *b, const char *c)
{
    AVL *t = createAVL();
    char msg[96];

    avlInsert(t, a, 0);
    avlInsert(t, b, 1);
    avlInsert(t, c, 2);

    snprintf(msg, sizeof msg, "%s: root becomes B, height 2, tree valid", label);
    check(msg, t->root != NULL &&
               strcmp(t->root->locationName, "B") == 0 &&
               treeHeight(t) == 2 &&
               treeValid(t));

    freeAVL(&t);
}

int main(void)
{
    srand(12345);

    printf("== Empty tree ==\n");
    AVL *t = createAVL();
    check("createAVL returns a tree", t != NULL);
    check("new tree is empty", avlIsEmpty(t) == 1);
    check("node count is 0", avlGetNodeCount(t) == 0);
    check("find on empty tree returns -1", avlFind(t, "Gate") == -1);
    check("contains on empty tree returns 0", avlContains(t, "Gate") == 0);
    check("remove on empty tree returns 0", avlRemove(t, "Gate") == 0);
    printAVL(t);

    printf("\n== Basic insert and find ==\n");
    check("insert Gate -> 0",    avlInsert(t, "Gate", 0) == 1);
    check("insert Library -> 1", avlInsert(t, "Library", 1) == 1);
    check("insert Gym -> 2",     avlInsert(t, "Gym", 2) == 1);
    check("node count is 3", avlGetNodeCount(t) == 3);
    check("find Gate == 0",    avlFind(t, "Gate") == 0);
    check("find Library == 1", avlFind(t, "Library") == 1);
    check("find Gym == 2",     avlFind(t, "Gym") == 2);
    check("find unknown name == -1", avlFind(t, "Canteen") == -1);
    check("contains Gym", avlContains(t, "Gym") == 1);
    check("contains is case-sensitive (gym not found)", avlContains(t, "gym") == 0);
    check("tree is valid", treeValid(t));

    printf("\n== Duplicate and invalid input ==\n");
    check("duplicate name rejected", avlInsert(t, "Gate", 9) == 0);
    check("duplicate keeps original vertex index", avlFind(t, "Gate") == 0);
    check("count unchanged after duplicate", avlGetNodeCount(t) == 3);
    check("NULL tree rejected", avlInsert(NULL, "X", 5) == 0);
    check("NULL name rejected", avlInsert(t, NULL, 5) == 0);
    check("empty name rejected", avlInsert(t, "", 5) == 0);
    check("negative vertex index rejected", avlInsert(t, "Negative", -3) == 0);
    check("count unchanged after invalid inserts", avlGetNodeCount(t) == 3);
    check("negative-index name was not stored", avlFind(t, "Negative") == -1);
    check("tree still valid after invalid inserts", treeValid(t));
    check("find with NULL tree returns -1", avlFind(NULL, "Gate") == -1);
    check("find with NULL name returns -1", avlFind(t, NULL) == -1);

    printf("\n== In-order print (should be alphabetical) ==\n");
    printAVL(t);
    check("in-order traversal is sorted", sortedInOrder(t));

    printf("\n== The four rotation cases ==\n");
    rotationCase("RR  insert A,B,C", "A", "B", "C");
    rotationCase("LL  insert C,B,A", "C", "B", "A");
    rotationCase("LR  insert C,A,B", "C", "A", "B");
    rotationCase("RL  insert A,C,B", "A", "C", "B");

    printf("\n== Large inserts keep the tree balanced ==\n");
    {
        int order[BIG];
        AVL *a = createAVL();

        for (int i = 0; i < BIG; i++) order[i] = i;
        check("500 ascending inserts succeed", insertOrder(a, order, BIG));
        check("ascending: tree valid", treeValid(a));
        check("ascending: height is small (<= 12, a plain BST would be 500)",
              treeHeight(a) <= 12);
        check("ascending: every name found", findAll(a, BIG));
        check("ascending: in-order sorted", sortedInOrder(a));
        freeAVL(&a);

        a = createAVL();
        for (int i = 0; i < BIG; i++) order[i] = BIG - 1 - i;
        check("500 descending inserts succeed", insertOrder(a, order, BIG));
        check("descending: tree valid", treeValid(a));
        check("descending: height is small", treeHeight(a) <= 12);
        check("descending: every name found", findAll(a, BIG));
        freeAVL(&a);

        a = createAVL();
        for (int i = 0; i < BIG; i++) order[i] = i;
        shuffle(order, BIG);
        check("500 shuffled inserts succeed", insertOrder(a, order, BIG));
        check("shuffled: tree valid", treeValid(a));
        check("shuffled: height is small", treeHeight(a) <= 12);
        check("shuffled: every name found", findAll(a, BIG));
        check("shuffled: in-order sorted", sortedInOrder(a));
        check("shuffled: node count is 500", avlGetNodeCount(a) == BIG);

        printf("\n== Remove everything in random order ==\n");
        shuffle(order, BIG);
        {
            int allOk = 1;
            char name[32];

            for (int i = 0; i < BIG; i++) {
                nameFor(name, sizeof name, order[i]);

                if (!avlRemove(a, name))                  allOk = 0;
                if (avlFind(a, name) != -1)               allOk = 0;
                if (avlGetNodeCount(a) != BIG - 1 - i)    allOk = 0;
                if (!treeValid(a))                        allOk = 0;
            }
            check("each removal succeeded, kept the tree valid and the count right",
                  allOk);
        }
        check("tree is empty at the end", avlIsEmpty(a) && a->root == NULL);
        check("removing again returns 0", avlRemove(a, "Loc0001") == 0);
        freeAVL(&a);
    }

    printf("\n== Targeted removals ==\n");
    {
        AVL *r = createAVL();
        const char *names[] = {"D", "B", "F", "A", "C", "E", "G"};

        for (int i = 0; i < 7; i++) avlInsert(r, names[i], i);
        check("7-node perfect tree is valid", treeValid(r) && treeHeight(r) == 3);

        check("remove leaf A", avlRemove(r, "A") == 1);
        check("A gone, B and C remain",
              avlFind(r, "A") == -1 && avlContains(r, "B") && avlContains(r, "C"));
        check("valid after leaf removal", treeValid(r));

        check("remove node with one child (B)", avlRemove(r, "B") == 1);
        check("B gone, C remains", avlFind(r, "B") == -1 && avlContains(r, "C"));
        check("valid after one-child removal", treeValid(r));

        check("remove node with two children (F)", avlRemove(r, "F") == 1);
        check("F gone, E and G remain",
              avlFind(r, "F") == -1 && avlContains(r, "E") && avlContains(r, "G"));
        check("valid after two-child removal", treeValid(r));

        check("remove the root (D)", avlRemove(r, "D") == 1);
        check("D gone, others remain",
              avlFind(r, "D") == -1 && avlContains(r, "C") &&
              avlContains(r, "E") && avlContains(r, "G"));
        check("valid after root removal", treeValid(r));
        check("count is 3", avlGetNodeCount(r) == 3);

        check("remove a name that is not there", avlRemove(r, "Z") == 0);
        check("remove with NULL name", avlRemove(r, NULL) == 0);
        check("remove with empty name", avlRemove(r, "") == 0);
        check("remove with NULL tree", avlRemove(NULL, "C") == 0);
        check("count unchanged after failed removes", avlGetNodeCount(r) == 3);

        check("re-insert a removed name", avlInsert(r, "A", 42) == 1);
        check("re-inserted name has the new vertex index", avlFind(r, "A") == 42);
        check("valid after re-insert", treeValid(r));
        freeAVL(&r);
    }

    printf("\n== Long names (informational) ==\n");
    {
        char longName[MAX_NAME_LEN + 20];
        AVL *l = createAVL();

        memset(longName, 'x', sizeof longName - 1);
        longName[sizeof longName - 1] = '\0';

        int inserted = avlInsert(l, longName, 7);
        int found = avlFind(l, longName);

        printf("  NOTE: name of %zu chars (limit %d): insert=%d, find=%d\n",
               strlen(longName), MAX_NAME_LEN - 1, inserted, found);
        if (inserted && found == -1) {
            printf("  NOTE: stored name was truncated, so the original full name\n"
                   "        can no longer be found. Reject long names or truncate\n"
                   "        them the same way in every lookup.\n");
        }
        freeAVL(&l);
    }

    printf("\n== Free ==\n");
    freeAVL(&t);
    check("tree pointer is NULL after freeAVL", t == NULL);
    freeAVL(&t);
    check("freeAVL on an already-NULL tree does not crash", t == NULL);

    printf("\nResult: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
