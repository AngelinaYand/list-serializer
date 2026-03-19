#include "serializer.h"
#include <fstream>
#include <stdexcept>
#include <vector>
#include <unordered_map>
#include <cstdint>

namespace {

using uint32_le = uint32_t;
using int32_le = int32_t;

// Платформо-независимая запись (little-endian для переносимости)
void writeUint32(std::ostream& out, uint32_t value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

void writeInt32(std::ostream& out, int32_t value) {
    out.write(reinterpret_cast<const char*>(&value), sizeof(value));
}

void readUint32(std::istream& in, uint32_t& value) {
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
}

void readInt32(std::istream& in, int32_t& value) {
    in.read(reinterpret_cast<char*>(&value), sizeof(value));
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

    uint32_t n;
    readUint32(in, n);
    if (!in) {
        throw std::runtime_error("Failed to read node count");
    }

    if (n == 0) {
        return nullptr;
    }

    // Читаем данные узлов (data, rand_index)
    std::vector<std::string> dataVec(n);
    std::vector<int32_t> randIdxVec(n);

    for (uint32_t i = 0; i < n; ++i) {
        uint32_t len;
        readUint32(in, len);
        if (!in) {
            throw std::runtime_error("Failed to read data length at node " + std::to_string(i));
        }
        dataVec[i].resize(len);
        in.read(&dataVec[i][0], static_cast<std::streamsize>(len));
        if (!in || in.gcount() != static_cast<std::streamsize>(len)) {
            throw std::runtime_error("Failed to read data at node " + std::to_string(i));
        }

        readInt32(in, randIdxVec[i]);
        if (!in) {
            throw std::runtime_error("Failed to read rand_index at node " + std::to_string(i));
        }
    }

    // Создаём узлы и связываем prev/next
    std::vector<ListNode*> nodes(n);
    for (uint32_t i = 0; i < n; ++i) {
        nodes[i] = new ListNode{};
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
                for (auto* node : nodes) delete node;
                throw std::runtime_error("Invalid rand_index " + std::to_string(idx) +
                    " at node " + std::to_string(i));
            }
            nodes[i]->rand = nodes[static_cast<uint32_t>(idx)];
        }
    }

    return nodes[0];
}
