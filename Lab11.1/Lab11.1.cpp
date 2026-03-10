// Lab11.1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//
#define _CRT_SECURE_NO_WARNINGS
#include <cstdio>
#include <cstring>
#include <windows.h>

#define MAX_WORDS 50
#define MAX_LEN 25
#define NO "NO"

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    printf("ЛАБОРАТОРНАЯ РАБОТА №11\n");
    printf("ЗАДАНИЕ: КОРНЕВЫЕ СЛОВА\n\n");

    // --- ДЕМОНСТРАЦИЯ fopen() ---
    printf("1. Открываем файл с помощью fopen()\n");
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("   Ошибка открытия файла! Файл input.txt не найден.\n");
        printf("   Создайте файл input.txt в папке с программой.\n");
        return 1;
    }
    printf("   Файл успешно открыт\n");

    char words[MAX_WORDS][MAX_LEN + 1];
    int wordCount = 0;

    // --- Чтение слов из файла ---
    printf("\n2. Читаем файл с помощью fscanf()\n");

    while (wordCount < MAX_WORDS) {
        char tempWord[MAX_LEN + 1];

        // Пытаемся прочитать слово
        if (fscanf(inputFile, "%24s", tempWord) != 1) {  // %24s для безопасности
            break;  // Если не удалось прочитать - выходим
        }

        // Сохраняем слово
        strcpy(words[wordCount], tempWord);
        printf("   Слово %d: %s\n", wordCount + 1, words[wordCount]);
        wordCount++;
    }

    // Проверяем, достигнут ли конец файла
    if (feof(inputFile)) {
        printf("   Достигнут конец файла (feof() = true)\n");
    }

    // --- ДЕМОНСТРАЦИЯ fclose() ---
    printf("\n3. Закрываем файл с помощью fclose()\n");
    fclose(inputFile);
    printf("   Файл закрыт\n");

    printf("\nВсего прочитано слов: %d\n", wordCount);

    // Если слов нет, записываем NO
    if (wordCount == 0) {
        printf("\n4. Слов нет, записываем NO в файлы\n");

        FILE* out1 = fopen("output1.txt", "w");
        FILE* out2 = fopen("output2.txt", "w");

        if (out1 != NULL) {
            fprintf(out1, "%s\n", NO);
            fclose(out1);
            printf("   В output1.txt записано: %s\n", NO);
        }

        if (out2 != NULL) {
            fprintf(out2, "%s\n", NO);
            fclose(out2);
            printf("   В output2.txt записано: %s\n", NO);
        }

        return 0;
    }

    // --- Анализ корневых слов ---
    printf("\n5. Анализируем корневые слова...\n");

    bool isRoot[MAX_WORDS] = { false };
    int rootCount[MAX_WORDS] = { 0 };

    for (int i = 0; i < wordCount; i++) {
        size_t lenI = strlen(words[i]);

        for (int j = 0; j < wordCount; j++) {
            if (i == j) continue;

            size_t lenJ = strlen(words[j]);

            if (lenI <= lenJ && strncmp(words[i], words[j], lenI) == 0) {
                isRoot[i] = true;
                rootCount[i]++;
            }
        }
    }

    // Поиск самого длинного корневого слова
    int longestIdx = -1;
    size_t maxLen = 0;

    for (int i = 0; i < wordCount; i++) {
        if (isRoot[i]) {
            size_t currentLen = strlen(words[i]);
            if (currentLen > maxLen) {
                maxLen = currentLen;
                longestIdx = i;
            }
        }
    }

    // Поиск самого важного корневого слова
    int importantIdx = -1;
    int maxImportant = -1;

    for (int i = 0; i < wordCount; i++) {
        if (isRoot[i] && rootCount[i] > maxImportant) {
            maxImportant = rootCount[i];
            importantIdx = i;
        }
    }

    // --- Запись результатов ---
    printf("\n6. Записываем результаты через fprintf()\n");

    // Файл 1: самое длинное корневое слово
    FILE* out1 = fopen("output1.txt", "w");
    if (out1 != NULL) {
        if (longestIdx == -1) {
            fprintf(out1, "%s\n", NO);
            printf("   В output1.txt записано: %s\n", NO);
        }
        else {
            fprintf(out1, "%s\n", words[longestIdx]);
            printf("   В output1.txt записано: %s (корень)\n", words[longestIdx]);

            // Записываем все слова, для которых оно корень
            for (int j = 0; j < wordCount; j++) {
                if (j != longestIdx) {
                    size_t lenLong = strlen(words[longestIdx]);
                    size_t lenJ = strlen(words[j]);
                    if (lenLong <= lenJ &&
                        strncmp(words[longestIdx], words[j], lenLong) == 0) {
                        fprintf(out1, "%s\n", words[j]);
                        printf("     корень для: %s\n", words[j]);
                    }
                }
            }
        }
        fclose(out1);
    }

    // Файл 2: самое важное корневое слово
    FILE* out2 = fopen("output2.txt", "w");
    if (out2 != NULL) {
        if (importantIdx == -1) {
            fprintf(out2, "%s\n", NO);
            printf("\n   В output2.txt записано: %s\n", NO);
        }
        else {
            fprintf(out2, "%s %d\n", words[importantIdx], maxImportant);
            printf("\n   В output2.txt записано: %s %d\n",
                words[importantIdx], maxImportant);
        }
        fclose(out2);
    }

    printf("\n7. Программа завершена. Все файлы закрыты.\n");

    // Пауза для просмотра результата
    printf("\nНажмите Enter для выхода...");
    getchar();

    return 0;
}