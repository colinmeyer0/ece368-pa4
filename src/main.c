#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file_io.h"
#include "tree.h"

int main(int argc, char *argv[]) {
    // evaluation mode
    if (strcmp(argv[1], "-e") == 0) {
        Tnode *root;
        int rc = EXIT_FAILURE;
        int is_valid = 0;
        int is_bst = 0;
        int is_balanced = 0;

        if (argc != 3) return EXIT_FAILURE;

        // load tree from preorder
        root = load_tree_file(argv[2], &is_valid);

        // do checks if input file is valid
        if (is_valid == 1) {
            rc = EXIT_SUCCESS;
            is_bst = tree_is_bst(root);
            is_balanced = tree_is_balanced(root);
        }

        printf("%d,%d,%d\n", is_valid, is_bst, is_balanced);
        free_tree(root);
        return rc;
    }

    // build mode
    if (strcmp(argv[1], "-b") == 0) {
        Tnode *root;
        int status;

        if (argc != 4) return EXIT_FAILURE;

        root = NULL;
        status = 0;

        // apply operation stream to tree
        apply_ops_file(argv[2], &root, &status);

        // input file open failure
        if (status == -1) {
            printf("-1\n");
            free_tree(root);
            return EXIT_FAILURE;
        }

        if (!save_tree_file(argv[3], root)) {
            printf("0\n");
            free_tree(root);
            return EXIT_FAILURE;
        }

        if (status == 0) {
            printf("0\n");
            free_tree(root);
            return EXIT_FAILURE;
        }

        // fully successful
        printf("1\n");
        free_tree(root);
        return EXIT_SUCCESS;
    }

    return EXIT_FAILURE;
}
