#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// blueprint for a binary tree node
typedef struct node {
    char data;
    struct node *l_child;
    struct node *r_child;
} __attribute__((packed)) node_s;

// Root node of the tree
node_s *__root = NULL;

void add(char data) {

    node_s *newnode = (node_s*)malloc(sizeof(node_s));
    if(!newnode) {
            printf("Memory allocation failed\n");
            return;
    }

    newnode->data = data;
    newnode->l_child = NULL;
    newnode->r_child = NULL;

    // root == NULL, root then points to node.
    if(!__root) {
        printf("Tree was not existing, creating new tree with root node: %c\n", data);
        __root = newnode;
    }

    //

}