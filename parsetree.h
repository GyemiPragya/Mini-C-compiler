#ifndef PARSETREE_H
#define PARSETREE_H

#define MAX_CHILDREN 64
#define MAX_LABEL    64

/* A single node in the parse tree */
typedef struct PTNode {
    char label[MAX_LABEL];        /* e.g. "Program", "if", "a+b", "5" */
    struct PTNode *children[MAX_CHILDREN];
    int num_children;
} PTNode;

/* Create a new leaf node (no children) */
PTNode *pt_leaf(const char *label);

/* Create an internal node with up to 8 children (pass NULL to stop) */
PTNode *pt_node(const char *label, ...);

/* Print the tree to stdout with ASCII art */
void pt_print(PTNode *root);

/* Free the entire tree */
void pt_free(PTNode *root);

#endif /* PARSETREE_H */
