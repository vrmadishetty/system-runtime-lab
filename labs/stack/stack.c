
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

typedef struct node {
    int data;
    struct node* next_node;
} __attribute__((packed)) node_s;

static node_s *__top = NULL;


void push(int data) {

    node_s *node = (node_s*)malloc(sizeof(node_s));
	
	if(!node) {
		printf("Memory allocation failed\n");
		return;
	}
	
	node->data = data;
	node->next_node = __top;
	__top = node;
	return;

}  

void print_stack() {
	for(node_s *n = __top; n != NULL; n = n->next_node) {
		printf("%d\n", n->data);
		printf("--\n");
	}
	return;
}


void peek(){
	
	if(!__top) {
		printf("stack is empty\n");
	}
	else {
		printf("top element: %d\n", __top->data);
	}
	return;
}


void pop() {

	node_s *victim;
	if(!__top) {
		printf("stack is empty\n");
	} else {
		printf("pop: %d\n", __top->data);
		victim = __top;
		__top = __top->next_node;
		free(victim);
	}
	return;
}