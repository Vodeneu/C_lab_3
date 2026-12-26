#include "stack.h"
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

struct Stack {
    Node *top;
    int size;
};

Stack *stack_init(void) {
    Stack *s = malloc(sizeof(Stack));
    if(!s) return NULL;
    s->top = NULL;
    s->size = 0;
    return s;
}

int stack_push(Stack *s, int value) {
    if(!s) return -1;
    Node *node = malloc(sizeof(Node));
    if(!node) return -1;
    node->value = value;
    node->next = s->top;
    s->top = node;
    s->size++;
    return 0;
}

int stack_pop(Stack *s, int *out_value) {
    if(!s || !s->top) return -1;
    Node *node = s->top;
    if(out_value) *out_value = node->value;
    s->top = node->next;
    free(node);
    s->size--;
    return 0;
}

int stack_peek(const Stack *s, int *out_value) {
    if(!s || !s->top) return -1;
    const Node *node = s->top;
    if(out_value) *out_value = node->value;
    return 0;
}

int stack_size(const Stack *s) {
    return s ? s->size : 0;
}

int stack_is_empty(const Stack *s) {
    return !s || s->size == 0;
}

void stack_free(Stack *s) {
    if(!s) return;
    Node *node= s->top;
    while(node) {
        Node *next_node = node->next;
        free(node);
        node = next_node;
    }
    free(s);
}