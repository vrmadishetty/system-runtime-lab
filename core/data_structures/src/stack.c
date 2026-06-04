#include "stack.h"

void init_stack(Stack* stack) {
    stack->top = NULL;
}

int push(Stack* stack, int data) {
    StackNode* new_node = (StackNode*)malloc(sizeof(StackNode));
    if (new_node == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    new_node->data = data;
    new_node->next = stack->top; // New node points to the current top
    stack->top = new_node; // Update top to the new node
}