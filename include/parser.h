#ifndef PARSER_H
#define PARSER_H

#include <string>
#include <vector>
#include <utility>

/// Результат парсинга одной строки: (data, rand_index)
using ParsedNode = std::pair<std::string, int>;

/// Парсит файл inlet.in. Каждая строка: <data>;<rand_index>
/// Возвращает вектор пар (data, rand_index).
/// При ошибке выбрасывает std::runtime_error.
std::vector<ParsedNode> parseInputFile(const std::string& path);

#endif // PARSER_H
