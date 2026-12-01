#include "Huffman.h"
#include <stdexcept>
#include <string>

using namespace std;

struct HuffmanNode {
    uint64_t frequency = 0;
    int value = -1;
    int children[2] = {-1, -1}; // Left and right node indices.
};

static int removeSmallest(const vector<HuffmanNode>& nodes, vector<int>& roots) {
    size_t smallest = 0;
    for (size_t i = 1; i < roots.size(); i++) {
        if (nodes[roots[i]].frequency < nodes[roots[smallest]].frequency) {
            smallest = i;
        }
    }
    int node = roots[smallest];
    roots.erase(roots.begin() + smallest);
    return node;
}

static void generateCodes(const vector<HuffmanNode>& nodes, int index,
                          const string& code, string codes[256]) {
    const HuffmanNode& node = nodes[index];
    if (node.value != -1) {
        if (code.empty()) codes[node.value] = "0";
        else codes[node.value] = code;
    } else {
        generateCodes(nodes, node.children[0], code + "0", codes);
        generateCodes(nodes, node.children[1], code + "1", codes);
    }
}

// Pad a short group of bits with zeros on the right.
static uint8_t packByte(const string& bits) {
    int byte = 0;
    for (size_t i = 0; i < 8; i++) {
        byte *= 2;
        if (i < bits.size()) byte += bits[i] - '0';
    }
    return byte;
}

static int readBit(const vector<uint8_t>& input, size_t start, uint64_t bit) {
    static const int weights[8] = {128, 64, 32, 16, 8, 4, 2, 1};
    int byte = input[start + bit / 8];
    return (byte / weights[bit % 8]) % 2;
}

vector<uint8_t> Huffman::huffmanEncode(const vector<uint8_t>& input) {
    uint64_t frequencies[256] = {};
    for (uint8_t value : input) frequencies[value]++;

    vector<HuffmanNode> nodes;
    vector<int> roots;
    for (int value = 0; value < 256; value++) {
        if (frequencies[value] > 0) {
            roots.push_back(nodes.size());
            nodes.push_back({frequencies[value], value});
        }
    }

    int symbols = roots.size();
    while (roots.size() > 1) {
        int left = removeSmallest(nodes, roots);
        int right = removeSmallest(nodes, roots);
        uint64_t frequency = nodes[left].frequency + nodes[right].frequency;
        roots.push_back(nodes.size());
        nodes.push_back({frequency, -1, {left, right}});
    }

    string codes[256];
    if (!roots.empty()) generateCodes(nodes, roots[0], "", codes);

    uint64_t bitCount = 0;
    for (int value = 0; value < 256; value++) {
        bitCount += frequencies[value] * codes[value].size();
    }

    // Store the symbol count and payload bit count in big-endian order.
    vector<uint8_t> output(10);
    output[0] = symbols / 256;
    output[1] = symbols % 256;
    for (int i = 9; i >= 2; i--) {
        output[i] = bitCount % 256;
        bitCount /= 256;
    }
    for (int value = 0; value < 256; value++) {
        if (codes[value].empty()) continue;
        output.push_back(value);
        output.push_back(codes[value].size());
        for (size_t i = 0; i < codes[value].size(); i += 8) {
            output.push_back(packByte(codes[value].substr(i, 8)));
        }
    }

    string buffer;
    for (uint8_t value : input) {
        buffer += codes[value];
        while (buffer.size() >= 8) {
            output.push_back(packByte(buffer.substr(0, 8)));
            buffer.erase(0, 8);
        }
    }
    if (!buffer.empty()) output.push_back(packByte(buffer));
    return output;
}

vector<uint8_t> Huffman::huffmanDecode(const vector<uint8_t>& input) {
    if (input.size() < 10) throw runtime_error("Truncated Huffman header");
    int symbols = input[0] * 256 + input[1];
    uint64_t bitCount = 0;
    for (int i = 2; i < 10; i++) bitCount = bitCount * 256 + input[i];

    // Rebuild the tree from the stored codes. Node 0 is the root.
    vector<HuffmanNode> nodes(1);
    size_t position = 10;
    for (int i = 0; i < symbols; i++) {
        if (input.size() - position < 2) throw runtime_error("Truncated Huffman table");
        int value = input[position++];
        int length = input[position++];
        size_t bytes = (length + 7) / 8;
        if (bytes > input.size() - position) throw runtime_error("Truncated Huffman code");

        int node = 0;
        for (int bit = 0; bit < length; bit++) {
            int side = readBit(input, position, bit);
            int child = nodes[node].children[side];
            if (child == -1) {
                child = nodes.size();
                nodes[node].children[side] = child;
                nodes.push_back({});
            }
            node = child;
        }
        nodes[node].value = value;
        position += bytes;
    }

    uint64_t bytes = bitCount / 8;
    if (bitCount % 8 != 0) bytes++;
    if (bytes > input.size() - position) throw runtime_error("Truncated Huffman payload");

    vector<uint8_t> output;
    int node = 0;
    for (uint64_t bit = 0; bit < bitCount; bit++) {
        int side = readBit(input, position, bit);
        node = nodes[node].children[side];
        if (node == -1) throw runtime_error("Missing Huffman branch");
        if (nodes[node].value != -1) {
            output.push_back(nodes[node].value);
            node = 0;
        }
    }
    return output;
}
