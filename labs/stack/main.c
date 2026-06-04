#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "stack.h"

int main() {
 
    
    push(10);
    push(20);
    push(30);
    push(40);
    push(50);

    print_stack();   
    peek();
    pop();
    print_stack();
    return 0;
}