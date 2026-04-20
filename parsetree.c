#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include "parsetree.h"

/* Create a leaf node */
PTNode *pt_leaf(const char *label) {
    PTNode *n = (PTNode *)malloc(sizeof(PTNode));
    strncpy(n->label, label, MAX_LABEL - 1);
    n->label[MAX_LABEL - 1] = '\0';
    n->num_children = 0;
    for (int i = 0; i < MAX_CHILDREN; i++) n->children[i] = NULL;
    return n;
}

/* Create an internal node — pass child PTNode pointers, end with NULL */
PTNode *pt_node(const char *label, ...) {
    PTNode *n = pt_leaf(label);
    va_list args;
    va_start(args, label);
    while (n->num_children < MAX_CHILDREN) {
        PTNode *child = va_arg(args, PTNode *);
        if (child == NULL) break;
        n->children[n->num_children++] = child;
    }
    va_end(args);
    return n;
}

/*
 * Recursive pretty-printer.
 * prefix  : the string printed before this node's connector
 * is_last : whether this node is the last child of its parent
 *
 * Output looks like:
 *   Program
 *   └── FuncDef: main
 *       ├── Decl: int a
 *       ├── Assign: a = 5
 *       └── Return
 *           └── ID: a
 */
static void print_recursive(PTNode *node, const char *prefix, int is_last) {
    if (!node) return;

    /* connector: └── for last child, ├── for others */
    const char *connector = is_last ? "└── " : "├── ";
    printf("%s%s%s\n", prefix, connector, node->label);

    /* build prefix for children */
    char new_prefix[512];
    snprintf(new_prefix, sizeof(new_prefix), "%s%s",
             prefix, is_last ? "    " : "│   ");

    for (int i = 0; i < node->num_children; i++) {
        int child_is_last = (i == node->num_children - 1);
        print_recursive(node->children[i], new_prefix, child_is_last);
    }
}

/* Public entry point */
void pt_print(PTNode *root) {
    if (!root) return;
    printf("\n========== PARSE TREE ==========\n");
    printf("%s\n", root->label);
    for (int i = 0; i < root->num_children; i++) {
        int is_last = (i == root->num_children - 1);
        print_recursive(root->children[i], "", is_last);
    }
    printf("=================================\n\n");
}

/* Free the entire tree recursively */
void pt_free(PTNode *node) {
    if (!node) return;
    for (int i = 0; i < node->num_children; i++)
        pt_free(node->children[i]);
    free(node);
}
