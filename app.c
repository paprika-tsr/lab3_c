#include "app.h"
#include "file_io.h"
#include "sort.h"
#include <stdio.h>
#include <string.h>
#include <time.h>


static int read_line(char *line, int capacity)
{
    if (!fgets(line, capacity, stdin)) return 0;
    if (!strchr(line, '\n')) {
        char rest[128];

        if (fgets(rest, sizeof(rest), stdin) != NULL &&
            strcmp(rest, "\n") != 0 && strcmp(rest, "\r\n") != 0) {
            while (!strchr(rest, '\n') &&
                   fgets(rest, sizeof(rest), stdin) != NULL) {
            }
            puts("Слишком длинная строка. Попробуйте ещё раз.");
            return -1;
        }
    }
    line[strcspn(line, "\r\n")] = '\0';
    return 1;
}

static int ask_yes_no(const char *question)
{
    char line[128];
    while (1) {
        printf("%s (да/нет): ", question);
        fflush(stdout);
        int status = read_line(line, sizeof(line));
        if (status <= 0) {
            if (status == 0) return 0;
            continue;
        }
        char *word = strtok(line, " \t");
        if (word && !strtok(NULL, " \t")) {
            if (!strcmp(word, "да") || !strcmp(word, "Да") || !strcmp(word, "ДА") ||
                !strcmp(word, "yes") || !strcmp(word, "Yes") || !strcmp(word, "YES"))
                return 1;
            if (!strcmp(word, "нет") || !strcmp(word, "Нет") || !strcmp(word, "НЕТ") ||
                !strcmp(word, "no") || !strcmp(word, "No") || !strcmp(word, "NO"))
                return 0;
        }
        puts("Введите да или нет.");
    }
}

static int edit_value(Deque *d, int number, int value)
{
    if (number < 0) return 0;
    Deque temp = {0};
    Node *node;
    while (number > 0 && (node = deque_take_front(d)) != NULL) {
        deque_put_back(&temp, node);
        number--;
    }

    Node *target = deque_take_front(d);
    if (target) {
        target->value = value;
        deque_put_front(d, target);
    }

    while ((node = deque_take_back(&temp)) != NULL)
        deque_put_front(d, node);
    return target != NULL;
}

static void interactive_edit(Deque *d)
{
    char line[128];
    while (ask_yes_no("Изменить элемент по номеру?")) {
        int number = 0;
        for (const Node *p = d->head; p; p = p->next)
            printf("[%d] %d  ", number++, p->value);
        putchar('\n');

        while (1) {
            printf("Номер и новое значение через пробел (Enter — отмена): ");
            fflush(stdout);
            int status = read_line(line, sizeof(line));
            if (status == 0) return;
            if (status < 0) continue;

            char *first = strtok(line, " \t");
            if (!first) return;
            char *second = strtok(NULL, " \t");
            int value;
            if (!parse_int(first, &number) || !parse_int(second, &value) ||
                strtok(NULL, " \t")) {
                puts("Введите два целых числа, например 1 -5.");
            } else if (!edit_value(d, number, value)) {
                puts("Такого номера нет. Выберите номер из списка.");
            } else {
                printf("Элемент [%d] изменён на %d.\n", number, value);
                break;
            }
        }
    }
}

static void sort_and_print(Deque *d)
{
    bubble_sort_deque(d);
    puts("Отсортированный ряд:");
    deque_print(d);
}

void run_interactive(void)
{
    while (1) {
        Deque *d = read_deque_from_stdin();
        if (!d) return;
        if (deque_is_empty(d)) {
            puts("Введите хотя бы одно целое число.");
            deque_free(d);
            continue;
        }
        puts("Исходный ряд:");
        deque_print(d);

        interactive_edit(d);
        if (write_deque_to_file(d, "input.txt") == 0)
            puts("Ряд перед сортировкой сохранён в input.txt.");

        sort_and_print(d);
        if (write_deque_to_file(d, "output.txt") == 0)
            puts("Результат сохранён в output.txt.");
        deque_free(d);
        if (!ask_yes_no("Повторить работу?")) return;
    }
}

int run_file_mode(const char *filename)
{
    Deque *d = read_deque_from_file(filename);
    if (!d) return 1;
    if (deque_is_empty(d)) {
        puts("В файле нет целых чисел.");
        deque_free(d);
        return 1;
    }
    puts("Исходный ряд из файла:");
    deque_print(d);
    sort_and_print(d);
    deque_free(d);
    return 0;
}

int run_benchmark_mode(const char *filename)
{
    Deque *a = read_deque_from_file(filename);
    if (!a) return 1;
    Deque *b = deque_create();
    if (!b) {
        deque_free(a);
        return 1;
    }

    size_t count = 0;
    for (const Node *p = a->head; p; p = p->next) {
        if (deque_push_back(b, p->value) != 0) {
            puts("Недостаточно памяти.");
            deque_free(a);
            deque_free(b);
            return 1;
        }
        count++;
    }
    if (count < 2) {
        puts("Для сравнения нужно хотя бы два числа.");
        deque_free(a);
        deque_free(b);
        return 1;
    }

    clock_t start = clock();
    bubble_sort_deque(a);
    clock_t middle = clock();
    heap_sort_deque(b);
    clock_t finish = clock();
    deque_free(a);
    deque_free(b);

    if (start == (clock_t)-1 || middle == (clock_t)-1 || finish == (clock_t)-1) {
        puts("Не удалось измерить время.");
        return 1;
    }
    printf("Элементов: %zu\n", count);
    printf("Пузырьковая: %.6f с\n", (double)(middle - start) / CLOCKS_PER_SEC);
    printf("Пирамидальная: %.6f с\n", (double)(finish - middle) / CLOCKS_PER_SEC);
    return 0;
}
