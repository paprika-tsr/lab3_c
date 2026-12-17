#include "app.h"
#include "dek.h"
#include "file_io.h"
#include "sort.h"

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>


static int read_line(char *buf, int size) {
    char dump[256];

    if (fgets(buf, size, stdin) == NULL) {
        return 0;
    }

    if (strchr(buf, '\n') == NULL && !feof(stdin)) {
        while (fgets(dump, sizeof(dump), stdin) != NULL &&
               strchr(dump, '\n') == NULL) {
        }
    }
    return 1;
}

static void trim_whitespace(char *s) {
    char *start;
    char *end;

    start = s;
    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n') {
        start++;
    }
    if (start != s) {
        memmove(s, start, strlen(start) + 1);
    }

    end = s + strlen(s);
    while (end > s && (end[-1] == ' ' || end[-1] == '\t' ||
                       end[-1] == '\r' || end[-1] == '\n')) {
        end--;
    }
    *end = '\0';
}

static int ask_yes_no(const char *prompt) {
    char line[256];

    while (1) {
        printf("%s", prompt);
        if (!read_line(line, sizeof(line))) {
            return -1;
        }

        trim_whitespace(line);

        if (strcmp(line, "да") == 0 ||
            strcmp(line, "Да") == 0 ||
            strcmp(line, "ДА") == 0 ||
            strcmp(line, "yes") == 0 ||
            strcmp(line, "Yes") == 0 ||
            strcmp(line, "YES") == 0) {
            return 1;
        }

        if (strcmp(line, "нет") == 0 ||
            strcmp(line, "Нет") == 0 ||
            strcmp(line, "НЕТ") == 0 ||
            strcmp(line, "no") == 0 ||
            strcmp(line, "No") == 0 ||
            strcmp(line, "NO") == 0) {
            return 0;
        }

        printf("Непонятный ответ. Введите полностью 'да' или 'нет'.\n");
    }
}

static void interactive_edit(Deque *d) {
    int first_question;
    int ans;

    first_question = 1;
    while (1) {
        if (first_question) {
            ans = ask_yes_no("Отредактировать элемент по номеру? (да/нет): ");
            first_question = 0;
        } else {
            ans = ask_yes_no("Отредактировать ещё один элемент? (да/нет): ");
        }

        if (ans != 1) {
            break;
        }

        printf("Текущий ряд с номерами:\n");
        deque_print_indexed(d);

        while (1) {
            char line[256];
            char *p;
            char *end1;
            char *end2;
            long idx_long, val_long;
            int index, new_value;

            printf("Введите номер (0..%d) и новое значение через пробел (Enter - отмена): ",
                   d->size - 1);
            if (!read_line(line, sizeof(line))) {
                return;
            }

            p = line;
            while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
                p++;
            }
            if (*p == '\0') {
                printf("Редактирование отменено.\n");
                return;
            }

            /* первое число — индекс */
            errno = 0;
            idx_long = strtol(p, &end1, 10);
            if (end1 == p ||
                errno == ERANGE ||
                idx_long < INT_MIN || idx_long > INT_MAX) {
                printf("Ошибка: введите два целых числа (например: 1 25) или Enter для отмены.\n");
                continue;
            }

            /* пропускаем пробелы между числами */
            p = end1;
            while (*p == ' ' || *p == '\t') {
                p++;
            }
            if (*p == '\0' || *p == '\r' || *p == '\n') {
                printf("Ошибка: нужно два числа. Введите, например: 1 25, или Enter для отмены.\n");
                continue;
            }

            /* второе число — новое значение */
            errno = 0;
            val_long = strtol(p, &end2, 10);
            if (end2 == p ||
                errno == ERANGE ||
                val_long < INT_MIN || val_long > INT_MAX) {
                printf("Ошибка: второе число некорректно или вне диапазона int.\n");
                continue;
            }

            /* после второго числа не должно быть ничего, кроме пробелов/переноса */
            p = end2;
            while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
                p++;
            }
            if (*p != '\0') {
                printf("Ошибка: лишние символы после двух чисел.\n");
                continue;
            }

            index = (int)idx_long;
            new_value = (int)val_long;

            if (index < 0 || index >= d->size) {
                printf("Ошибка: номер элемента должен быть от 0 до %d.\n", d->size - 1);
                continue;
            }

            if (deque_edit(d, index, new_value)) {
                printf("Готово: элемент [%d] изменён на %d.\n", index, new_value);
                break;
            }

            printf("Не удалось изменить элемент.\n");
            break;
        }
    }
}

