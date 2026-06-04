### **Stack Data Structure in Embedded Systems**

---

#### 1. What it is
```c
#define STACK_SIZE 10

typedef struct {
    uint8_t buffer[STACK_SIZE];
    int8_t top;
} Stack_t;

Stack_t my_stack = { .top = -1 };
```
A stack is a Last-In-First-Out (LIFO) data structure. In embedded systems, it is practically implemented as a fixed-size array combined with an index variable (`top`) that tracks the most recently added item.

---

#### 2. Why it is needed
```c
/* THE PROBLEM: Nested states overwrite each other */
uint8_t current_menu = 1;
void enter_submenu_bad(uint8_t new_menu) {
    current_menu = new_menu; /* Previous menu ID is lost forever */
}

/* THE SOLUTION: LIFO Stack preserves history for backtracking */
Stack_t menu_history = { .top = -1 };
void enter_submenu_good(uint8_t new_menu) {
    menu_history.buffer[++menu_history.top] = current_menu; /* Save where we came from */
    current_menu = new_menu;
}
```
Without a stack, backtracking through nested operations (like navigating an LCD menu or parsing hierarchical data) destroys previous states. A stack preserves the exact path of entry so it can be perfectly reversed.

---

#### 3. Where it is used
```c
/* Embedded Usage: Hardware Context Saving (RTOS architecture style) */
typedef struct {
    uint32_t r0_r3[4];
    uint32_t r12;
    uint32_t lr;
    uint32_t pc;
    uint32_t psr;
} ExceptionStackFrame_t;

void simulate_hardware_push(ExceptionStackFrame_t *stack_ptr, uint32_t current_pc) {
    /* The CPU hardware stack pushes context automatically upon entering an ISR */
    stack_ptr->pc = current_pc;
    stack_ptr->psr = 0x01000000; 
}
```
Every microcontroller relies on a hardware stack to store the Program Counter (PC) and CPU registers during interrupts or function calls. Software stacks emulate this behavior for managing state machines, evaluating math expressions, or parsing JSON/XML protocols.

---

#### 4. When to use it vs alternatives
```c
/* Stack: LIFO (Last-In, First-Out) - Backtracking */
uint8_t undo_action = stack.buffer[stack.top--]; /* Retrieves NEWEST item */

/* Queue: FIFO (First-In, First-Out) - Streaming */
uint8_t process_data = queue.buffer[queue.head];
queue.head = (queue.head + 1) % SIZE;            /* Retrieves OLDEST item */
```
Use a **Stack** when you need to undo actions, evaluate nested elements, or backtrack. Use a **Queue (Circular Buffer)** when you need to process a continuous stream of incoming data in the exact order it arrived.

---

#### 5. How it works internally (high level)
```c
typedef struct {
    uint32_t elements[8]; /* Offset 0, Size 32 bytes */
    int32_t top;          /* Offset 32, Size 4 bytes */
} InternalStack_t;

size_t size = sizeof(InternalStack_t); /* Evaluates to 36 bytes */
```
Internally, a software stack is a contiguous block of memory growing upwards in addresses. The `top` variable acts as the Stack Pointer. When `top` is `-1`, the stack is empty. Because `elements` (4-byte blocks) and `top` (4-byte integer) align perfectly, the compiler inserts zero padding.

---

#### 6. Important interview questions and answers
```c
bool push(Stack_t *s, uint8_t val) {
    if (s->top >= STACK_SIZE - 1) {
        return false; /* Prevent Stack Overflow */
    }
    s->buffer[++s->top] = val;
    return true;
}
```
**Q: What is a Stack Overflow and how do you prevent it in a software stack?**
*A: A stack overflow occurs when data is pushed past the boundaries of the allocated memory array, corrupting adjacent RAM. It is prevented by strictly checking if the `top` index has reached `STACK_SIZE - 1` before writing to the buffer.*

---

#### 7. Common beginner mistakes
```c
/* INCORRECT: Popping without bounds checking (Underflow) */
uint8_t pop_bad(Stack_t *s) {
    return s->buffer[s->top--]; /* If top is -1, accesses buffer[-1] -> RAM Corruption */
}

/* CORRECT: Safe popping via pass-by-pointer */
bool pop_good(Stack_t *s, uint8_t *out_val) {
    if (s->top < 0) return false; /* Prevent Underflow */
    
    *out_val = s->buffer[s->top--];
    return true;
}
```
Beginners often assume the stack contains data and pop directly. Accessing an array with index `-1` in C does not throw an exception; it silently reads/writes to adjacent memory. Always check for underflow (`top < 0`).

---

#### 8. Sample Syntax and Access Pattern (MANDATORY)
```c
#define MAX_DEPTH 5
typedef struct {
    uint16_t data[MAX_DEPTH];
    int8_t top;
} CallStack_t;

/* 1. Initialization */
CallStack_t cs = { .top = -1 };

/* 2. Push Pattern (Pre-increment) */
if (cs.top < MAX_DEPTH - 1) {
    cs.data[++cs.top] = 0x1234;
}

/* 3. Peek Pattern (View without removing) */
uint16_t current = 0;
if (cs.top >= 0) {
    current = cs.data[cs.top];
}

/* 4. Pop Pattern (Read and Post-decrement) */
uint16_t restored = 0;
if (cs.top >= 0) {
    restored = cs.data[cs.top--];
}

/* 5. Utility Status Checks */
bool is_empty = (cs.top == -1);
bool is_full  = (cs.top == (MAX_DEPTH - 1));
```
This is the complete, deterministic access pattern for a static stack: initialize to `-1`, pre-increment on push, post-decrement on pop, and strictly enforce memory boundaries.

---

#### 9. Create Markdown file content for `pattern_library`

```markdown
# Pattern: Stack (LIFO Buffer)

### Implementation
```c
#define STK_MAX 16
typedef struct {
    uint32_t buf[STK_MAX];
    int16_t top;
} LIFO_t;

void lifo_init(LIFO_t *stk) {
    stk->top = -1;
}

bool lifo_push(LIFO_t *stk, uint32_t item) {
    if (stk->top >= STK_MAX - 1) return false;
    stk->buf[++stk->top] = item;
    return true;
}

bool lifo_pop(LIFO_t *stk, uint32_t *item) {
    if (stk->top < 0) return false;
    *item = stk->buf[stk->top--];
    return true;
}
```

### Technical Notes
1. **Memory Allocation:** In safety-critical embedded systems, the `buf` array must be statically allocated. Avoid `malloc` to ensure deterministic execution.
2. **Pre vs Post Fix:** Standard C software stacks pre-increment on push (`++top`) and post-decrement on pop (`top--`). This matches the initialization of `top = -1`.
3. **Hardware Parallels:** The ARM Cortex-M architecture uses a "Full Descending" hardware stack, meaning the hardware Stack Pointer (SP) points to the last stored item and grows downwards in memory. The software stack above is "Full Ascending".
```

---

#### 10. Mental Model / Brain Tattoo
```c
/* Push: Put a plate on top */
cafeteria_stack[++top] = new_plate;

/* Pop: Take the top plate off */
plate_to_use = cafeteria_stack[top--];
```
**The Cafeteria Plate Dispenser**
A Stack is identical to a spring-loaded plate dispenser in a cafeteria. You can only add a plate to the very top (`++top`), physically pushing the older plates down. When you need a plate, you can only grab the one on the very top (`top--`). You cannot pull a plate from the middle or bottom without removing the ones above it first.