#include "hbt.h"

void free_tree(Tnode *root);
int tree_insert(Tnode **root, int key);
void tree_delete(Tnode **root, int key);
int tree_is_bst(Tnode *root);
int tree_is_balanced(Tnode *root);