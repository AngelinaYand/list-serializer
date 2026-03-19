#ifndef LIST_BUILDER_H
#define LIST_BUILDER_H

#include "list_node.h"
#include "parser.h"

/// Создаёт двусвязный список из результата парсинга.
/// Возвращает указатель на голову списка, или nullptr для пустого списка.
/// Вызывающая сторона должна освободить память через freeList().
ListNode* buildList(const std::vector<ParsedNode>& parsed);

/// Освобождает память списка.
void freeList(ListNode* head);

#endif // LIST_BUILDER_H