void run_interactive(void) {
    Deque *d;
    int ans;

    while (1) {
        while (1) {
            d = read_deque_from_stdin();
            if (!d) {
                printf("Ввод прерван (EOF). Завершение работы.\n");
                return;
            }
            if (deque_size(d) == 0) {
                printf("Числа не распознаны - ряд пуст. Введите последовательность чисел заново.\n");
                deque_free(d);
                continue;
            }
            break;
        }

        printf("\nИсходный ряд:\n");
        deque_print_indexed(d);

        write_deque_to_file(d, "input.txt");
        printf("Исходный ряд сохранён в input.txt.\n");

        interactive_edit(d);

        if (deque_size(d) < 2) {
            printf("В ряду меньше двух элементов - сортировка не требуется.\n");
        } else {
            bubble_sort_deque(d);
        }

        printf("Отсортированный ряд:\n");
        deque_print_indexed(d);

        write_deque_to_file(d, "output.txt");
        printf("Отсортированный ряд сохранён в output.txt.\n");

        deque_free(d);

        ans = ask_yes_no("\nПовторить работу? (да/нет): ");
        if (ans != 1) {
            printf("Завершение работы.\n");
            break;
        }
        printf("\n");
    }
}

int run_file_mode(const char *filename) {
    Deque *d;

    d = read_deque_from_file(filename);
    if (!d) {
        return 1;
    }

    if (deque_size(d) == 0) {
        printf("Файл \"%s\" не содержит ни одного корректного числа.\n", filename);
        deque_free(d);
        return 1;
    }

    printf("Предыдущий ряд (из файла %s):\n", filename);
    deque_print_indexed(d);

    write_deque_to_file(d, "input.txt");
    printf("Исходный ряд сохранён в input.txt.\n");

    if (deque_size(d) < 2) {
        printf("В ряду меньше двух элементов - сортировка не требуется.\n");
    } else {
        bubble_sort_deque(d);
    }

    printf("Отсортированный ряд:\n");
    deque_print_indexed(d);

    write_deque_to_file(d, "output.txt");
    printf("Отсортированный ряд сохранён в output.txt.\n");

    deque_free(d);
    return 0;
}

int run_benchmark_mode(const char *filename) {
    Deque *d1;
    Deque *d2;
    int n;
    clock_t t1, t2, t3, t4;
    double bubble_time, heap_time;

    d1 = read_deque_from_file(filename);
    if (!d1) {
        return 1;
    }

    if (deque_size(d1) < 2) {
        printf("Файл \"%s\": элементов меньше двух, сравнивать сортировки не имеет смысла.\n", filename);
        deque_free(d1);
        return 1;
    }

    n = deque_size(d1);

    t1 = clock();
    bubble_sort_deque(d1);
    t2 = clock();
    bubble_time = (double)(t2 - t1) / CLOCKS_PER_SEC;
    deque_free(d1);

    d2 = read_deque_from_file(filename);
    if (!d2) {
        return 1;
    }

    t3 = clock();
    heap_sort_deque(d2);
    t4 = clock();
    heap_time = (double)(t4 - t3) / CLOCKS_PER_SEC;
    deque_free(d2);

    printf("Файл: %s | Элементов: %d\n", filename, n);
    printf("Сортировка пузырьком:     %.6f сек\n", bubble_time);
    printf("Пирамидальная сортировка: %.6f сек\n", heap_time);

    return 0;
}