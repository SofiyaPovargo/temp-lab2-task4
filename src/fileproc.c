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
    int in_token = 0;
    int has_word_char = 0;
    int ch;

    while ((ch = fgetc(file)) != EOF) {
        unsigned char uch = (unsigned char) ch;

        if (!isspace(uch)) {
            if (!in_token) {
                in_token = 1;
                has_word_char = 0;
            }

            if (isalnum(uch) || uch >= 128) {
                has_word_char = 1;
            }
        } else {
            if (in_token && has_word_char) {
                count++;
            }
            in_token = 0;
            has_word_char = 0;
        }
    }

    if (in_token && has_word_char) {
        count++;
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

