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

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Makefile

```bash
make
```

## Запуск

```bash
./list_serializer   # или list_serializer.exe на Windows
```

Программа читает `inlet.in`, строит список, записывает бинарный файл `outlet.out`.

## Обработка ошибок

- Отсутствие `inlet.in` — сообщение в stderr, код возврата 1
- Некорректный формат строки — описание ошибки, код 1
- Недопустимый `rand_index` (вне [0, N-1] или не -1) — код 1
