#include "parser.h"
#include "list_builder.h"
#include "serializer.h"
#include "test_util.h"

#include <iostream>
#include <string>
#include <stdexcept>
#include <random>

namespace {

void test_parser_valid_basic() {
    const std::string path = "tests_tmp_inlet.in";
    testutil::writeTempFile(path, "Hello;1\nWorld;0\nUTF-8 строка; -1\n");

    auto parsed = parseInputFile(path);
    TEST_ASSERT_EQ(parsed.size(), static_cast<size_t>(3));
    TEST_ASSERT_EQ(parsed[0].first, std::string("Hello"));
    TEST_ASSERT_EQ(parsed[0].second, 1);
    TEST_ASSERT_EQ(parsed[1].first, std::string("World"));
    TEST_ASSERT_EQ(parsed[1].second, 0);
    TEST_ASSERT_EQ(parsed[2].first, std::string("UTF-8 строка"));
    TEST_ASSERT_EQ(parsed[2].second, -1);
}

void test_parser_last_semicolon_split() {
    const std::string path = "tests_tmp_inlet2.in";
    testutil::writeTempFile(path, "a;b;c;2\n");
    auto parsed = parseInputFile(path);
    TEST_ASSERT_EQ(parsed.size(), static_cast<size_t>(1));
    TEST_ASSERT_EQ(parsed[0].first, std::string("a;b;c"));
    TEST_ASSERT_EQ(parsed[0].second, 2);
}

void test_parser_invalid_no_semicolon() {
    const std::string path = "tests_tmp_inlet3.in";
    testutil::writeTempFile(path, "no_separator_here\n");
    bool threw = false;
    try {
        (void)parseInputFile(path);
    } catch (const std::exception&) {
        threw = true;
    }
    TEST_ASSERT(threw);
}

void test_parser_invalid_rand_index() {
    const std::string path = "tests_tmp_inlet4.in";
    testutil::writeTempFile(path, "data;not_an_int\n");
    bool threw = false;
    try {
        (void)parseInputFile(path);
    } catch (const std::exception&) {
        threw = true;
    }
    TEST_ASSERT(threw);
}

void test_roundtrip_serialize_deserialize() {
    // Создаём список через buildList (проверит корректность rand_index)
    std::vector<ParsedNode> parsed = {
        {"node0", 2},
        {"node1;with;semicolons", 0},
        {"узел2 UTF-8", -1},
        {"node3", 3}
    };

    ListNode* head = buildList(parsed);
    TEST_ASSERT(head != nullptr);
    testutil::assertDoublyLinkedIntegrity(head);

    const std::string binPath = "tests_tmp_outlet.bin";
    serializeList(head, binPath);

    ListNode* restored = deserializeList(binPath);
    TEST_ASSERT(restored != nullptr);

    testutil::assertListsEqualByContentAndRand(head, restored);

    freeList(head);
    freeList(restored);
}

void test_roundtrip_empty_list() {
    const std::string binPath = "tests_tmp_empty.bin";
    serializeList(nullptr, binPath);
    ListNode* restored = deserializeList(binPath);
    TEST_ASSERT(restored == nullptr);
}

void test_roundtrip_single_node() {
    std::vector<ParsedNode> parsed = {
        {"single node", -1}
    };

    ListNode* head = buildList(parsed);
    TEST_ASSERT(head != nullptr);
    TEST_ASSERT(head->prev == nullptr);
    TEST_ASSERT(head->next == nullptr);
    TEST_ASSERT(head->rand == nullptr);

    const std::string binPath = "tests_tmp_single.bin";
    serializeList(head, binPath);
    ListNode* restored = deserializeList(binPath);
    TEST_ASSERT(restored != nullptr);
    testutil::assertListsEqualByContentAndRand(head, restored);

    freeList(head);
    freeList(restored);
}

void test_roundtrip_random_rand_links() {
    constexpr size_t kCount = 128;
    std::vector<ParsedNode> parsed;
    parsed.reserve(kCount);

    std::mt19937 rng(42);
    std::uniform_int_distribution<int> randIndexDist(-1, static_cast<int>(kCount - 1));
    for (size_t i = 0; i < kCount; ++i) {
        parsed.emplace_back("node_" + std::to_string(i), randIndexDist(rng));
    }

    ListNode* head = buildList(parsed);
    const std::string binPath = "tests_tmp_random.bin";
    serializeList(head, binPath);
    ListNode* restored = deserializeList(binPath);
    testutil::assertListsEqualByContentAndRand(head, restored);

    freeList(head);
    freeList(restored);
}

void test_roundtrip_large_data_payload() {
    const std::string large(1000, 'x');
    std::vector<ParsedNode> parsed = {
        {large, -1},
        {"middle", 0},
        {large + "_tail", 1}
    };

    ListNode* head = buildList(parsed);
    const std::string binPath = "tests_tmp_large.bin";
    serializeList(head, binPath);
    ListNode* restored = deserializeList(binPath);
    testutil::assertListsEqualByContentAndRand(head, restored);

    freeList(head);
    freeList(restored);
}

void test_buildList_invalid_rand_index_throws() {
    std::vector<ParsedNode> parsed = {
        {"a", 0},
        {"b", 100} // invalid
    };

    bool threw = false;
    try {
        (void)buildList(parsed);
    } catch (const std::exception&) {
        threw = true;
    }
    TEST_ASSERT(threw);
}

} // namespace

int main() {
    try {
        test_parser_valid_basic();
        test_parser_last_semicolon_split();
        test_parser_invalid_no_semicolon();
        test_parser_invalid_rand_index();
        test_roundtrip_empty_list();
        test_roundtrip_single_node();
        test_roundtrip_random_rand_links();
        test_roundtrip_large_data_payload();
        test_buildList_invalid_rand_index_throws();
        test_roundtrip_serialize_deserialize();

        std::cout << "All tests passed.\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed: " << e.what() << "\n";
        return 1;
    }
}

