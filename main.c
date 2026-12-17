#include "app.h"

#include <stdio.h>
#include <string.h>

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
        return run_file_mode(argv[2]);
    } else if (argc == 3 && strcmp(argv[1], "--benchmark") == 0) {
        return run_benchmark_mode(argv[2]);
    } else {
        print_usage(argv[0]);
        return 1;
    }
    return 0;
}