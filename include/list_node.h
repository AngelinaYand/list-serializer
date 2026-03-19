#ifndef LIST_NODE_H
#define LIST_NODE_H

#include <string>

struct ListNode {
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* rand = nullptr;
    std::string data;
};

#endif // LIST_NODE_H
