#include <stdlib.h>

#include "tree.h"

// helper for balance checks
static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

// rotate subtree left around current root
static Tnode *rotate_left(Tnode *node) {
    Tnode *new_root;
    Tnode *middle;

    new_root = node->right;
    middle = new_root->left;
    new_root->left = node;
    node->right = middle;
    return new_root;
}

// rotate subtree right around current root
static Tnode *rotate_right(Tnode *node) {
    Tnode *new_root;
    Tnode *middle;

    new_root = node->left;
    middle = new_root->right;
    new_root->right = node;
    node->left = middle;
    return new_root;
}

// fix left heavy case after insert
static Tnode *rebalance_after_insert_left(Tnode *node) {
    Tnode *left;
    Tnode *pivot;
    int pivot_balance;

    left = node->left;
    // left left case
    if (left->balance >= 0) {
        node = rotate_right(node);
        node->balance = 0;
        node->right->balance = 0;
        return node;
    }

    // left right case
    pivot = left->right;
    pivot_balance = pivot->balance;

    node->left = rotate_left(left);
    node = rotate_right(node);

    // set balances from pivot state before rotation
    node->balance = 0;
    if (pivot_balance == 1) {
        node->right->balance = -1;
        node->left->balance = 0;
    }
    else if (pivot_balance == -1) {
        node->right->balance = 0;
        node->left->balance = 1;
    }
    else {
        node->right->balance = 0;
        node->left->balance = 0;
    }

    return node;
}

// fix right heavy case after insert
static Tnode *rebalance_after_insert_right(Tnode *node) {
    Tnode *right;
    Tnode *pivot;
    int pivot_balance;

    right = node->right;
    // right right case
    if (right->balance <= 0) {
        node = rotate_left(node);
        node->balance = 0;
        node->left->balance = 0;
        return node;
    }

    // right left case
    pivot = right->left;
    pivot_balance = pivot->balance;

    node->right = rotate_right(right);
    node = rotate_left(node);

    // set balances from pivot state before rotation
    node->balance = 0;
    if (pivot_balance == -1) {
        node->left->balance = 1;
        node->right->balance = 0;
    }
    else if (pivot_balance == 1) {
        node->left->balance = 0;
        node->right->balance = -1;
    }
    else {
        node->left->balance = 0;
        node->right->balance = 0;
    }

    return node;
}

// insert key and check if subtree height grew
static Tnode *insert_recursive(Tnode *node, int key, int *ok, int *grew) {
    int child_grew;

    if (node == NULL) {
        // create new leaf
        node = malloc(sizeof(*node));
        if (node == NULL) {
            *ok = 0;
            *grew = 0;
            return NULL;
        }

        node->key = key;
        node->balance = 0;
        node->left = NULL;
        node->right = NULL;
        *grew = 1;
        return node;
    }

    // duplicates go to the left
    if (key <= node->key) {
        node->left = insert_recursive(node->left, key, ok, &child_grew);
        if (*ok == 0) {
            *grew = 0;
            return node;
        }
        // stop if child height did not change
        if (child_grew == 0) {
            *grew = 0;
            return node;
        }

        // left side got taller
        node->balance += 1;
        if (node->balance == 0) {
            *grew = 0;
        }
        else if (node->balance == 1) {
            *grew = 1;
        }
        else {
            node = rebalance_after_insert_left(node);
            *grew = 0;
        }
    }
    else {
        // insert on right side
        node->right = insert_recursive(node->right, key, ok, &child_grew);
        if (*ok == 0) {
            *grew = 0;
            return node;
        }
        // stop if child height did not change
        if (child_grew == 0) {
            *grew = 0;
            return node;
        }

        // right side got taller
        node->balance -= 1;
        if (node->balance == 0) {
            *grew = 0;
        }
        else if (node->balance == -1) {
            *grew = 1;
        }
        else {
            node = rebalance_after_insert_right(node);
            *grew = 0;
        }
    }

    return node;
}

// handle cases after left side got shorter
static Tnode *rebalance_after_left_shrink(Tnode *node, int *shrunk) {
    Tnode *right;
    Tnode *pivot;
    int right_balance;
    int pivot_balance;

    // left shrink can make this node right heavy
    if (node->balance == -1) {
        *shrunk = 0;
        return node;
    }
    if (node->balance == 0) {
        *shrunk = 1;
        return node;
    }

    right = node->right;
    right_balance = right->balance;

    // rotate once if right right or even case
    if (right_balance <= 0) {
        node = rotate_left(node);
        if (right_balance == 0) {
            node->balance = 1;
            node->left->balance = -1;
            *shrunk = 0;
        }
        else {
            node->balance = 0;
            node->left->balance = 0;
            *shrunk = 1;
        }
        return node;
    }

    // rotate twice for right left case
    pivot = right->left;
    pivot_balance = pivot->balance;

    node->right = rotate_right(right);
    node = rotate_left(node);

    // set balances from pivot state before rotation
    node->balance = 0;
    if (pivot_balance == -1) {
        node->left->balance = 1;
        node->right->balance = 0;
    }
    else if (pivot_balance == 1) {
        node->left->balance = 0;
        node->right->balance = -1;
    }
    else {
        node->left->balance = 0;
        node->right->balance = 0;
    }

    *shrunk = 1;
    return node;
}

