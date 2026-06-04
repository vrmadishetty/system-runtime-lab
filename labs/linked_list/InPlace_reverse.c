#include <stdio.h>

/*
### **Task 1: The "In-Place" Reverse (Pointer Manipulation)**
**Scenario:** You have a singly linked list of sensor logs. Due to a change in requirements, you need to process them in reverse order (Last-In-First-Out).
*   **Goal:** Write a function `void reverse_list(Node_t **head)`.
*   **Requirements:**
    1.  Reverse the entire list **in-place** (do not create new nodes or use extra arrays).
    2.  Update the original `head` pointer to point to the new first node.
    3.  Handle empty lists or single-node lists safely.
*/

typedef struct Node {
    int data;
    struct Node *next;
} Node_t;

void reverse_list(Node_t **head)
{
    if (head == NULL || *head == NULL || (*head)->next == NULL) {
        return;  // empty or single-node list → nothing to do
    }

    Node_t *prev = NULL;
    Node_t *curr = *head;
    Node_t *next = NULL;

    while (curr != NULL) {
        next = curr->next;   // store next node
        curr->next = prev;   // reverse link
        prev = curr;         // move prev forward
        curr = next;         // move curr forward
    }

    *head = prev;  // update head to new first node
}

/*
    How it works:
1.  We initialize three pointers: `prev` (to keep track of the previous node), `curr` (to traverse the list), and `next` (to temporarily store the next node).
2.  We loop through the list until `curr` becomes NULL:
    -   We store the next node (`next = curr->next`).
    -   We reverse the current node's link (`curr->next = prev`).
    -   We move `prev` and `curr` one step forward. 
3.  After the loop, `prev` will be pointing to the new head of the reversed list, so we update the original `head` pointer to point to it.
4.  The function handles edge cases by checking if the list is empty or has only one node at the beginning, in which case it simply returns without making any changes.

At each step:
    prev <- curr <- next
we flip this link:
    curr->next = prev

Example:
Original List: 1 -> 2 -> 3 -> NULL
After first iteration:
    prev = 1, curr = 2, next = 3
    List becomes: 1 <- 2 -> 3 -> NULL
After second iteration:
    prev = 2, curr = 3, next = NULL
    List becomes: 1 <- 2 <- 3 -> NULL
After third iteration:
    prev = 3, curr = NULL
    List becomes: 1 <- 2 <- 3 -> NULL (fully reversed)

*/