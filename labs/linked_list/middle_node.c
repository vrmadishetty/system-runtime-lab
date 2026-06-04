/*
**Scenario:** You are managing a queue of data packets in a buffer. You need to find the middle packet to perform a specific diagnostic check.
*   **Goal:** Write a function `Node_t* find_middle(Node_t *head)`.
*   **Requirements:**
    1.  Find the middle node in **exactly one pass** through the list.
    2.  You are **not allowed** to count the nodes first and then loop again.
    3.  If the list has an even number of nodes, return the second of the two middle nodes.
    *   *Hint:* Think about using two pointers moving at different speeds.
*/

#include <stdio.h>

Node_t* find_middle(Node_t *head) {
	Node_t *fastptr = head;
	Node_t *slowptr = head;
	
	while (fastptr != NULL && fastptr->next != NULL) {
		// move the fast pointer by two nodes
		fastptr = fastptr->next->next;
		
		// move slow pointer by one node
		slowptr = slowptr->next;
	}

	return slowptr;
}

/*
    How it works:
1.  We initialize two pointers, `fastptr` and `slowptr`, both starting at the head of the list.
2.  We enter a loop that continues as long as `fastptr` is not NULL and `fastptr->next` is not NULL:
    -   We move `fastptr` two nodes ahead (`fastptr = fastptr->next->next`).
    -   We move `slowptr` one node ahead (`slowptr = slowptr->next`).
3.  When the loop exits, `slowptr` will be pointing to the middle node of the list.
4.  If the list has an even number of nodes, `slowptr` will point to the second of the two middle nodes, as required by the problem statement.
Example:
Original List: 1 -> 2 -> 3 -> 4 -> NULL
After first iteration:
    fastptr = 3, slowptr = 2
After second iteration:
    fastptr = NULL, slowptr = 3
Original List: 1 -> 2 -> 3 -> NULL
After first iteration:  
    fastptr = NULL, slowptr = 2  
In both cases, the function correctly identifies the middle node according to the specified requirements.
 
*/