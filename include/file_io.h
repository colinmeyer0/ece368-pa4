#include "hbt.h"

Tnode *load_tree_file(const char *filename, int *valid);
int save_tree_file(const char *filename, Tnode *root);
int apply_ops_file(const char *filename, Tnode **root, int *status);
