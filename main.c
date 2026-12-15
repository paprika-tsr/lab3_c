#include "dek.h"
#include "file_io.h"
#include "sort.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

static int read_line(char *buf, int size) {
    if (!fgets(buf, size, stdin)) return 0;
    return 1;
}

static void discard_line(void) {
    char dump[256];
    while (fgets(dump, sizeof(dump), stdin) && !strchr(dump, '\n')) {

    }
}

static void run_interactive(void) {
    char line[256];

    do {
        Deque *d = read_deque_from_stdin();
        if (!d) {
            printf("Не удалось прочитать ввод.\n");
            return;
        }

        printf("Исходный ряд: ");
        deque_print(d);

        write_deque_to_file(d, "input.txt");

        printf("Отредактировать элемент по номеру? (y/n): ");
        if (read_line(line, sizeof(line)) &&
            (line[0] == 'y' || line[0] == 'Y')) {

            int index, new_value;
            printf("Введите индекс и новое значение через пробел: ");
            if (read_line(line, sizeof(line)) &&
                sscanf(line, " %d %d", &index, &new_value) == 2) {
                deque_edit(d, index, new_value);
                printf("После редактирования: ");
                deque_print(d);
            } else {
                printf("Некорректный ввод, редактирование пропущено.\n");
            }
        }

        bubble_sort_deque(d);
        printf("Отсортированный ряд: ");
        deque_print(d);

        write_deque_to_file(d, "output.txt");

        deque_free(d);

        printf("Повторить? (y/n): ");
        if (!read_line(line, sizeof(line))) break;
    } while (line[0] == 'y' || line[0] == 'Y');
}

static void run_file_mode(const char *filename) {
    Deque *d = read_deque_from_file(filename);
    if (!d) return;

    printf("Предыдущий ряд (из файла %s):\n", filename);
    deque_print(d);

    bubble_sort_deque(d);
    printf("Отсортированный ряд:\n");
    deque_print(d);

    deque_free(d);
}

static void run_benchmark_mode(const char *filename) {
    Deque *d1 = read_deque_from_file(filename);
    if (!d1) return;

    clock_t t1 = clock();
    bubble_sort_deque(d1);
    clock_t t2 = clock();
    double bubble_time = (double)(t2 - t1) / CLOCKS_PER_SEC;
    deque_free(d1);

    Deque *d2 = read_deque_from_file(filename);
    if (!d2) return;

    clock_t t3 = clock();
    heap_sort_deque(d2);
    clock_t t4 = clock();
    double heap_time = (double)(t4 - t3) / CLOCKS_PER_SEC;
    deque_free(d2);

    printf("Файл: %s\n", filename);
    printf("Пузырёк: %.6f сек\n", bubble_time);
    printf("Пирамидальная: %.6f сек\n", heap_time);
}

static void print_usage(const char *prog) {
    printf("Использование:\n");
    printf("  %s                       - интерактивный режим\n", prog);
    printf("  %s --file <файл>         - вывести ряд и отсортированный\n", prog);
    printf("  %s --benchmark <файл>    - замерить время сортировок\n", prog);
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        run_interactive();
    } else if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        run_file_mode(argv[2]);
    } else if (argc == 3 && strcmp(argv[1], "--benchmark") == 0) {
        run_benchmark_mode(argv[2]);
    } else {
        print_usage(argv[0]);
        return 1;
    }
    return 0;
}