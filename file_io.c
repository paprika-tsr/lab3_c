#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

static void discard_rest_of_line(void) {
    char dump[256];
    while (fgets(dump, sizeof(dump), stdin) != NULL) {
        if (strchr(dump, '\n') != NULL) {
            break;
        }
    }
}

Deque *read_deque_from_stdin(void) {
    char line[8192];
    Deque *d;
    int added, skipped;
    char *token;
    char *endptr;
    long value;

    printf("Введите числа через пробел: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return NULL; /* EOF или ошибка */
    }

    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        printf("Предупреждение: строка слишком длинная, остаток проигнорирован.\n");
        discard_rest_of_line();
    }

    d = deque_create();
    if (!d) {
        return NULL;
    }

    added = 0;
    skipped = 0;
    token = strtok(line, " \t\r\n");
    while (token != NULL) {
        errno = 0;
        value = strtol(token, &endptr, 10);

        if (endptr == token) {
            printf("Ошибка: '%s' не является числом - пропущено.\n", token);
            skipped++;
        } else if (*endptr != '\0') {
            printf("Ошибка: '%s' содержит лишние символы - пропущено.\n", token);
            skipped++;
        } else if (errno == ERANGE || value < INT_MIN || value > INT_MAX) {
            printf("Ошибка: число '%s' вне диапазона int - пропущено.\n", token);
            skipped++;
        } else {
            deque_push_back(d, (int)value);
            added++;
        }
        token = strtok(NULL, " \t\r\n");
    }

    if (added > 0) {
        printf("Распознано чисел: %d", added);
        if (skipped > 0) {
            printf(" (пропущено токенов: %d)", skipped);
        }
        printf(".\n");
    }

    return d;
}

Deque *read_deque_from_file(const char *filename) {
    FILE *file;
    Deque *d;
    char token[256];
    int added, skipped;
    char *endptr;
    long value;

    file = fopen(filename, "r");
    if (!file) {
        printf("Ошибка: не удалось открыть файл \"%s\".\n", filename);
        return NULL;
    }

    d = deque_create();
    if (!d) {
        fclose(file);
        return NULL;
    }

    added = 0;
    skipped = 0;
    while (fscanf(file, "%255s", token) == 1) {
        errno = 0;
        value = strtol(token, &endptr, 10);

        if (endptr == token || *endptr != '\0' ||
            errno == ERANGE || value < INT_MIN || value > INT_MAX) {
            skipped++;
            if (skipped <= 5) {
                printf("Предупреждение: токен '%s' в файле некорректен - пропущен.\n", token);
            } else if (skipped == 6) {
                printf("... дальнейшие некорректные токены не выводятся.\n");
            }
        } else {
            deque_push_back(d, (int)value);
            added++;
        }
    }

    fclose(file);

    if (skipped > 0) {
        printf("Итого в файле: корректных чисел %d, пропущено %d.\n", added, skipped);
    }

    return d;
}

void write_deque_to_file(const Deque *d, const char *filename) {
    FILE *file;
    Node *cur;

    if (!d) {
        return;
    }

    file = fopen(filename, "w");
    if (!file) {
        printf("Ошибка: не удалось создать файл \"%s\".\n", filename);
        return;
    }

    cur = d->head;
    while (cur != NULL) {
        fprintf(file, "%d ", cur->value);
        cur = cur->next;
    }
    fprintf(file, "\n");

    if (ferror(file)) {
        printf("Ошибка записи в файл \"%s\".\n", filename);
    }

    fclose(file);
}