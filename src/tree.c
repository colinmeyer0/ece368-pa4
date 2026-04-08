#include <stdlib.h>

#include "tree.h"

static int max_int(int a, int b) {
    return (a > b) ? a : b;
}

static int clamp_balance(int value) {
    if (value < -2) return -2;
    if (value > 2) return 2;
    return value;
}

static int node_height(const Tnode *node) {
    if (node == NULL) return 0;
    return 1 + max_int(node_height(node->left), node_height(node->right));
}

static int node_balance_factor(const Tnode *node) {
    if (node == NULL) return 0;
    return node_height(node->left) - node_height(node->right);
}

static void refresh_balance(Tnode *node) {
    if (node == NULL) return;
    node->balance = clamp_balance(node_balance_factor(node));
}

// left rotation around node
static Tnode *rotate_left(Tnode *node) {
    Tnode *new_root;
    Tnode *middle;

    new_root = node->right;
    middle = new_root->left;
    new_root->left = node;
    node->right = middle;

    refresh_balance(node);
    refresh_balance(new_root);
    return new_root;
}

// right rotation around node
static Tnode *rotate_right(Tnode *node) {
    Tnode *new_root;
    Tnode *middle;

    new_root = node->left;
    middle = new_root->right;
    new_root->right = node;
    node->left = middle;

    refresh_balance(node);
    refresh_balance(new_root);
    return new_root;
}

static Tnode *rebalance_node(Tnode *node) {
    int balance;

    if (node == NULL) return NULL;

    balance = node_balance_factor(node); // get current balance
    
    // handle balancing cases
    if (balance > 1) {
        if (node_balance_factor(node->left) < 0) {
            node->left = rotate_left(node->left);
        }
        node = rotate_right(node);
    }
    else if (balance < -1) {
        if (node_balance_factor(node->right) > 0) {
            node->right = rotate_right(node->right);
        }
        node = rotate_left(node);
    }
    else {
        refresh_balance(node);
    }

    return node;
}

static Tnode *insert_recursive(Tnode *node, int key, int *ok) {
    if (node == NULL) {
        node = malloc(sizeof(*node));
        if (node == NULL) {
            *ok = 0;
            return NULL;
        }
        node->key = key;
        node->balance = 0;
        node->left = NULL;
        node->right = NULL;
        return node;
    }

    if (key <= node->key) {
        node->left = insert_recursive(node->left, key, ok);
    } else {
        node->right = insert_recursive(node->right, key, ok);
    }

    if (*ok == 0) return node;
    return rebalance_node(node);
}

// remove and return max node from a subtree
static Tnode *delete_max_node(Tnode *node, int *max_key) {
    Tnode *left_subtree;

    if (node == NULL) return NULL;
    if (node->right == NULL) {
        *max_key = node->key;
        left_subtree = node->left;
        free(node);
        return left_subtree;
    }

    node->right = delete_max_node(node->right, max_key);
    return rebalance_node(node);
}

// bst delete with predecessor swap for nodes with two children
static Tnode *delete_recursive(Tnode *node, int key) {
    Tnode *replacement;
    int predecessor_key;

    if (node == NULL) return NULL;

    if (key < node->key) {
        node->left = delete_recursive(node->left, key);
    }
    else if (key > node->key) {
        node->right = delete_recursive(node->right, key);
    }
    else {
        if (node->left == NULL || node->right == NULL) {
            replacement = (node->left != NULL) ? node->left : node->right;
            free(node);
            return replacement;
        }

        // predecessor is max key in left subtree
        predecessor_key = node->key;
        node->left = delete_max_node(node->left, &predecessor_key);
        node->key = predecessor_key;
    }

    return rebalance_node(node);
}

// inorder traversal must be increasing for bst
static int bst_inorder(const Tnode *node, int *has_prev, int *prev_key) {
    if (node == NULL) return 1;

    if (!bst_inorder(node->left, has_prev, prev_key)) return 0;
    if (*has_prev && node->key < *prev_key) return 0;

    *has_prev = 1;
    *prev_key = node->key;

    return bst_inorder(node->right, has_prev, prev_key);
}

// return subtree height while checking balance at each node
static int balanced_height(const Tnode *node, int *height) {
    int left_height;
    int right_height;

    if (node == NULL) {
        *height = 0;
        return 1;
    }

    if (!balanced_height(node->left, &left_height)) return 0;
    if (!balanced_height(node->right, &right_height)) return 0;
    if (abs(left_height - right_height) > 1) return 0;

    *height = 1 + max_int(left_height, right_height);
    return 1;
}

void free_tree(Tnode *root) {
    if (root == NULL) return;

    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

int tree_insert(Tnode **root, int key) {
    int ok;

    if (root == NULL) return 0;

    ok = 1;
    *root = insert_recursive(*root, key, &ok);
    return ok;
}

void tree_delete(Tnode **root, int key) {
    if (root == NULL) return;
    *root = delete_recursive(*root, key);
}

int tree_is_bst(Tnode *root) {
    int has_prev;
    int prev_key;

    has_prev = 0;
    prev_key = 0;
    return bst_inorder(root, &has_prev, &prev_key);
}

int tree_is_balanced(Tnode *root) {
    int height;

    height = 0;
    return balanced_height(root, &height);
}
