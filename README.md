# Сериализация двусвязного списка с rand-указателями

Программа на C++17 для чтения, построения и сериализации двусвязного списка `ListNode` с дополнительным указателем `rand`.

## Структура проекта

```
/
├── src/
│   ├── main.cpp       — точка входа
│   ├── parser.cpp     — парсинг inlet.in
│   ├── list_builder.cpp — построение списка
│   └── serializer.cpp — сериализация/десериализация
├── include/
│   ├── list_node.h
│   ├── parser.h
│   ├── list_builder.h
│   └── serializer.h
├── CMakeLists.txt
├── Makefile
├── inlet.in           — пример входного файла
└── README.md
```

## Формат входного файла (inlet.in)

Каждая строка — узел в формате `<data>;<rand_index>`:

- `<data>` — строка (до 1000 символов, поддержка UTF-8, пробелы, спецсимволы)
- `<rand_index>` — индекс узла для `rand` (0-based) или `-1` для `nullptr`

Разделитель — последний символ `;` в строке (в `data` может быть `;`).

## Формат бинарного файла (outlet.out)

- `N` (uint32_t) — количество узлов
- Для каждого узла:
  - `len` (uint32_t) — длина строки data
  - `data` (len байт) — содержимое
  - `rand_index` (int32_t) — индекс узла для rand или -1

## Сборка

### CMake

Команды ниже предполагают Windows и PowerShell.

```powershell
mkdir build
cd build
cmake ..
cmake --build .
```

### Makefile

Этот вариант подходит для Windows, если у вас установлен `make` и компилятор `g++` (например, MinGW/MSYS2).

```powershell
make
```

## Запуск

### 1) Подготовьте входной файл

- Файл **обязан** называться `inlet.in`
- Файл должен лежать в **корне проекта**, рядом с `README.md` (т.е. в папке `list_serializer/`)

Пример:

```
Hello;1
World;0
Строка UTF-8;-1
data with ; semicolons ; inside;2
```

### 2) Соберите программу

Выберите один из способов.

#### Вариант A: Makefile (Linux/macOS и Windows с MinGW/MSYS2)

Из корня проекта:

```powershell
make
```

На выходе появится исполняемый файл `list_serializer` (на Windows может быть `list_serializer.exe`).

#### Вариант B: CMake (Windows)

Из корня проекта:

```powershell
mkdir build
cd build
cmake ..
cmake --build .
```

### 3) Запустите

Важно: программа ищет `inlet.in` в **текущей рабочей директории**.

#### Запуск после Makefile

Windows (PowerShell), если получился `list_serializer.exe`:

```powershell
.\list_serializer.exe
```

#### Запуск после CMake

Если вы собирали через `build/`, исполняемый файл лежит в `build/`. Тогда:

Windows (PowerShell):

```powershell
.\list_serializer.exe
```

При этом **положите `inlet.in` рядом с исполняемым файлом** (например, в `build/`), либо запускайте из корня проекта так, чтобы `inlet.in` был найден.

Пример запуска из корня проекта после сборки CMake (чтобы `inlet.in` из корня точно находился):

```powershell
cd d:\Cursor\list_serializer
.\build\list_serializer.exe
```

### 4) Результат работы

- Создаётся бинарный файл `outlet.out` в той же директории, откуда запущена программа.
- При ошибке программа печатает сообщение в `stderr` и возвращает код `1`.

## Автотесты

### CMake (CTest)

```powershell
mkdir build
cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

### Makefile

```powershell
make test
```

## Обработка ошибок

- Отсутствие `inlet.in` — сообщение в stderr, код возврата 1
- Некорректный формат строки — описание ошибки, код 1
- Недопустимый `rand_index` (вне [0, N-1] или не -1) — код 1
