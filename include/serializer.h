#ifndef SERIALIZER_H
#define SERIALIZER_H

#include "list_node.h"
#include <string>

/// Сериализует список в бинарный файл outlet.out.
/// Формат: N (uint32_t), для каждого узла: len (uint32_t), data, rand_index (int32_t).
void serializeList(ListNode* head, const std::string& path);

/// Десериализует список из бинарного файла.
/// Возвращает указатель на голову списка, или nullptr для пустого списка.
/// Вызывающая сторона должна освободить память.
ListNode* deserializeList(const std::string& path);

#endif // SERIALIZER_H
