#include "file_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>


int parse_int(const char *token, int *value)
{
    if (token == NULL || value == NULL) return 0;
    char *end;
    errno = 0;
    long number = strtol(token, &end, 10);

    if (end == token || *end != '\0' ||
        errno == ERANGE || number < INT_MIN || number > INT_MAX)
        return 0;

    *value = (int)number;
    return 1;
}

static Deque *read_sequence(FILE *stream, int one_line)
{
    Deque *d = deque_create();
    if (d == NULL) {
        fprintf(stderr, "Ошибка: не удалось выделить память.\n");
        return NULL;
    }

    char token[128];
    size_t length = 0;
    size_t skipped = 0;
    int invalid = 0;
    int started = 0;
    int ch;

    do {
        ch = fgetc(stream);
        if (ch != EOF) started = 1;

        if (ch == EOF || isspace(ch)) {
            if (length != 0 || invalid) {
                token[length] = '\0';
                int value;

                if (invalid || !parse_int(token, &value)) {
                    skipped++;
                } else if (deque_push_back(d, value) != 0) {
                    fprintf(stderr, "Ошибка: не удалось выделить память.\n");
                    deque_free(d);
                    return NULL;
                }

                length = 0;
                invalid = 0;
            }
        } else if (length < sizeof(token) - 1 && ch != '\0') {
            token[length++] = (char)ch;
        } else {
            invalid = 1;
        }
    } while (ch != EOF && !(one_line && ch == '\n'));

    if (ferror(stream)) {
        fprintf(stderr, "Ошибка чтения данных.\n");
        deque_free(d);
        return NULL;
    }

    if (one_line && !started) {
        deque_free(d);
        return NULL;
    }

    if (skipped > 0) {
        fprintf(stderr, "Пропущено некорректных значений: %zu.\n", skipped);
    }

    return d;
}

Deque *read_deque_from_stdin(void)
{
    printf("Введите числа через пробел: ");
    fflush(stdout);
    return read_sequence(stdin, 1);
}

Deque *read_deque_from_file(const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Ошибка: не удалось открыть файл \"%s\".\n", filename);
        return NULL;
    }

    Deque *d = read_sequence(file, 0);
    if (fclose(file) != 0) {
        fprintf(stderr, "Ошибка при закрытии файла \"%s\".\n", filename);
        deque_free(d);
        return NULL;
    }

    return d;
}

int write_deque_to_file(const Deque *d, const char *filename)
{
    if (d == NULL) return 1;

    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Ошибка: не удалось создать файл \"%s\".\n", filename);
        return 1;
    }

    int result = 0;

    for (const Node *cur = d->head; cur != NULL; cur = cur->next) {
        if (fprintf(file, "%d ", cur->value) < 0) {
            result = 1;
            break;
        }
    }

    if (result == 0 && fputc('\n', file) == EOF)
        result = 1;

    if (fclose(file) != 0)
        result = 1;

    if (result != 0) {
        fprintf(stderr, "Ошибка записи в файл \"%s\".\n", filename);
    }

    return result;
}
