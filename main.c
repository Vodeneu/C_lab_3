#include <stdio.h>
#include <string.h>
#include "stack.h"
#include "input.h"
#include "file_io.h"
#include "sort.h"

static int stack_print(Stack *s) {
    Stack *temporary_stack = stack_init();
    if (!temporary_stack) return -1;

    int value;
    while (stack_pop(s, &value) == 0) {
        if (stack_push(temporary_stack, value) != 0) {
            stack_free(temporary_stack);
            return -1;
        }
    }
    while (stack_pop(temporary_stack, &value) == 0) {
        printf("%d ", value);
        if (stack_push(s, value) != 0) {
            stack_free(temporary_stack);
            return -1;
        }
    }
    printf("\n");
    stack_free(temporary_stack);
    return 0;
}

static int first_user_interactive(void) {
    printf("To work with sequence please enter the numbers separated by spaces: ");
    char line[100];
    if (!fgets(line, sizeof(line), stdin)) return -1;

    Stack *s = stack_init();
    if (!s) return -1;

    if (parse_line(line, s) < 0) {
        printf("ERROR! The string cannot be parsed\n");
        stack_free(s);
        return -1;
    }
    if (write_stack_to_file("data.txt", s) != 0) {
        printf("ERROR! The sequence can not be written to a file\n");
        stack_free(s);
        return -1;
    }
    if (sort_insertion(s) != 0) {
        printf("ERROR! The sequence can not be sorted\n");
        stack_free(s);
        return -1;
    }
    if (write_stack_to_file("data_sorted.txt", s) != 0) {
        printf("ERROR! The sorted sequence can not be written to a file\n");
        stack_free(s);
        return -1;
    }

    printf("Original sequence was written to a file 'data.txt'\n");
    printf("Sorted sequence was written to a file 'data_sorted.txt'\n");

    stack_free(s);
    return 0;
}

static int second_user_interactive(const char *filename) {
    Stack *s = stack_init();
    if (!s) return -1;

    int all_numbers_in_stack = read_file_and_write_to_stack(filename, s);
    if (all_numbers_in_stack < 0) {
        printf("ERROR! The file cannot be read\n");
        stack_free(s);
        return -1;
    }

    printf("The previous row (%d numbers): ", all_numbers_in_stack);

    Stack *temporary_stack = stack_init();
    if (!temporary_stack) {
        stack_free(s);
        return -1;
    }

    int value;
    while (stack_pop(s, &value) == 0) {
        if (stack_push(temporary_stack, value) != 0) {
            stack_free(temporary_stack);
            stack_free(s);
            return -1;
        }
    }
    while (stack_pop(temporary_stack, &value) == 0) {
        printf("%d ", value);
        if (stack_push(s, value) != 0) {
            stack_free(temporary_stack);
            stack_free(s);
            return -1;
        }
    }
    printf("\n");
    stack_free(temporary_stack);

    if (sort_merge(s) != 0) {
        printf("ERROR! The sequence can not be sorted\n");
        stack_free(s);
        return -1;
    }

    printf("Sorted sequence: ");
    stack_print(s);

    stack_free(s);
    return 0;
}

int main(int argc, char *argv[]) {
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return second_user_interactive(argv[2]) == 0 ? 0 : 1;
    }
    int do_continue;
    do {
        first_user_interactive();
        printf("Do you want to enter another sequence? Enter 0 if no and 1 if yes: ");
        if (scanf(" %d", &do_continue) != 1) {
            while (getchar() != '\n' && !feof(stdin));
            break;
        }
        while (getchar() != '\n' && !feof(stdin));
    } while (do_continue == 1);

    return 0;
}