#ifndef FILE_IO_H
#define FILE_IO_H

#include "dek.h"

Deque *read_deque_from_stdin(void);

Deque *read_deque_from_file(const char *filename);

void write_deque_to_file(const Deque *d, const char *filename);

#endif