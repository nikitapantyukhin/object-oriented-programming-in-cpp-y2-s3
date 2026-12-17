# Лабораторная работа №6 — STL и принципы SOLID

## Вариант 17 — Кафедра

Реализована программа для работы с тремя таблицами: преподавателями, дисциплинами и учебными нагрузками.

| Сущность | Поля |
|---|---|
| `Teacher` | `id`, `name` |
| `Discipline` | `id`, `name` |
| `Workload` | `id`, `teacherId`, `disciplineId`, `hours` |

Основная сущность `Workload` представлена двумя производными классами:

- **Lecture** — лекционная нагрузка.
- **Practice** — практическая нагрузка.

Метод `weightedHours()` рассчитывает приведённое количество часов:
- **Lecture:** `hours * 1.5`.
- **Practice:** `hours`.

Коэффициенты выбраны условно для демонстрации полиморфизма.

## Структура классов

```text
Workload (абстрактный класс)
├── Lecture
└── Practice

Criterion (абстрактный класс)
├── HoursCriterion
└── DisciplineCriterion

Department — хранилище данных
CommandService — изменение данных
QueryService — чтение и обработка данных
```

`Workload` объявляет чисто виртуальные методы `type()` и `weightedHours()`. Виртуальный деструктор обеспечивает корректное удаление наследников.

`Department` хранит преподавателей и дисциплины в `std::map`, а нагрузки — в `std::vector<std::unique_ptr<Workload>>`. Умные указатели обеспечивают автоматическое освобождение памяти.

Критерии поиска наследуются от абстрактного класса `Criterion` и реализуют метод `matches()`. Поиск выполняется по минимальному количеству часов или идентификатору дисциплины.

`CommandService` отвечает за добавление, изменение и удаление записей, а `QueryService` — за поиск, подсчёт, вычисление суммы, среднего значения и формирование топ-N.

Программа использует стандартные алгоритмы STL: `find_if`, `copy_if`, `count_if`, `accumulate`, `sort` и `erase_if`.

Реализованы принципы SOLID, CQRS и слабой связанности. Новые виды нагрузки и критерии поиска добавляются через наследование и регистрацию фабрик в `main.cpp` без изменения существующих алгоритмов и логики меню.

## Структура проекта

```text
lab6/
├── src/
│   ├── workload.h
│   ├── workload.cpp
│   ├── department.h
│   ├── department.cpp
│   ├── criterion.h
│   ├── criterion.cpp
│   ├── services.h
│   └── services.cpp
├── tests/
│   └── test_variant.cpp
├── main.cpp
├── CMakeLists.txt
├── README.md
└── .gitignore
```

## Сборка

Из корня репозитория:

```bash
cmake -S lab6 -B lab6/build
cmake --build lab6/build
```

## Запуск

```bash
./lab6/build/lab6_main
```

В меню можно добавлять, находить, изменять и удалять преподавателей, дисциплины и нагрузки, выполнять поиск по критериям, подсчитывать записи, вычислять сумму и среднее количество часов, выводить топ-N и удалять нагрузки по условию.

## Тесты

```bash
ctest --test-dir lab6/build --output-on-failure
```

В `tests/test_variant.cpp` реализовано 22 теста Google Test. Проверяются классы нагрузок, операции с данными, критерии поиска, связи между таблицами, обработка ошибок, алгоритмы STL и расширяемость программы.

Для проверки памяти с AddressSanitizer (включая LeakSanitizer в Linux):

```bash
cmake -S lab6 -B lab6/build-asan -DCMAKE_CXX_FLAGS="-fsanitize=address -fno-omit-frame-pointer" -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address"
cmake --build lab6/build-asan
ASAN_OPTIONS=detect_leaks=1 ctest --test-dir lab6/build-asan --output-on-failure
```