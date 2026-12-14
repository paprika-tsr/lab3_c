#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

Deque *read_deque_from_stdin(void) {
    char line[1024];
    printf("Введите числа через пробел: ");
    
    if (!fgets(line, sizeof(line), stdin)) {
        return NULL;
    }

    Deque *d = deque_create();
    if (!d) return NULL;

    char *token = strtok(line, " \t\n");
    while (token) {
        char *endptr;
        errno = 0; 
        
        long value = strtol(token, &endptr, 10);
        
        if (endptr == token) {
            printf("Ошибка: '%s' не является числом. пропущено.\n", token);
        } else if (*endptr != '\0') {
            printf("Ошибка: '%s' содержит лишние символы. пропущено.\n", token);
        } else if (errno == ERANGE) {
            printf("Ошибка: число '%s' слишком большое. пропущено.\n", token);
        } else {
            deque_push_back(d, (int)value);
        }
        
        token = strtok(NULL, " \t\n");
    }

    return d;
}

Deque *read_deque_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка: не удалось открыть файл %s\n", filename);
        return NULL;
    }

    Deque *d = deque_create();
    if (!d) {
        fclose(file);
        return NULL;
    }

    int value;
    while (fscanf(file, "%d", &value) == 1) {
        deque_push_back(d, value);
    }

    fclose(file);
    return d;
}

void write_deque_to_file(const Deque *d, const char *filename) {
    if (!d) return;

    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Ошибка: не удалось создать файл %s\n", filename);
        return;
    }

    Node *cur = d->head;
    while (cur) {
        fprintf(file, "%d ", cur->value);
        cur = cur->next;
    }
    fprintf(file, "\n");

    fclose(file);
}