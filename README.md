# tinylog

Минималистичная header-only библиотека логирования и форматирования для C++20.
Формат задаётся compile-time строкой с полями `{}`, а типы аргументов
проверяются компилятором — без отдельного рантайма и без зависимости от
`<format>`.

```cpp
#include <tinylog.hpp>

int main()
{
    tinylog::println<"Hello, {}!">("tinylog");
    tinylog::println<"{} + {} = {}">(2, 2, 2 + 2);
}
```

## Возможности

- Один заголовок `tinylog/Inc/tinylog.hpp`, никаких `.cpp` и зависимостей —
  только стандартная библиотека.
- Формат — шаблонный параметр (`tinylog::print<"...">`), поэтому проверяется
  во время компиляции.
- Поля `{}` подставляются по порядку; `{{` и `}}` дают литеральные скобки.
- printf-преобразование (`%d`, `%s`, `%g`, …) выбирается автоматически по типу
  аргумента, указывать суффиксы длины не нужно.
- Литеральные `%` в строке формата экранируются автоматически.
- Логические и символьные типы корректно повышаются до `int`.
- Специальная поддержка `long long` под newlib (`nano.specs`), где нет
  `%lld`.
- Тонкая обёртка над `printf`/`snprintf`, так что размер кода и поведение
  вывода остаются предсказуемыми — в том числе на встраиваемых платформах.

## Требования

- Компилятор с поддержкой C++20 (`consteval`, `concepts`, `__VA_OPT__`):
  GCC, Clang или MSVC.
- CMake ≥ 3.14 — только для сборки примеров и тестов; сама библиотека
  подключается одним `#include`.

## Подключение

Заголовок лежит в `tinylog/Inc`, поэтому достаточно добавить этот каталог в
include-пути. Если используется CMake, доступна INTERFACE-цель `tinylog`:

```cmake
add_subdirectory(path/to/tinylog_repo)   # или add_subdirectory(tinylog)
target_link_libraries(my_target PRIVATE tinylog)
```

Цель сама выставляет `cxx_std_20` и нужный include-каталог.

### Подключение через CPM.cmake

Релизы публикуют готовый архив `TinyLog_v<version>.zip`, который CPM.cmake
скачивает и подключает как обычный CMake-проект:

```cmake
CPMAddPackage(
    NAME tinylog
    VERSION 1.0.0
    URL https://github.com/embeddteam/Tinylog_Pkg_Cpp/releases/download/v1.0.0/TinyLog_v1.0.0.zip
    URL_HASH SHA256=<хеш из TinyLog_v1.0.0.zip.sha256>
)

target_link_libraries(my_target PRIVATE tinylog)
```

Рядом с архивом лежит файл `TinyLog_v<version>.zip.sha256` — его содержимое
можно подставить в `URL_HASH` (необязательно, но защищает от подмены архива).
В архиве нет тестов и примеров: CPM собирает только INTERFACE-цель `tinylog`.

## API

### `tinylog::print<Format>(args...)`

Печатает результат в `stdout` и возвращает число выведенных символов
(как `std::printf`).

```cpp
tinylog::print<"2 + 2 = ">();
tinylog::print<"{}">(2 + 2);          // "4"
```

### `tinylog::println<Format>(args...)`

То же, что `print`, но добавляет ровно один `\n` в конец. Существует перегрузка
`tinylog::println()` без аргументов — она просто печатает перевод строки.

```cpp
tinylog::println<"{} and {}">(-42, 1.5);   // "-42 and 1.5\n"
tinylog::println();
```

### `tinylog::format_n<Format>(buffer, size, args...)`

Форматирует в буфер по семантике `std::snprintf`:

- возвращает число символов, которое потребовалось бы для полного результата,
  даже если вывод обрезан;
- всегда оставляет `'\0'` при `size > 0`;
- `format_n<Format>(nullptr, 0, ...)` возвращает требуемую длину, ничего не
  записывая.

```cpp
char buffer[64]{};
const int written = tinylog::format_n<"{} + {} = {}">(buffer, sizeof buffer, 20, 22, 42);
// buffer == "20 + 22 = 42", written == 12
```

### Формат-теги `_fmt`

Литерал `_fmt` создаёт переиспользуемый `constexpr`-тег. Он удобен, когда
формат хранится в переменной; при этом строка по-прежнему проверяется на этапе
компиляции.

```cpp
constexpr auto pair = "[{}: {}]"_fmt;

char buffer[32]{};
tinylog::format_n(buffer, sizeof buffer, pair, "answer", 42);  // "[answer: 42]"
tinylog::println(pair, "pi", 3.5);

// Перегрузка для массива сама выводит размер буфера.
char text[32]{};
tinylog::format_n(text, pair, "x", 1);
```

Пустой тег `""_fmt` форматирует пустую строку (полезно как значение по
умолчанию для «нет формата»).

### Макросы

Для случаев, когда нужен обычный строковый литерал без шаблонного синтаксиса:

