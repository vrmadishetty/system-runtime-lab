#ifndef STACK_H
#define STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>


/* Embedded Systems Stack Implementation */
#define ADDR_STACK_SZIE 32

/* 
 * StackNode represents a single element (node) in the stack.
 * This is a linked-list-based stack implementation.
 */

typedef struct {
    uint32_t addresses[ADDR_STACK_SZIE]; // data stored in the stack node
    int8_t top; // Pointer to the next node (below current node)
} AddrStack_t;


AddrStack_t 

/* 
 * Stack structure.
 * Holds a pointer to the top of the stack.
 */
typedef struct Stack {
    AddrStack_t* top; // Points to the top-most stack node
} Stack;


/* 
 * Initializes the stack.
 * Sets the top pointer to NULL (empty stack).
 */
int init_stack(Stack* stack);


/* 
 * Pushes a new value onto the stack.
 * Allocates a new StackNode and updates the top pointer.
 */
void push(Stack* stack, uint32_t address);  


/* 
 * Pops the top value from the stack.
 * Removes the top node and returns its data.
 */
int pop(Stack* stack);


/* 
 * Returns the value at the top of the stack
 * without removing it.
 */
int peek(Stack* stack);


/* 
 * Checks whether the stack is empty.
 * Returns non-zero if empty, zero otherwise.
 */
int is_empty(Stack* stack);


/* 
 * Frees all nodes in the stack.
 * Used to clean up dynamically allocated memory.
 */
void free_stack(Stack* stack);

#endif // STACK_H   