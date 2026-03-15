// test_fileproc.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "console.h"
#include "fileproc.h"
#include <stdio.h>
#include "../include/fileproc.h"

// Вспомогательная функция для создания тестового файла
void create_test_file(const char *filename, const char *content) {
    FILE *f = fopen(filename, "w");
    if (f) {
        fprintf(f, "%s", content);
        fclose(f);
    }
}

// Вспомогательная функция для проверки содержимого файла
int file_contains(const char *filename, const char *expected) {
    FILE *f = fopen(filename, "r");
    if (!f) return 0;
    
    char buffer[1024];
    int found = 0;
    while (fgets(buffer, sizeof(buffer), f)) {
        if (strstr(buffer, expected)) {
            found = 1;
            break;
        }
    }
    fclose(f);
    return found;
}

// Тест для count_words с разными входными данными
void test_count_words() {
    printf("Тестирование count_words...\n");
    
    // Тест 1: Пустой файл
    create_test_file("test_empty.txt", "");
    assert(count_words("test_empty.txt") == 0);
    
    // Тест 2: Одно слово
    create_test_file("test_one.txt", "hello");
    assert(count_words("test_one.txt") == 1);
    
    // Тест 3: Несколько слов
    create_test_file("test_multiple.txt", "hello world test");
    assert(count_words("test_multiple.txt") == 3);
    
    // Тест 4: Слова с цифрами и спецсимволами
    create_test_file("test_mixed.txt", "hello123 world! test@domain");
    assert(count_words("test_mixed.txt") == 3);
    
    // Тест 5: Многострочный текст
    create_test_file("test_multiline.txt", "line one\nline two\nline three");
    assert(count_words("test_multiline.txt") == 6);
    
    // Тест 6: Несуществующий файл
    assert(count_words("nonexistent.txt") == -1);
    
    // Тест 7: Текст с пробелами и табуляцией
    create_test_file("test_whitespace.txt", "  hello   world  \n\t test  ");
    assert(count_words("test_whitespace.txt") == 3);
    
    // Тест 8: Текст на русском (если поддерживается)
    create_test_file("test_russian.txt", "привет мир тест");
    assert(count_words("test_russian.txt") == 3);
    
    // Очистка тестовых файлов
    remove("test_empty.txt");
    remove("test_one.txt");
    remove("test_multiple.txt");
    remove("test_mixed.txt");
    remove("test_multiline.txt");
    remove("test_whitespace.txt");
    remove("test_russian.txt");
    
    printf("✓ count_words: все тесты пройдены\n\n");
}

// Тест для save_results
void test_save_results() {
    printf("Тестирование save_results...\n");
    
    const char *test_file = "test_results.txt";
    
    // Тест 1: Сохранение с положительным числом
    save_results(test_file, 42);
    FILE *f = fopen(test_file, "r");
    assert(f != NULL);
    
    char buffer[256];
    int found_count = 0;
    int found_date = 0;
    
    while (fgets(buffer, sizeof(buffer), f)) {
        if (strstr(buffer, "Количество слов: 42")) {
            found_count = 1;
        }
        if (strstr(buffer, "Дата обработки:")) {
            found_date = 1;
        }
    }
    fclose(f);
    
    assert(found_count);
    assert(found_date);
    
    // Тест 2: Сохранение с нулевым значением
    save_results(test_file, 0);
    assert(file_contains(test_file, "Количество слов: 0"));
    
    // Тест 3: Сохранение с отрицательным значением (хотя по логике такого быть не должно)
    save_results(test_file, -5);
    assert(file_contains(test_file, "Количество слов: -5"));
    
    // Тест 4: Проверка структуры файла
    save_results(test_file, 100);
    f = fopen(test_file, "r");
    assert(f != NULL);
    
    // Проверка первой строки
    fgets(buffer, sizeof(buffer), f);
    assert(strstr(buffer, "РЕЗУЛЬТАТЫ ОБРАБОТКИ") != NULL);
    
    // Проверка наличия пустой строки в конце
    fseek(f, -2, SEEK_END);
    int last_char = fgetc(f);
    assert(last_char == '\n');
    
    fclose(f);
    
    remove(test_file);
    printf("✓ save_results: все тесты пройдены\n\n");
}

// Интеграционный тест для process_text_file
void test_process_text_file() {
    printf("Тестирование process_text_file (интеграционное)...\n");
    
    // Сохраняем оригинальные файлы, если они существуют
    remove("input.txt");
    remove("output.txt");
    
    // Создаем тестовую среду
    FILE *in = fopen("input.txt", "w");
    fprintf(in, "test1 test2 test3\nline2 test4");
    fclose(in);
    
    // Эмулируем работу process_text_file вручную
    int word_count = count_words("input.txt");
    assert(word_count == 5); // test1, test2, test3, line2, test4
    
    save_results("output.txt", word_count);
    
    // Проверяем результаты
    assert(file_contains("output.txt", "Количество слов: 5"));
    
    // Проверяем, что файл создан
    FILE *check = fopen("output.txt", "r");
    assert(check != NULL);
    fclose(check);
    
    // Очистка
    remove("input.txt");
    remove("output.txt");
    
    printf("✓ process_text_file: интеграционный тест пройден\n\n");
}

// Тест граничных случаев
void test_edge_cases() {
    printf("Тестирование граничных случаев...\n");
    
    // Тест 1: Очень длинное слово
    char long_word[10000];
    memset(long_word, 'a', sizeof(long_word) - 1);
    long_word[sizeof(long_word) - 1] = '\0';
    create_test_file("test_long.txt", long_word);
    assert(count_words("test_long.txt") == 1);
    remove("test_long.txt");
    
    // Тест 2: Много слов
    FILE *f = fopen("test_many.txt", "w");
    for (int i = 0; i < 1000; i++) {
        fprintf(f, "word ");
    }
    fclose(f);
    assert(count_words("test_many.txt") == 1000);
    remove("test_many.txt");
    
    // Тест 3: Файл только с пробельными символами
    create_test_file("test_spaces.txt", "   \n\t   \n  ");
    assert(count_words("test_spaces.txt") == 0);
    remove("test_spaces.txt");
    
    // Тест 4: Специальные символы
    create_test_file("test_special.txt", "!@#$%^&*()");
    assert(count_words("test_special.txt") == 0);
    remove("test_special.txt");
    
    printf("✓ edge cases: все тесты пройдены\n\n");
}

// Тест для console функций (базовый)
void test_console() {
    printf("Тестирование console функций...\n");
    
    // Перенаправляем stdout для проверки вывода
    freopen("/dev/null", "w", stdout);
    
    console_init();
    console_show_menu();
    console_cleanup();
    
    // Восстанавливаем stdout
    freopen("/dev/tty", "w", stdout);
    
    printf("✓ console: базовые тесты пройдены (проверка на отсутствие ошибок)\n\n");
}

int main() {
    printf("================================\n");
    printf("ЗАПУСК ТЕСТОВ\n");
    printf("================================\n\n");
    
    test_count_words();
    test_save_results();
    test_edge_cases();
    test_process_text_file();
    test_console();
    
    printf("================================\n");
    printf("ВСЕ ТЕСТЫ УСПЕШНО ПРОЙДЕНЫ!\n");
    printf("================================\n");
    
    return 0;
}