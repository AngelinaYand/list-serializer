#include "list_builder.h"
#include <stdexcept>
#include <vector>

ListNode* buildList(const std::vector<ParsedNode>& parsed) {
    if (parsed.empty()) {
        return nullptr;
    }

    const size_t n = parsed.size();
    std::vector<ListNode*> nodes(n);

    // Создаём узлы и связываем prev/next
    for (size_t i = 0; i < n; ++i) {
        nodes[i] = new ListNode{};
        nodes[i]->data = parsed[i].first;
    }

    for (size_t i = 0; i < n; ++i) {
        if (i > 0) {
            nodes[i]->prev = nodes[i - 1];
        }
        if (i < n - 1) {
            nodes[i]->next = nodes[i + 1];
        }
    }

    // Устанавливаем rand-указатели
    for (size_t i = 0; i < n; ++i) {
        int randIdx = parsed[i].second;
        if (randIdx == -1) {
            nodes[i]->rand = nullptr;
        } else {
            if (randIdx < 0 || static_cast<size_t>(randIdx) >= n) {
                freeList(nodes[0]);
                throw std::runtime_error("Invalid rand_index " + std::to_string(randIdx) +
                    " at node " + std::to_string(i) +
                    " (valid range: 0.." + std::to_string(n - 1) + " or -1)");
            }
            nodes[i]->rand = nodes[static_cast<size_t>(randIdx)];
        }
    }

    return nodes[0];
}

void freeList(ListNode* head) {
    while (head) {
        ListNode* next = head->next;
        delete head;
        head = next;
    }
}
