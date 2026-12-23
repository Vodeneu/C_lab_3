#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int size_of_test[] = {100, 500, 1000, 5000, 10000};
    int number_of_test_values = sizeof(size_of_test) / sizeof(size_of_test[0]);
    srand(10);
    for(int i = 0; i < number_of_test_values; i++) {
        int current_size = size_of_test[i];
        char filename[15];          /*самое длинное название test_10000.txt 14 символов + '\0' = 15 байт*/
        snprintf(filename, sizeof(filename), "test_%d.txt", current_size);
        FILE *f = fopen(filename, "r+");
        if(!f) return -1;
        for(int j = 0; j < current_size; j++) {
            fprintf(f, "%d ", rand() % 100000);
        }
        fprintf(f, "\n");
        fclose(f);
        printf("Filled file '%s' (%d numbers)\n", filename, current_size);
    }
    return 0;
}