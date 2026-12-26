#include "stack.h"
#include <stdlib.h>

struct Stack {
    int *data;
    int size;
    int capacity;
};

Stack *stack_init(void) {
    Stack *s = malloc(sizeof(Stack));
    if(!s) return NULL;
    s->capacity = 16;
    s->size = 0;
    s->data = malloc(sizeof(int)*(s->capacity));
    if (!s->data) {
        free(s);
        return NULL;
    }
    return s;
}

int stack_push(Stack *s, int value) {
    if(!s) return -1;
    if(s->size == s->capacity) {
        int new_capacity = s->capacity*2;
        int *new_data = realloc(s->data, sizeof(int)*new_capacity);
        if(!new_data) return -1;
        s->data = new_data;
        s->capacity = new_capacity;
    }
    s->data[s->size] = value;
    s->size++;
    return 0;
}

int stack_pop(Stack *s, int *out_value) {
    if(!s || s->size == 0) return -1;
    s->size--;
    if(out_value) *out_value = s->data[s->size];
    return 0;
}

int stack_peek(const Stack *s, int *out_value) {
    if(!s || s->size == 0) return -1;
    if(out_value) *out_value = s->data[s->size-1];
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
    free(s->data);
    free(s);
}