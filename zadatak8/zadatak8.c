#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

typedef struct tree* treePos;
typedef struct tree {
    int value;
    treePos left, right;
} Tree;

treePos insertTree(treePos root, int value) {
    if (root == NULL) {
        root = malloc(sizeof(Tree));
        if (root == NULL) {
            printf("Nema dovoljno memorije.");
            return NULL;
        }
        root->value = value;
        root->left = root->right = NULL;
    }
    else if (value < root->value) root->left = insertTree(root->left, value);
    else if (value > root->value) root->right = insertTree(root->right, value);
    else printf("Element vec postoji.");

    return root;
}

treePos findTree(treePos root, int value) {
    if (root == NULL || value == root->value) return root;
    if (value < root->value) return findTree(root->left, value);
    return findTree(root->right, value);
}

treePos delTree(treePos root, int value) {
    treePos temp;

    if (root == NULL) {
        printf("Element ne postoji.");
        return NULL;
    }

    if (value < root->value) root->left = delTree(root->left, value);
    else if (value > root->value) root->right = delTree(root->right, value);
    else if (root->left != NULL && root->right != NULL) {
    
        temp = root->right;
        while (temp->left != NULL) temp = temp->left;
        root->value = temp->value;
        root->right = delTree(root->right, temp->value); 
    }
    else {
   
        if (root->left != NULL) temp = root->left;
        else temp = root->right;

        free(root);
        return temp;
    }
    return root;
}

void inorder(treePos root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->value);
    inorder(root->right);
}

void preorder(treePos root) {
    if (root == NULL) return;
    printf("%d ", root->value);
    preorder(root->left);
    preorder(root->right);
}

void postorder(treePos root) {
    if (root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->value);
}

int printLevel(treePos root, int level) {
    int lijevo, desno;
    if (root == NULL) return 0;
    if (level == 0) {
        printf("%d ", root->value);
        return 1;
    }
    lijevo = printLevel(root->left, level - 1);
    desno = printLevel(root->right, level - 1);
    return lijevo + desno;
}

void levelOrder(treePos root) {
    int level = 0;
    while (printLevel(root, level) > 0) level++;
}

void freeTree(treePos root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main(void) {
    treePos root = NULL;
    int izbor, broj = 0;

    while (1) {
        printf("\n1-Unos  2-Inorder  3-Preorder  4-Postorder  5-Level order\n");
        printf("6-Brisi  7-Trazi  0-Izlaz\nIzbor: ");
        if (scanf("%d", &izbor) != 1 || izbor == 0) break;

        if (izbor == 1 || izbor == 6 || izbor == 7) {
            printf("Broj: ");
            if (scanf("%d", &broj) != 1) break;
        }

        if (izbor >= 2 && izbor <= 5 && root == NULL) {
            printf("Stablo je prazno.\n");
            continue;
        }

        switch (izbor) {
        case 1: root = insertTree(root, broj); break;
        case 2: inorder(root); break;
        case 3: preorder(root); break;
        case 4: postorder(root); break;
        case 5: levelOrder(root); break;
        case 6: root = delTree(root, broj); break;
        case 7:
            if (findTree(root, broj) != NULL) printf("Element postoji.");
            else printf("Element ne postoji.");
            break;
        default: printf("Nepoznata opcija.");
        }
        printf("\n");
    }

    freeTree(root);
    return 0;
}