| Макрос | Аналог |
| --- | --- |
| `TINYLOG_PRINT(fmt, ...)` | `tinylog::print<fmt>(__VA_ARGS__)` |
| `TINYLOG_PRINTLN(fmt, ...)` | `tinylog::println<fmt>(__VA_ARGS__)` |
| `TINYLOG_FORMAT_N(buffer, ...)` | `tinylog::format_n<fmt>(...)` |

```cpp
TINYLOG_PRINTLN("{} + {} = {}", 40, 2, 42);

char buffer[64]{};
int written = TINYLOG_FORMAT_N(buffer, sizeof buffer, "{} * {} = {}", 6, 7, 42);
written = TINYLOG_FORMAT_N(buffer, "answer = {}", 42);   // размер массива выводится
```

`TINYLOG_FORMAT_N` принимает и указатель с явным размером, и массив.

## Синтаксис формата

| В формате | Результат |
| --- | --- |
| `{}` | следующий аргумент |
| `{{` | `{` |
| `}}` | `}` |
| `%` | `%` (автоматически превращается в `%%` для printf) |
| любой другой текст | без изменений |

Количество полей `{}` должно совпадать с числом аргументов.

## Поддерживаемые типы аргументов

| Тип | Преобразование |
| --- | --- |
| `char` | `%c` |
| `bool`, `signed char` | `%d` (с повышением) |
| `unsigned char` | `%u` (с повышением) |
| `short`, `unsigned short` | `%hd`, `%hu` |
| `int`, `unsigned int` | `%d`, `%u` |
| `long`, `unsigned long` | `%ld`, `%lu` |
| `long long`, `unsigned long long` | `%lld`, `%llu` |
| `float`, `double`, `long double` | `%g`, `%g`, `%Lg` |
| `char*`, `const char*` | `%s` |

`bool` печатается как `1`/`0`, `char` — как символ. Строки `std::string` не
поддерживаются напрямую: передавайте `s.c_str()`.

## Проверки на этапе компиляции

Строка формата и типы аргументов анализируются `consteval`-функцией, поэтому
следующие ошибки — это ошибки компиляции, а не тихие баги в рантайме:

- неверное экранирование скобок (`{`, `}` без пары);
- число полей `{}` не совпадает с числом аргументов;
- в строке формата есть встроенный `NUL`;
- для типа аргумента нет printf-преобразования.

Каждый случай оформлен отдельным `static_assert` с понятным сообщением,
например:

```
static assertion failed: Number of {} fields must match arguments
static assertion failed: Unsupported argument type for {}
```

## Сборка, примеры и тесты

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Опции CMake:

| Опция | По умолчанию | Назначение |
| --- | --- | --- |
| `TINYLOG_BUILD_TESTS` | `ON` | собирать тесты и регистрировать их в CTest |
| `TINYLOG_BUILD_EXAMPLES` | `ON` | собирать примеры |

Примеры кладутся в `<build>/examples/`, агрегатная цель — `tinylog_examples`,
отдельные цели — `tinylog_example_<name>`.

| Пример | Что показывает |
| --- | --- |
| `examples/hello.cpp` | `print`/`println`, поля `{}`, экранирование скобок |
| `examples/format_n.cpp` | форматирование в буфер, измерение длины и обрезка |
| `examples/fmt_literal.cpp` | переиспользуемые теги `_fmt` |
| `examples/macros.cpp` | `TINYLOG_PRINT`, `TINYLOG_PRINTLN`, `TINYLOG_FORMAT_N` |

Тесты, помимо обычных проверок вывода, содержат `compile_fail`-кейсы: каждый
из них должен быть отвергнут компилятором, причём перед негативным кейсом
компилируется позитивный контрольный файл.

### Релизы

Версия проекта хранится в `tinylog/VERSION` (формат `x.y.z`). Релиз запускается
вручную из GitHub Actions workflow `Release`: он собирает библиотеку, прогоняет
тесты, проверяет, что получившийся архив подключается через CMake, и публикует
GitHub Release с тегом `v<version>` и ассетами:

- `TinyLog_v<version>.zip` — архив для CPM.cmake;
- `TinyLog_v<version>.zip.sha256` — контрольная сумма архива.

Перед запуском достаточно поменять номер в `tinylog/VERSION` и закоммитить его.

## Структура репозитория

```
CMakeLists.txt              # корневой проект: библиотека, примеры, тесты
tinylog/
  CMakeLists.txt            # INTERFACE-цель tinylog
  VERSION                   # версия, которую публикует релизный workflow
  Inc/tinylog.hpp           # вся библиотека
packaging/CMakeLists.txt    # CMake-проект для архива релиза (только цель tinylog)
.github/workflows/          # CI: ручной релиз с архивом для CPM.cmake
examples/                   # примеры использования
tests/                      # тесты CTest + compile_fail-кейсы
```

## Ограничения

- Формат всегда должен быть доступен на этапе компиляции: строку из рантайма
  подставить нельзя (используйте `""_fmt` и обычный `std::printf`, если формат
  действительно динамический).
- Нет пользовательских форматов/спецификаторов: тип аргумента определяет
  единственное printf-преобразование. Для настройки ширины и точности
  используйте `std::printf` напрямую.
- Вывод идёт напрямую в `stdout` через `std::printf`; перенаправление, цвета и
  уровни логирования не входят в библиотеку.