// handle cases after right side got shorter
static Tnode *rebalance_after_right_shrink(Tnode *node, int *shrunk) {
    Tnode *left;
    Tnode *pivot;
    int left_balance;
    int pivot_balance;

    // right shrink can make this node left heavy
    if (node->balance == 1) {
        *shrunk = 0;
        return node;
    }
    if (node->balance == 0) {
        *shrunk = 1;
        return node;
    }

    left = node->left;
    left_balance = left->balance;

    // rotate once if left left or even case
    if (left_balance >= 0) {
        node = rotate_right(node);
        if (left_balance == 0) {
            node->balance = -1;
            node->right->balance = 1;
            *shrunk = 0;
        }
        else {
            node->balance = 0;
            node->right->balance = 0;
            *shrunk = 1;
        }
        return node;
    }

    // rotate twice for left right case
    pivot = left->right;
    pivot_balance = pivot->balance;

    node->left = rotate_left(left);
    node = rotate_right(node);

    // set balances from pivot state before rotation
    node->balance = 0;
    if (pivot_balance == 1) {
        node->right->balance = -1;
        node->left->balance = 0;
    }
    else if (pivot_balance == -1) {
        node->right->balance = 0;
        node->left->balance = 1;
    }
    else {
        node->right->balance = 0;
        node->left->balance = 0;
    }

    *shrunk = 1;
    return node;
}

// remove max key from a subtree for deleting predecessor
static Tnode *delete_max_node(Tnode *node, int *max_key, int *shrunk) {
    int child_shrunk;
    Tnode *left_subtree;

    if (node == NULL) return NULL;
    // rightmost node holds max key
    if (node->right == NULL) {
        *max_key = node->key;
        left_subtree = node->left;
        free(node);
        *shrunk = 1;
        return left_subtree;
    }

    // keep walking right until max is removed
    node->right = delete_max_node(node->right, max_key, &child_shrunk);
    if (child_shrunk == 0) {
        *shrunk = 0;
        return node;
    }

    // right child got shorter after removal
    node->balance += 1;
    return rebalance_after_right_shrink(node, shrunk);
}

// delete key and check if subtree height shrunk
static Tnode *delete_recursive(Tnode *node, int key, int *shrunk) {
    Tnode *replacement;
    int predecessor_key;
    int child_shrunk;

    if (node == NULL) {
        // key not found
        *shrunk = 0;
        return NULL;
    }

    // search down the left side
    if (key < node->key) {
        node->left = delete_recursive(node->left, key, &child_shrunk);
        if (child_shrunk == 0) {
            *shrunk = 0;
            return node;
        }

        node->balance -= 1;
        return rebalance_after_left_shrink(node, shrunk);
    }
    // search down the right side
    else if (key > node->key) {
        node->right = delete_recursive(node->right, key, &child_shrunk);
        if (child_shrunk == 0) {
            *shrunk = 0;
            return node;
        }

        node->balance += 1;
        return rebalance_after_right_shrink(node, shrunk);
    }
    else {
        // remove node with 0 or 1 child directly
        if (node->left == NULL || node->right == NULL) {
            replacement = (node->left != NULL) ? node->left : node->right;
            free(node);
            *shrunk = 1;
            return replacement;
        }

        // replace with immediate predecessor from left subtree
        predecessor_key = node->key;
        node->left = delete_max_node(node->left, &predecessor_key, &child_shrunk);
        node->key = predecessor_key;

        if (child_shrunk == 0) {
            *shrunk = 0;
            return node;
        }

        node->balance -= 1;
        return rebalance_after_left_shrink(node, shrunk);
    }
}

// inorder check for BST
static int bst_inorder(const Tnode *node, int *has_prev, int *prev_key) {
    if (node == NULL) return 1;

    // left then node then right
    if (!bst_inorder(node->left, has_prev, prev_key)) return 0;
    if (*has_prev && node->key < *prev_key) return 0;

    *has_prev = 1;
    *prev_key = node->key;

    return bst_inorder(node->right, has_prev, prev_key);
}

// check height balance and returning subtree height
static int balanced_height(const Tnode *node, int *height) {
    int left_height;
    int right_height;

    if (node == NULL) {
        // empty subtree has height 0
        *height = 0;
        return 1;
    }

    // check both sides first
    if (!balanced_height(node->left, &left_height)) return 0;
    if (!balanced_height(node->right, &right_height)) return 0;
    if (abs(left_height - right_height) > 1) return 0;

    // report height back to parent
    *height = 1 + max_int(left_height, right_height);
    return 1;
}

// free every node in postorder
void free_tree(Tnode *root) {
    if (root == NULL) return;

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

// public insert
int tree_insert(Tnode **root, int key) {
    int grew;
    int ok;

    if (root == NULL) return 0;

    // run recursive insert and return alloc status
    ok = 1;
    grew = 0;
    *root = insert_recursive(*root, key, &ok, &grew);
    return ok;
}

// public delete
void tree_delete(Tnode **root, int key) {
    int shrunk;

    if (root == NULL) return;
    shrunk = 0;
    *root = delete_recursive(*root, key, &shrunk);
}

// public BST check
int tree_is_bst(Tnode *root) {
    int has_prev;
    int prev_key;

    // start inorder tracking state
    has_prev = 0;
    prev_key = 0;
    return bst_inorder(root, &has_prev, &prev_key);
}

// public balance check
int tree_is_balanced(Tnode *root) {
    int height;

    // return 1 only if every subtree is balanced
    height = 0;
    return balanced_height(root, &height);
}
