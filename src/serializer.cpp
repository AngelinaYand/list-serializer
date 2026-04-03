#include "serializer.h"
#include <fstream>
#include <stdexcept>
#include <vector>
#include <unordered_map>
#include <memory>
#include <cstdint>

namespace {

// Платформо-независимая запись (little-endian для переносимости)
void writeUint32(std::ostream& out, uint32_t value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    if (!out) {
        throw std::runtime_error("Failed to write uint32");
    }
}

void writeInt32(std::ostream& out, int32_t value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    if (!out) {
        throw std::runtime_error("Failed to write int32");
    }
}

void readUint32(std::istream& in, uint32_t& value, const char* what) {
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!in) {
        throw std::runtime_error(std::string("Failed to read ") + what);
    }
}

void readInt32(std::istream& in, int32_t& value, const char* what) {
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
    if (!in) {
        throw std::runtime_error(std::string("Failed to read ") + what);
    }
}

} // namespace

void serializeList(ListNode* head, const std::string& path) {
    // Собираем узлы в вектор для индексации
    std::vector<ListNode*> nodes;
    for (ListNode* p = head; p; p = p->next) {
        nodes.push_back(p);
    }

    const uint32_t n = static_cast<uint32_t>(nodes.size());

    std::ofstream out(path, std::ios::binary);
    if (!out) {
        throw std::runtime_error("Cannot create file: " + path);
    }

    writeUint32(out, n);

    std::unordered_map<ListNode*, uint32_t> ptrToIdx;
    for (uint32_t i = 0; i < n; ++i) {
        ptrToIdx[nodes[i]] = i;
    }

    for (uint32_t i = 0; i < n; ++i) {
        const std::string& data = nodes[i]->data;
        const uint32_t len = static_cast<uint32_t>(data.size());

        writeUint32(out, len);
        out.write(data.data(), static_cast<std::streamsize>(len));
        if (!out) {
            throw std::runtime_error("Failed to write data bytes at node " + std::to_string(i));
        }

        int32_t randIdx = -1;
        if (nodes[i]->rand) {
            auto it = ptrToIdx.find(nodes[i]->rand);
            if (it != ptrToIdx.end()) {
                randIdx = static_cast<int32_t>(it->second);
            }
        }
        writeInt32(out, randIdx);
    }
}

ListNode* deserializeList(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        throw std::runtime_error("Cannot open file: " + path);
    }

    uint32_t n = 0;
    readUint32(in, n, "node count");

    if (n == 0) {
        return nullptr;
    }

    // Читаем данные узлов (data, rand_index)
    std::vector<std::string> dataVec(n);
    std::vector<int32_t> randIdxVec(n);

    for (uint32_t i = 0; i < n; ++i) {
        uint32_t len = 0;
        readUint32(in, len, "data length");
        dataVec[i].resize(len);
        if (len > 0) {
            in.read(&dataVec[i][0], static_cast<std::streamsize>(len));
        }
        if (!in) {
            throw std::runtime_error("Failed to read data at node " + std::to_string(i));
        }

        readInt32(in, randIdxVec[i], "rand_index");
    }

    // unique_ptr дают защиту от утечек при исключениях, но внешний API остаётся ListNode*.
    std::vector<std::unique_ptr<ListNode>> ownedNodes;
    ownedNodes.reserve(n);
    std::vector<ListNode*> nodes(n);
    for (uint32_t i = 0; i < n; ++i) {
        ownedNodes.push_back(std::make_unique<ListNode>());
        nodes[i] = ownedNodes.back().get();
        nodes[i]->data = std::move(dataVec[i]);
    }

    for (uint32_t i = 0; i < n; ++i) {
        if (i > 0) nodes[i]->prev = nodes[i - 1];
        if (i < n - 1) nodes[i]->next = nodes[i + 1];
    }

    // Устанавливаем rand
    for (uint32_t i = 0; i < n; ++i) {
        int32_t idx = randIdxVec[i];
        if (idx == -1) {
            nodes[i]->rand = nullptr;
        } else {
            if (idx < 0 || static_cast<uint32_t>(idx) >= n) {
                throw std::runtime_error("Invalid rand_index " + std::to_string(idx) +
                    " at node " + std::to_string(i));
            }
            nodes[i]->rand = nodes[static_cast<uint32_t>(idx)];
        }
    }

    // Передаём владение вызывающему коду в виде raw pointers списка.
    for (auto& ptr : ownedNodes) {
        (void)ptr.release();
    }

    return nodes[0];
}
