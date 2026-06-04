/* 
### **Task 3: Static Pool Management (Embedded Memory Safety)**
**Scenario:** In a safety-critical system, you are forbidden from using `malloc()`. You must manage a list of active "Events" using a pre-allocated static array of nodes.
*   **Goal:** Implement a "Get and Link" mechanism.
*   **Requirements:**
    1.  Define a static array `Node_t pool[MAX_NODES]`.
    2.  Maintain a `free_list` (a linked list of all currently unused nodes).
    3.  Write a function `Node_t* get_node_from_pool(void)` that removes a node from the `free_list` and returns it.
    4.  Write a function `void release_node_to_pool(Node_t *node)` that adds a finished node back to the `free_list`.
*/

#include <stdio.h>

#define MAX_NODES 100

typedef struct Node {
    int data;
    struct Node *next;
} Node_t;

static Node_t pool[MAX_NODES];  // Static pool of nodes
static Node_t *free_list = NULL;  // Pointer to the head of the free list

void initialize_pool() {
    for (int i = 0; i < MAX_NODES - 1; i++) {
        pool[i].next = &pool[i + 1];  // Link all nodes in the pool
    }
    pool[MAX_NODES - 1].next = NULL;  // Last node points to NULL
    free_list = &pool[0];  // Initialize free_list to point to the first node
}

Node_t* get_node_from_pool(void) {
    if (free_list == NULL) {
        return NULL;  // No more nodes available
    }
    Node_t *node = free_list;  // Get the first node from the free list
    free_list = free_list->next;  // Move the free list head to the next node
    node->next = NULL;  // Clear the next pointer of the allocated node
    return node;  // Return the allocated node
}

void release_node_to_pool(Node_t *node) {
    node->next = free_list;  // Point the released node to the current free list head
    free_list = node;  // Update the free list head to the released node
}

/*
    How it works:  
1.  We define a static array `pool` of `Node_t` structures to serve as our fixed-size memory pool.
2.  The `initialize_pool()` function links all nodes in the pool together to form the initial `free_list`.
3.  The `get_node_from_pool()` function checks if there are any nodes available in  the `free_list`. If there are, it removes the first node from the `free_list`, updates the head of the `free_list`, and returns the allocated node. If there are no nodes available, it returns NULL.
4.  The `release_node_to_pool(Node_t *node)` function takes a node that has been used and adds it back to the `free_list` by pointing its `next` to the current head of the `free_list` and then updating the head to this released node.
5.  This mechanism allows us to manage memory safely without using dynamic allocation, which is crucial in embedded systems where memory constraints and safety are paramount.
Example Usage:
initialize_pool();  // Initialize the pool before using it  
Node_t *event1 = get_node_from_pool();  // Get a node for an event
if (event1 != NULL) {
    event1->data = 42;  // Use the node for some data
    // ... process the event ...
    release_node_to_pool(event1);  // Release the node back to the pool when done
}

*/

