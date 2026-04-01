#ifndef TEST_UTIL_H
#define TEST_UTIL_H

#include "list_node.h"
#include <stdexcept>
#include <string>
#include <vector>
#include <unordered_map>
#include <fstream>
#include <cstdint>

namespace testutil {

inline void fail(const std::string& msg) {
    throw std::runtime_error(msg);
}

#define TEST_ASSERT(cond) \
    do { \
        if (!(cond)) { \
            ::testutil::fail(std::string("Assertion failed: ") + #cond + \
                             " (" + __FILE__ + ":" + std::to_string(__LINE__) + ")"); \
        } \
    } while (0)

#define TEST_ASSERT_EQ(a, b) \
    do { \
        const auto& _a = (a); \
        const auto& _b = (b); \
        if (!((_a) == (_b))) { \
            ::testutil::fail(std::string("Assertion failed: ") + #a + " == " + #b + \
                             " (" + __FILE__ + ":" + std::to_string(__LINE__) + ")"); \
        } \
    } while (0)

inline std::vector<ListNode*> collectNodes(ListNode* head) {
    std::vector<ListNode*> nodes;
    for (auto* p = head; p; p = p->next) nodes.push_back(p);
    return nodes;
}

inline void assertDoublyLinkedIntegrity(ListNode* head) {
    if (!head) return;
    TEST_ASSERT(head->prev == nullptr);
    auto* prev = static_cast<ListNode*>(nullptr);
    for (auto* p = head; p; p = p->next) {
        TEST_ASSERT(p->prev == prev);
        if (p->next) TEST_ASSERT(p->next->prev == p);
        prev = p;
    }
}

inline void assertListsEqualByContentAndRand(ListNode* a, ListNode* b) {
    auto an = collectNodes(a);
    auto bn = collectNodes(b);
    TEST_ASSERT_EQ(an.size(), bn.size());

    const size_t n = an.size();
    std::unordered_map<ListNode*, size_t> aIndex;
    std::unordered_map<ListNode*, size_t> bIndex;
    aIndex.reserve(n);
    bIndex.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        aIndex[an[i]] = i;
        bIndex[bn[i]] = i;
    }

    for (size_t i = 0; i < n; ++i) {
        TEST_ASSERT_EQ(an[i]->data, bn[i]->data);

        const auto* ar = an[i]->rand;
        const auto* br = bn[i]->rand;

        const int aRandIdx = ar ? static_cast<int>(aIndex.at(const_cast<ListNode*>(ar))) : -1;
        const int bRandIdx = br ? static_cast<int>(bIndex.at(const_cast<ListNode*>(br))) : -1;
        TEST_ASSERT_EQ(aRandIdx, bRandIdx);
    }

    assertDoublyLinkedIntegrity(a);
    assertDoublyLinkedIntegrity(b);
}

inline std::string writeTempFile(const std::string& path, const std::string& contents, bool binary = false) {
    std::ofstream out;
    auto mode = std::ios::out | std::ios::trunc;
    if (binary) mode |= std::ios::binary;
    out.open(path, mode);
    if (!out) fail("Cannot create temp file: " + path);
    out.write(contents.data(), static_cast<std::streamsize>(contents.size()));
    if (!out) fail("Failed to write temp file: " + path);
    return path;
}

} // namespace testutil

#endif // TEST_UTIL_H

