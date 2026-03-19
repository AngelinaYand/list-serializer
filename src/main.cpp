/**
 * Программа сериализации/десериализации двусвязного списка с rand-указателями.
 * Читает inlet.in, строит список, сериализует в outlet.out, десериализует обратно.
 */

#include "parser.h"
#include "list_builder.h"
#include "serializer.h"
#include <iostream>
#include <exception>

int main() {
    try {
        // 1. Парсинг inlet.in
        auto parsed = parseInputFile("inlet.in");

        // 2. Построение двусвязного списка
        ListNode* head = buildList(parsed);

        // 3. Сериализация в outlet.out
        serializeList(head, "outlet.out");

        // Освобождение исходного списка
        freeList(head);

        // 4. Десериализация из outlet.out
        head = deserializeList("outlet.out");

        // Освобождение десериализованного списка
        freeList(head);

        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
}
