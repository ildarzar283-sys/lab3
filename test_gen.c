
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <direct.h>

int main(void)
{
    int sizes[] = {1000, 2000, 5000, 10000, 20000, 50000};
    int count = sizeof(sizes) / sizeof(sizes[0]);

    // Создаём папку data
    _mkdir("data");

    srand((unsigned int)time(NULL));

    for (int i = 0; i < count; i++)
    {
        char filename[100];

        sprintf(filename, "data/%d.txt", sizes[i]);

        FILE *file = fopen(filename, "w");

        if (file == NULL)
        {
            printf("Ошибка создания файла %s\n", filename);
            continue;
        }

        for (int j = 0; j < sizes[i]; j++)
        {
            int number = rand() % 200001 - 100000;
            fprintf(file, "%d ", number);
        }

        fclose(file);

        printf("Создан файл: %s\n", filename);
    }

    printf("\nГенерация завершена!\n");

    return 0;
}
