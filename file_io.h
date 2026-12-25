#ifndef FILE_IO_H
#define FILE_IO_H

#include "dek.h"

int parse_int(const char *token, int *value);

Deque *read_deque_from_stdin(void);
Deque *read_deque_from_file(const char *filename);

int write_deque_to_file(const Deque*, const char *filename);

#endif
