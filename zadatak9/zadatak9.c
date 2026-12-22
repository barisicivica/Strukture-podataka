#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct tree* treePos;

typedef struct tree {
    int value;
    treePos left, right;
} Tree;

treePos insert(treePos root, int value) {
    if (root == NULL) {
        root = malloc(sizeof(Tree));

        if (!root) return NULL;

        root->value = value;
        root->left = root->right = NULL;
    }
    else if (value >= root->value)
        root->left = insert(root->left, value);
    else
        root->right = insert(root->right, value);

    return root;
}

int replace(treePos root) {
    if (root == NULL) return 0;

    int old = root->value;
    int leftSum = replace(root->left);
    int rightSum = replace(root->right);

    root->value = leftSum + rightSum;

    return old + root->value;
}

void inorder(treePos root, FILE* f) {
    if (root == NULL) return;

    inorder(root->left, f);
    fprintf(f, "%d ", root->value);
    inorder(root->right, f);
}

void deleteTree(treePos root) {
    if (root == NULL) return;

    deleteTree(root->left);
    deleteTree(root->right);
    free(root);
}

int main(void) {
    treePos root = NULL;

    srand(time(NULL));

    for (int i = 0; i < 10; i++)
        root = insert(root, rand() % 79 + 11);

    FILE* f = fopen("stablo.txt", "w");
    if (!f) {
        deleteTree(root);
        return 1;
    }

    fprintf(f, "Nakon insert: ");
    inorder(root, f);
    fprintf(f, "\n");

    replace(root);

    fprintf(f, "Nakon replace: ");
    inorder(root, f);
    fprintf(f, "\n");

    fclose(f);
    deleteTree(root);

    return 0;
}