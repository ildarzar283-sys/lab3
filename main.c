#include "queue.h"
#include <stdlib.h>
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#endif

#define DEFAULT_FILE "history.txt"
#define LINE_BUF_SIZE 4096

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

        char line[LINE_BUF_SIZE];
        Queue orig, sorted;
        init_queue(&orig);
        init_queue(&sorted);

        if (fgets(line, sizeof(line), fp) != NULL) {
            load_queue_from_line(&orig, line);
            printf("Исходный ряд: ");
            print_queue(&orig);
        }
        if (fgets(line, sizeof(line), fp) != NULL) {
            load_queue_from_line(&sorted, line);
            printf("Отсортированный ряд: ");
            print_queue(&sorted);
        }

        free_queue(&orig);
        free_queue(&sorted);
        fclose(fp);
    } else if (argc == 1) {
        char c;
        do {
            Queue q;
            init_queue(&q);
            printf("Введите числовую последовательность: ");
            read_sequence(&q);

            FILE* fp = fopen(DEFAULT_FILE, "w");
            if (!fp) {
                perror("Не удалось открыть файл для записи");
                free_queue(&q);
                return 1;
            }

            save_queue_line(&q, fp);

            /* TODO: здесь будет сортировка */
            save_queue_line(&q, fp);

            fclose(fp);
            free_queue(&q);

            do {
                printf("\nПовторить? [y/n]: ");
                if (scanf(" %c", &c) != 1) {
                    c = 'n';
                }
            } while (c != 'n' && c != 'y');

            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        } while (c == 'y');
    } else {
        printf("Использование: %s [--file <имя_файла>]\n", argv[0]);
        return 1;
    }

    return 0;
}

/* Читает последовательность из консоле и загружает ее в очередь */
void read_sequence(Queue* q) {
    init_queue(q);

    char line[LINE_BUF_SIZE];
    char *endptr = NULL;

    fgets(line, sizeof(line), stdin); // чтение строки
    char* token = strtok(line, " \t\r\n"); // режет строку на токены

    while (token != NULL) {
        errno = 0;
        long num = strtol(token, &endptr, 10); // переводит токен в число
        if (endptr != token && *endptr == '\0' && errno == 0) {
            push_queue(q, (int)num); 
        }
        token = strtok(NULL, " \t\r\n"); // следующий токен
    }
}


