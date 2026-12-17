# Отчёт по практическому заданию №8 (Вариант 1)

## Анализ ошибки: `fatal error: validator.h: No such file or directory`

1. **Почему возникает ошибка:**
   Компилятор `g++` не может найти заголовочный файл `validator.h`, указанный в директиве `#include "validator.h"`. Чаще всего это происходит по одной из причин:
   - файл `validator.h` забыли добавить в репозиторий (`git add` / `git commit` / `git push`);
   - файл переименован или допущена ошибка в регистре букв (в Linux, где работает раннер `ubuntu-latest`, `Validator.h` и `validator.h` — разные файлы);
   - файл находится в другой директории, и компилятору не передан путь поиска через флаг `-I`.

2. **На каком шаге CI падает сборка:**
   Сборка падает на шаге **`Compile with warnings`** (этап препроцессинга во время компиляции). При этом шаг **`Upload build log artifact`** всё равно выполняется благодаря параметру `if: always()`, поэтому `build.log` с текстом ошибки доступен в артефактах.

3. **Как исправить:**
   - убедиться, что файл называется точно `validator.h` и лежит в корне проекта рядом с `validator.cpp` и `test_main.cpp`;
   - добавить его в Git и отправить в репозиторий:
     ```bash
     git add validator.h
     git commit -m "Add missing validator.h"
     git push
     ```
   - если файл специально хранится в подпапке (например, `include/`), указать её в команде компиляции в `.github/workflows/ci.yml`:
     `g++ -Wall -Wextra -Iinclude validator.cpp test_main.cpp -o test_app`

## Итоги проверки трёх типов ошибок (Шаг 4)

- **Ошибка компиляции:** удалена `;` после `return hasDigit` в `validator.cpp` — в логе получено `error: expected ';' before '}' token`, исправлено возвратом `;`.
- **Ошибка линковки:** убран `validator.cpp` из команды `g++` в `ci.yml` — в логе получено `undefined reference to 'isPasswordValid(...)'`, исправлено возвратом `validator.cpp`.
- **Ошибка теста:** изменено ожидание в `test_main.cpp` на `assert(isPasswordValid("abc1") == true);` — в логе шага `Run tests` получено `Assertion failed`, исправлено возвратом `false`.