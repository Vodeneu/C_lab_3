#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include "input.h"
#include "stack.h"

static int is_integer_number(const char *line) {
    if(!line || *line == '\0') return 0;
    const char *ch = line;
    if(*ch == '+' || *ch == '-') ch++;
    if(*ch == '\0') return 0;
    while(*ch) {
        if(!isdigit((unsigned char)*ch)) return 0;
        ch++;
    }
    return 1;
}

int parse_line(const char *line, Stack *s) {
    if (!line || !s) return -1;

    const char *ch = line;
    int count_added = 0;

    while (*ch) {
        while (*ch && isspace((unsigned char)*ch)) ch++;
        if (!*ch) break;

        const char *first_digit = ch;
        while (*ch && !isspace((unsigned char)*ch)) ch++;

        char local_array[12];                           /* INT_MIN = -2147483648 → 11 символов + '\0' = 12 байт */
        int len = (int)(ch - first_digit);
        if (len >= (int)sizeof(local_array)) return -1;

        for (int i = 0; i < len; i++) local_array[i] = first_digit[i];
        local_array[len] = '\0';

        if (!is_integer_number(local_array)) return -1;
        if (len > 11) return -1;                                  /*максимальная длинна инта 11 символов*/

        long value = strtol(local_array, NULL, 10);
        if (value < INT_MIN || value > INT_MAX) return -1;

        if (stack_push(s, (int)value) != 0) return -1;
        count_added++;
    }

    if (count_added == 0) return -1;
    return count_added;
}