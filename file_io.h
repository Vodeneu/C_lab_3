#ifndef FILE_IO_H
#define FILE_IO_H

#include "stack.h"

int write_stack_to_file(const char *filename, Stack *s);
int read_file_and_write_to_stack(const char *filename, Stack *s);

#endif