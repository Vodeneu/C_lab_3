#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "stack.h"
#include "file_io.h"
#include "sort.h"

static Stack *copy_stack(Stack *s) {
    Stack *destination = stack_init();
    if(!destination) return NULL;
    Stack *temporary_stack = stack_init();
    if(!temporary_stack) {
        stack_free(destination);
        return NULL;
    }
    int value;
    while(stack_pop(s, &value) == 0) {
        if(stack_push(temporary_stack, value) != 0) {
            stack_free(temporary_stack);
            stack_free(destination);
            return NULL;
        }
    }
    while(stack_pop(temporary_stack, &value) == 0) {
        if(stack_push(s, value) != 0) {
            stack_free(temporary_stack);
            stack_free(destination);
            return NULL;
        }
        if(stack_push(destination, value) != 0) {
            stack_free(temporary_stack);
            stack_free(destination);
            return NULL;
        }
    }
    stack_free(temporary_stack);
    return destination;
}

static double time_measurement(int (*type_of_sort)(Stack *), Stack *s) {
    clock_t start = clock();
    int sorting = type_of_sort(s);
    clock_t finish = clock();
    if(sorting != 0) return -1.0;
    return (double)(finish-start) / CLOCKS_PER_SEC;
}

int main(void) {
    int size_of_test[] = {100, 500, 1000, 5000, 10000};
    int number_of_test_values = sizeof(size_of_test) / sizeof(size_of_test[0]);

    FILE *results = fopen("results.csv", "w");
    if(!results) return -1;
    fprintf(results, "size,insertion_sec,merge_sec\n");

    printf("%-8s %-15s %-15s\n\n", "N", "insertion (s)", "merge (s)");

    for(int i = 0; i < number_of_test_values; i++) {
        int current_size = size_of_test[i];
        char filename[15];
        snprintf(filename, sizeof(filename), "test_%d.txt", current_size);
        Stack *s = stack_init();
        if(!s) continue;
        if(read_file_and_write_to_stack(filename, s) < 0) {
            stack_free(s);
            continue;
        }
        Stack *s_insertion = copy_stack(s);
        Stack *s_merge = copy_stack(s);
        if(!s_insertion || !s_merge) {
            stack_free(s_insertion);
            stack_free(s_merge);
            stack_free(s);
            continue;
        }
        double time_insertion = time_measurement(sort_insertion, s_insertion);
        double time_merge = time_measurement(sort_merge, s_merge);
        printf("%-8d %-15.6f %-15.6f\n", current_size, time_insertion, time_merge);
        fprintf(results, "%d,%.6f,%.6f\n", current_size, time_insertion, time_merge);

        stack_free(s_insertion);
        stack_free(s_merge);
        stack_free(s);
    }
    fclose(results);
    return 0;
}