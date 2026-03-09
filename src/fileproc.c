#include "fileproc.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        return -1;
    }
    
    int count = 0;
    int in_word = 0;
    int ch;
    
    while ((ch = fgetc(file)) != EOF) {
        if (isalpha(ch)) {
            if (!in_word) {
                count++;
                in_word = 1;
            }
        } else {
            in_word = 0;
        }
    }
    
    fclose(file);
    return count;
}

void save_results(const char *filename, int word_count) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        return;
    }
    
    fprintf(file, "РЕЗУЛЬТАТЫ ОБРАБОТКИ \n");
    fprintf(file, "Дата обработки: %s %s\n", __DATE__, __TIME__);
    fprintf(file, "Количество слов: %d\n", word_count);
    fprintf(file, "\n");
    
    fclose(file);
}

