#include "app.h"

#include <stdio.h>
#include <string.h>

static void print_usage(const char *prog) {
    printf("Использование:\n");
    printf("  %s                       - интерактивный режим\n", prog);
    printf("  %s --file <файл>         - вывести ряд и отсортированный\n", prog);
    printf("  %s --benchmark <файл>    - замерить время сортировок\n", prog);
}

int main(int argc, char *argv[])
{
    if (argc == 1) {
        run_interactive();
        return 0;
    }

    const char *mode = NULL;
    const char *filename = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--file") == 0 ||
            strcmp(argv[i], "--benchmark") == 0) {
            if (mode != NULL) {
                puts("Укажите только один режим.");
                return 1;
            }
            mode = argv[i];
        } else if (argv[i][0] == '-') {
            continue;
        } else if (mode != NULL && filename == NULL) {
            filename = argv[i];
        } else {
            print_usage(argv[0]);
            return 1;
        }
    }

    if (mode == NULL || filename == NULL) {
        print_usage(argv[0]);
        return 1;
    }

    if (strcmp(mode, "--file") == 0)
        return run_file_mode(filename);

    return run_benchmark_mode(filename);
}
