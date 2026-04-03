#include "list_builder.h"
#include <stdexcept>
#include <vector>
#include <memory>

ListNode* buildList(const std::vector<ParsedNode>& parsed) {
    if (parsed.empty()) {
        return nullptr;
    }

    const size_t n = parsed.size();
    std::vector<std::unique_ptr<ListNode>> ownedNodes;
    ownedNodes.reserve(n);
    std::vector<ListNode*> nodes(n);

    // Создаём узлы; unique_ptr страхует от утечек при исключениях.
    for (size_t i = 0; i < n; ++i) {
        ownedNodes.push_back(std::make_unique<ListNode>());
        nodes[i] = ownedNodes.back().get();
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
                throw std::runtime_error("Invalid rand_index " + std::to_string(randIdx) +
                    " at node " + std::to_string(i) +
                    " (valid range: 0.." + std::to_string(n - 1) + " or -1)");
            }
            nodes[i]->rand = nodes[static_cast<size_t>(randIdx)];
        }
    }

    // API структуры фиксирован: наружу возвращаем raw pointer на голову.
    for (auto& ptr : ownedNodes) {
        (void)ptr.release();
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
