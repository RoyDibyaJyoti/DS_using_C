#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 4

// Stack structure
typedef struct {
    int *data;          // Pointer to stack array
    int top;            // Index of top element
    int capacity;       // Current capacity
} Stack;

// Function Prototypes
Stack* createStack();
void push(Stack *stack, int value);
int pop(Stack *stack);
int peek(Stack *stack);
int isEmpty(Stack *stack);
int isFull(Stack *stack);
int size(Stack *stack);
void resize(Stack *stack);
void clear(Stack *stack);
void destroyStack(Stack *stack);

// Create Stack
Stack* createStack() {
    Stack *stack = (Stack*)malloc(sizeof(Stack));
    if (!stack) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }

    stack->capacity = INITIAL_CAPACITY;
    stack->top = -1;
    stack->data = (int*)malloc(stack->capacity * sizeof(int));

    if (!stack->data) {
        printf("Memory allocation failed!\n");
        free(stack);
        exit(EXIT_FAILURE);
    }

    return stack;
}

// Resize Stack (Double Capacity)
void resize(Stack *stack) {
    stack->capacity *= 2;
    int *newData = (int*)realloc(stack->data, stack->capacity * sizeof(int));
    
    if (!newData) {
        printf("Reallocation failed!\n");
        destroyStack(stack);
        exit(EXIT_FAILURE);
    }

    stack->data = newData;
}

// Push Element
void push(Stack *stack, int value) {
    if (isFull(stack)) {
        resize(stack);
    }
    stack->data[++stack->top] = value;
}

// Pop Element
int pop(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow!\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[stack->top--];
}

// Peek Top Element
int peek(Stack *stack) {
    if (isEmpty(stack)) {
        printf("Stack is Empty!\n");
        exit(EXIT_FAILURE);
    }
    return stack->data[stack->top];
}

// Check if Empty
int isEmpty(Stack *stack) {
    return stack->top == -1;
}

// Check if Full
int isFull(Stack *stack) {
    return stack->top == stack->capacity - 1;
}

// Get Current Size
int size(Stack *stack) {
    return stack->top + 1;
}

// Clear Stack
void clear(Stack *stack) {
    stack->top = -1;
}

// Destroy Stack
void destroyStack(Stack *stack) {
    free(stack->data);
    free(stack);
}

// Demonstration
int main() {
    Stack *stack = createStack();

    printf("Pushing elements...\n");
    for (int i = 1; i <= 10; i++) {
        push(stack, i * 10);
        printf("Pushed: %d | Size: %d | Capacity: %d\n", 
               i * 10, size(stack), stack->capacity);
    }

    printf("\nTop element: %d\n", peek(stack));

    printf("\nPopping elements...\n");
    while (!isEmpty(stack)) {
        printf("Popped: %d\n", pop(stack));
    }

    destroyStack(stack);
    return 0;
}
