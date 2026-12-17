#include <stdio.h>
#include "stack.h"
#include "input.h"

int main(void) {
    Stack *s = stack_init();
    if (!s) {
        printf("stack_init failed\n");
        return 1;
    }

    int n = parse_line("5 3 8 1 9", s);
    if (n < 0) {
        printf("parse error\n");
        stack_free(s);
        return 1;
    }

    printf("Added: %d\n", n);

    int v;
    while (stack_pop(s, &v) == 0)
        printf("%d ", v);
    printf("\n");

    stack_free(s);
    return 0;
}