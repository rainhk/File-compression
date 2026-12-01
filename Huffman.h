#pragma once

#include <cstdint>
#include <vector>

class Huffman {
public:
    std::vector<uint8_t> huffmanEncode(const std::vector<uint8_t>& input);
    std::vector<uint8_t> huffmanDecode(const std::vector<uint8_t>& input);
};
