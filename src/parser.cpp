#include "parser.h"
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <cstdint>
#include <limits>

namespace {

constexpr size_t MAX_DATA_LEN = 1000;
constexpr size_t MAX_NODES = 1'000'000;

/// Извлекает data и rand_index из строки формата "<data>;<rand_index>"
/// data может содержать ';' - разделитель только последний ';' перед числом
ParsedNode parseLine(const std::string& line, size_t lineNum) {
    // Ищем последний ';' (разделитель между data и rand_index)
    auto lastSemicolon = line.rfind(';');
    if (lastSemicolon == std::string::npos) {
        throw std::runtime_error("Line " + std::to_string(lineNum) +
            ": missing ';' separator");
    }

    std::string data = line.substr(0, lastSemicolon);
    std::string indexStr = line.substr(lastSemicolon + 1);

    if (data.length() > MAX_DATA_LEN) {
        throw std::runtime_error("Line " + std::to_string(lineNum) +
            ": data exceeds 1000 characters");
    }

    // Парсим rand_index
    std::istringstream iss(indexStr);
    long long idx;
    if (!(iss >> idx) || !iss.eof()) {
        throw std::runtime_error("Line " + std::to_string(lineNum) +
            ": invalid rand_index");
    }
    if (idx < -1 || idx > static_cast<long long>(std::numeric_limits<int>::max())) {
        throw std::runtime_error("Line " + std::to_string(lineNum) +
            ": rand_index out of range");
    }
    return {data, static_cast<int>(idx)};
}

} // namespace

std::vector<ParsedNode> parseInputFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    std::vector<ParsedNode> result;
    std::string line;
    size_t lineNum = 0;

    while (std::getline(in, line)) {
        ++lineNum;
        // Пропускаем пустые строки
        if (line.empty()) {
            continue;
        }
        if (result.size() >= MAX_NODES) {
            throw std::runtime_error("Exceeded maximum nodes (10^6)");
        }
        result.push_back(parseLine(line, lineNum));
    }

    return result;
}
