# Отчёт о тестировании проекта `temp-lab2-task4`

## Команда запуска тестов

```bash
make test
```

## Вывод тестов

```text
gcc -Wall -Wextra -std=c99 -Iinclude src/test_fileproc.c src/console.c src/fileproc.c -o test_fileproc
./test_fileproc
================================
ЗАПУСК ТЕСТОВ
================================

Тестирование count_words...
✓ count_words: все тесты пройдены

Тестирование save_results...
✓ save_results: все тесты пройдены

Тестирование граничных случаев...
✓ edge cases: все тесты пройдены

Тестирование process_text_file (интеграционное)...
✓ process_text_file: интеграционный тест пройден

Тестирование console функций...
```

