#include "queue.h"
#include "sort.h"
#include "bench.h"  
#include <stddef.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define DEFAULT_FILE "history.txt"


int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        FILE* fp = fopen(argv[2], "r");
        if (!fp) {
            perror("Не удалось открыть файл");
            return 1;
        }

        Queue orig, sorted;
        init_queue(&orig);
        init_queue(&sorted);

        char* line = read_line(fp);
        if (line != NULL) {
            load_queue_from_line(&orig, line);
            free(line);
        }
        printf("Исходный ряд: ");
        print_queue(&orig);

        line = read_line(fp);                        // читаем вторую строку
        if (line != NULL) {
            load_queue_from_line(&sorted, line);     // в sorted, а не в orig
            free(line);
        }
        printf("Отсортированный ряд: ");
        print_queue(&sorted);

        free_queue(&orig);
        free_queue(&sorted);
        fclose(fp);
    } else if (argc == 1) {
        char c;
        do {
            Queue orig, sorted;
            init_queue(&orig);
            init_queue(&sorted);

            printf("Введите числовую последовательность: ");
            read_sequence(&orig);

            if (orig.head == NULL) {
                printf("Не удалось прочитать числа. Попробуйте снова.\n");
            } else {
                FILE* fp = fopen(DEFAULT_FILE, "w");
                if (!fp) {
                    perror("Не удалось открыть файл для записи");
                    free_queue(&orig);
                    return 1;
                }

                Queue o;
                copy_queue(&orig, &o);
                save_queue_line(&orig, fp);
                selection_sort_queue(&o, &sorted);
                save_queue_line(&sorted, fp);
                free_queue(&o);
                fclose(fp);

                printf("Исходный ряд: ");
                print_queue(&orig);
                printf("Отсортированный ряд: ");
                print_queue(&sorted);
            }

            free_queue(&orig);
            free_queue(&sorted);

            do {
                printf("\nПовторить? [y/n]: ");
                if (scanf(" %c", &c) != 1) {
                    c = 'n';
                }
            } while (c != 'n' && c != 'y');

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        } while (c == 'y');

    } else if (argc >= 3 && strcmp(argv[1], "--bench") == 0) {
        printf("n;selection_sec;hoare_sec\n");
        
        for (int i = 2; i < argc; i++) {
            BenchResult r;
            int rc = bench_file(argv[i], &r);
            if (rc != 0) {
                fprintf(stderr, "Ошибка бенчмарка для %s (код %d)\n", argv[i], rc);
                return 1;
            }

            printf("%d;%.6f;%.6f\n", r.n, r.selection, r.hoare);
            fflush(stdout);
        }
    } else {
        printf("Использование: %s [--file <имя_файла>] [--bench <файл1> [файл2 ...]]\n", argv[0]);
        return 1;
    }
    return 0;
}
