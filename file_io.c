#include <stdio.h>
#include "file_io.h"
#include "stack.h"
#include "input.h"

int write_stack_to_file(const char *filename, Stack *s) {
    if(!filename || !s) return -1;
    FILE *f = fopen(filename, "w");
    if(!f) return -1;
    Stack *temporary_stack = stack_init();
    if(!temporary_stack) {
        fclose(f);
        return -1;
    }
    int value;
    while(stack_pop(s, &value) == 0) {
        if(stack_push(temporary_stack, value) != 0) {
            stack_free(temporary_stack);
            fclose(f);
            return -1;
        }
    }
    while(stack_pop(temporary_stack, &value) == 0) {
        fprintf(f, "%d ", value);
        if(stack_push(s, value) != 0) {
            stack_free(temporary_stack);
            fclose(f);
            return -1;
        }
    }
    fprintf(f, "\n");
    stack_free(temporary_stack);
    fclose(f);
    return 0;
}

int read_file_and_write_to_stack(const char *filename, Stack *s) {
    if(!filename || !s) return -1;
    FILE *f = fopen(filename, "r");
    if(!f) return -1;
    int all_numbers_in_stack = 0;
    char line[7000];
    while(fgets(line, sizeof(line), f)) {
        int num_added_num = parse_line(line, s);
        if(num_added_num < 0) {
            fclose(f);
            return -1;
        }
        all_numbers_in_stack += num_added_num;
    }
    fclose(f);
    return all_numbers_in_stack;
}