#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_io.h"
#include "tree.h"

static Tnode *read_tree_preorder(FILE *fptr, int *valid) {
    int key;
    unsigned char branch;
    Tnode *node;

    if (*valid == 0) return NULL;

    // read key and branch
    if (fread(&key, sizeof(int), 1, fptr) != 1) {
        *valid = 0;
        return NULL;
    }
    if (fread(&branch, sizeof(char), 1, fptr) != 1) {
        *valid = 0;
        return NULL;
    }
    if (branch > 3) {
        *valid = 0;
        return NULL;
    }

    // allocate node and initialize children
    node = malloc(sizeof(*node));
    if (!node) {
        *valid = 0;
        return NULL;
    }
    node->key = key;
    node->balance = 0;
    node->left = NULL;
    node->right = NULL;

    // bit one is left child in preorder
    if ((branch & 2) != 0) {
        node->left = read_tree_preorder(fptr, valid);
        if (*valid == 0) {
            free_tree(node);
            return NULL;
        }
    }

    // bit zero is right child in preorder
    if ((branch & 1) != 0) {
        node->right = read_tree_preorder(fptr, valid);
        if (*valid == 0) {
            free_tree(node);
            return NULL;
        }
    }

    return node;
}

Tnode *load_tree_file(const char *filename, int *valid) {
    FILE *fptr;
    Tnode *root;
    int ch;

    *valid = 0;

    fptr = fopen(filename, "rb");
    if (fptr == NULL) {
        *valid = -1;
        return NULL;
    }

    // empty input is valid empty tree
    ch = fgetc(fptr);
    if (ch == EOF) {
        fclose(fptr);
        *valid = 1;
        return NULL;
    }
    ungetc(ch, fptr);

    *valid = 1;
    root = read_tree_preorder(fptr, valid);

    // clean up on failure
    if (*valid == 0) {
        free_tree(root);
        fclose(fptr);
        return NULL;
    }

    // reject trailing bytes
    ch = fgetc(fptr);
    if (ch != EOF) {
        *valid = 0;
        free_tree(root);
        root = NULL;
    }

    fclose(fptr);
    return root;
}

static int write_tree_preorder(FILE *fptr, Tnode *root) {
    int key;
    unsigned char branch;

    // empty subtree
    if (root == NULL) return 1;

    // write int key
    key = root->key;
    branch = 0;
    if (root->right != NULL) branch |= 1;
    if (root->left != NULL) branch |= 2;

    if (fwrite(&key, sizeof(int), 1, fptr) != 1) return 0;
    if (fwrite(&branch, sizeof(char), 1, fptr) != 1) return 0;

    if (!write_tree_preorder(fptr, root->left)) return 0;
    if (!write_tree_preorder(fptr, root->right)) return 0;
    return 1;
}

// write full tree file in preorder
int save_tree_file(const char *filename, Tnode *root) {
    FILE *fptr;
    int ok;

    fptr = fopen(filename, "wb");
    if (fptr == NULL) return 0;

    ok = write_tree_preorder(fptr, root);
    if (fclose(fptr) != 0) return 0;
    return ok;
}

int apply_ops_file(const char *filename, Tnode **root, int *status) {
    FILE *fptr;
    unsigned char record[sizeof(int) + sizeof(char)];
    int key;
    char op;
    size_t bytes_read;

    if (root == NULL || status == NULL) return 0;

    *status = 0;
    fptr = fopen(filename, "rb");
    if (fptr == NULL) {
        *status = -1;
        return 0;
    }

    for (;;) {
        // read one record
        bytes_read = fread(record, 1, sizeof(record), fptr);
        if (bytes_read == 0) {
            *status = feof(fptr) ? 1 : 0;
            break;
        }
        if (bytes_read != sizeof(record)) {
            *status = 0;
            break;
        }

        // unpack raw bytes into key and operation values
        memcpy(&key, record, sizeof(int));
        memcpy(&op, record + sizeof(int), sizeof(char));

        // apply each operation
        if (op == 'i') {
            if (!tree_insert(root, key)) {
                *status = 0;
                break;
            }
        } else if (op == 'd') {
            tree_delete(root, key);
        } else {
            *status = 0;
            break;
        }
    }

    if (fclose(fptr)) *status = 0;
    return (*status == 1);
}