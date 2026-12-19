#include <stdlib.h>
#include "sort.h"

static int insert_sorted(Stack *sorted_s, int x) {
    Stack *temporary_stack = stack_init();
    if(!temporary_stack) return -1;

    int top_value;
    while(stack_peek(sorted_s, &top_value) == 0 && top_value < x) {
        stack_pop(sorted_s, &top_value);
        if(stack_push(temporary_stack, top_value) != 0) {
            stack_free(temporary_stack);
            return -1;
        }
    }
    if(stack_push(sorted_s, x) != 0) {
        stack_free(temporary_stack);
        return -1;
    }
    while(stack_pop(temporary_stack, &top_value) == 0) {
        if(stack_push(sorted_s, top_value) != 0) {
            stack_free(temporary_stack);
            return -1;
        }
    }
    stack_free(temporary_stack);
    return 0;
}

int sort_insertion(Stack *s) {
    if(!s) return -1;
    Stack *sorted_s = stack_init();
    if(!sorted_s) return -1;
    int x;
    while (stack_pop(s, &x) == 0) {
        if (insert_sorted(sorted_s, x) != 0) {
            stack_free(sorted_s);
            return -1;
        }
    }
    while(stack_pop(sorted_s, &x) == 0) {
        if(stack_push(s, x) != 0) {
            stack_free(sorted_s);
            return -1;
        }
    }
    stack_free(sorted_s);
    return 0;
}

static int merger_of_two(Stack *first, Stack *second, Stack *result) {
    int top_of_first;
    int top_of_second;
    int are_first_elements = (stack_peek(first, &top_of_first) == 0);
    int are_second_elements = (stack_peek(second, &top_of_second) == 0);

    while (are_first_elements || are_second_elements) {
        if (are_first_elements && (!are_second_elements || top_of_first >= top_of_second)) {
            stack_pop(first, &top_of_first);
            if (stack_push(result, top_of_first) != 0) return -1;
            are_first_elements = (stack_peek(first, &top_of_first) == 0);
        } else {
            stack_pop(second, &top_of_second);
            if (stack_push(result, top_of_second) != 0) return -1;
            are_second_elements = (stack_peek(second, &top_of_second) == 0);
        }
    }
    Stack *temp1 = stack_init();
    Stack *temp2 = stack_init();
    if (!temp1 || !temp2) {
        stack_free(temp1);
        stack_free(temp2);
        return -1;
    }

    int value;
    while (stack_pop(result, &value) == 0) {
        if (stack_push(temp1, value) != 0) {
            stack_free(temp1);
            stack_free(temp2);
            return -1;
        }
    }
    while (stack_pop(temp1, &value) == 0) {
        if (stack_push(temp2, value) != 0) {
            stack_free(temp1);
            stack_free(temp2);
            return -1;
        }
    }
    while (stack_pop(temp2, &value) == 0) {
        if (stack_push(result, value) != 0) {
            stack_free(temp1);
            stack_free(temp2);
            return -1;
        }
    }

    stack_free(temp1);
    stack_free(temp2);
    return 0;
}

int sort_merge(Stack *s) {
    if (!s) return -1;
    if (stack_size(s) <= 1) return 0;

    Stack *first = stack_init();
    Stack *second = stack_init();
    if (!first || !second) {
        stack_free(first);
        stack_free(second);
        return -1;
    }

    int value;
    int odd = 0;
    while (stack_pop(s, &value) == 0) {
        if (odd == 0) {
            if (stack_push(first, value) != 0) {
                stack_free(first);
                stack_free(second);
                return -1;
            }
        } else {
            if (stack_push(second, value) != 0) {
                stack_free(first);
                stack_free(second);
                return -1;
            }
        }
        odd = 1 - odd;
    }

    if (sort_merge(first) != 0) {
        stack_free(first);
        stack_free(second);
        return -1;
    }
    if (sort_merge(second) != 0) {
        stack_free(first);
        stack_free(second);
        return -1;
    }

    if (merger_of_two(first, second, s) != 0) {
        stack_free(first);
        stack_free(second);
        return -1;
    }

    stack_free(first);
    stack_free(second);
    return 0;
}