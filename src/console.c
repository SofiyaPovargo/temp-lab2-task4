#include "console.h"
#include "fileproc.h" 
#include <stdio.h>

void console_init() {
    printf("Text File Processor\n");
}

void console_show_menu() {
    printf("1. Создать файл\n2. Обработать файл\n3. Выход\n");
}

void process_text_file() {
    char input_file[256] = "input.txt";
    char output_file[256] = "output.txt";
    
    FILE *in = fopen(input_file, "w");
    if (in) {
        fprintf(in, "refdgjksd easkdlsm ekif\nfejasd fraem dsfs\n");
        fflush(in);  
        fclose(in);
        printf("Создан файл: %s\n", input_file);
    }
    
    FILE *check = fopen(input_file, "r");
    if (!check) {
        printf("Ошибка: файл %s не доступен для чтения\n", input_file);
        return;
    }
    fclose(check);
    
    int word_count = count_words(input_file);
    printf("Количество слов: %d\n", word_count);
    
    save_results(output_file, word_count);
    printf("Результаты сохранены: %s\n", output_file);
}

void console_cleanup() {
    printf("Программа завершена.\n");
}

