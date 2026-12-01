#include "test.h"
#include "LZ77.h"
#include "Huffman.h"
#include "FileIO.h"
#include <iostream>
#include <random>
#include <stdexcept>

using namespace std;

void testCompressor(const string& name, const vector<uint8_t>& original,
                    Huffman& huffman, LZ77& lz77) {
    vector<uint8_t> huffmanData = huffman.huffmanEncode(original);
    if (huffman.huffmanDecode(huffmanData) != original) {
        throw runtime_error("Huffman round trip failed: " + name);
    }

    vector<uint8_t> lz77Data = lz77.lz77Encode(original);
    if (lz77.lz77Decode(lz77Data) != original) {
        throw runtime_error("LZ77 round trip failed: " + name);
    }
    vector<uint8_t> hybridData = huffman.huffmanEncode(lz77Data);
    if (lz77.lz77Decode(huffman.huffmanDecode(hybridData)) != original) {
        throw runtime_error("Hybrid round trip failed: " + name);
    }
    cout << "[PASS] " << name << " | Original: " << original.size()
         << " | Huffman: " << huffmanData.size()
         << " | Hybrid: " << hybridData.size() << '\n';
}

void expectInvalid(Huffman& huffman, const vector<uint8_t>& data) {
    try {
        huffman.huffmanDecode(data);
    } catch (const runtime_error&) {
        return;
    }
    throw runtime_error("Malformed Huffman data was accepted");
}

void testHuffmanFormat(Huffman& huffman) {
    vector<uint8_t> empty(10, 0);
    if (huffman.huffmanEncode({}) != empty) throw runtime_error("Incorrect empty header");

    // One symbol, eight valid bits, code 0, and one byte of unpadded payload.
    vector<uint8_t> single = {0, 1, 0, 0, 0, 0, 0, 0, 0, 8, 'a', 1, 0, 0};
    if (huffman.huffmanEncode(vector<uint8_t>(8, 'a')) != single ||
        huffman.huffmanDecode(single) != vector<uint8_t>(8, 'a')) {
        throw runtime_error("Incorrect single-symbol format");
    }

    // Independent fixture: a=0, b=10, payload 010 (three valid bits).
    vector<uint8_t> fixture = {0, 2, 0, 0, 0, 0, 0, 0, 0, 3,
                              'a', 1, 0, 'b', 2, 128, 64};
    if (huffman.huffmanDecode(fixture) != vector<uint8_t>({'a', 'b'})) {
        throw runtime_error("Incorrect table or payload bit order");
    }
    fixture.back() = 95; // Change only padding bits, which must be ignored.
    if (huffman.huffmanDecode(fixture) != vector<uint8_t>({'a', 'b'})) {
        throw runtime_error("Payload padding was not ignored");
    }

    // A 255-bit stored code checks multi-byte codes and leading zeros.
    vector<uint8_t> longCode(10, 0);
    longCode[1] = 1;
    longCode[9] = 255;
    longCode.push_back('z');
    longCode.push_back(255);
    longCode.insert(longCode.end(), 32, 0);
    longCode.back() = 2;
    longCode.insert(longCode.end(), 32, 0);
    longCode.back() = 2;
    if (huffman.huffmanDecode(longCode) != vector<uint8_t>({'z'})) {
        throw runtime_error("Incorrect long Huffman code");
    }

    for (size_t size = 0; size < fixture.size(); size++) {
        expectInvalid(huffman, vector<uint8_t>(fixture.begin(), fixture.begin() + size));
    }
    vector<uint8_t> bad = fixture;
    bad[0] = 2;
    expectInvalid(huffman, bad); // More than 256 symbols.
    bad = fixture;
    bad[11] = 0;
    expectInvalid(huffman, bad); // Zero-length code.
    bad = fixture;
    bad[13] = 'a';
    expectInvalid(huffman, bad); // Duplicate symbol.
    bad = fixture;
    bad[15] = 0;
    expectInvalid(huffman, bad); // Code 0 is a prefix of code 00.
    bad = fixture;
    bad[14] = 1;
    bad[15] = 0;
    expectInvalid(huffman, bad); // Duplicate code.
    bad = fixture;
    bad[9] = 2;
    expectInvalid(huffman, bad); // Payload ends within code 10.
    bad = single;
    bad.back() = 128;
    expectInvalid(huffman, bad); // Payload follows a missing tree branch.
    bad = single;
    bad[2] = 255;
    expectInvalid(huffman, bad); // Bit count exceeds available payload.
    bad = empty;
    bad.push_back(0);
    expectInvalid(huffman, bad); // Unexpected payload.
    cout << "[PASS] Huffman format and malformed input checks\n";
}

void runTests() {
    FileIO io;
    Huffman huffman;
    LZ77 lz77;
    cout << "=== LZ77, Huffman and hybrid round trips ===\n";
    // Reuse both objects throughout, including long inputs followed by short ones.
    testCompressor("Empty", {}, huffman, lz77);
    testCompressor("Single byte", {'a'}, huffman, lz77);
    testCompressor("Single null byte", {0}, huffman, lz77);
    testCompressor("Simple repetition", {'a', 'b', 'c', 'a', 'b', 'c'}, huffman, lz77);
    testCompressor("Overlapping match", vector<uint8_t>(1000, 'a'), huffman, lz77);
    testCompressor("Padded payload", vector<uint8_t>(7, 255), huffman, lz77);
    testCompressor("Unpadded payload", vector<uint8_t>(8, 255), huffman, lz77);
    testCompressor("Binary values", {0, 1, 2, 255, 0, 1, 2, 255}, huffman, lz77);
    string text = "Huffman coding and LZ77 provide lossless compression.\n";
    testCompressor("Ordinary text", vector<uint8_t>(text.begin(), text.end()), huffman, lz77);

    vector<uint8_t> allBytes;
    for (int value = 0; value < 256; value++) allBytes.push_back(value);
    testCompressor("All 256 byte values", allBytes, huffman, lz77);
    vector<uint8_t> encoded = huffman.huffmanEncode(allBytes);
    if (encoded[0] != 1 || encoded[1] != 0 || encoded[8] != 8 || encoded[9] != 0) {
        throw runtime_error("Incorrect big-endian metadata");
    }

    // Skewed frequencies produce Huffman codes longer than eight bits.
    vector<uint8_t> skewed;
    int previous = 1, frequency = 1;
    for (int value = 0; value < 16; value++) {
        skewed.insert(skewed.end(), frequency, value);
        int next = previous + frequency;
        previous = frequency;
        frequency = next;
    }
    testCompressor("Skewed frequencies", skewed, huffman, lz77);

    mt19937 random(12345);
    vector<uint8_t> binary(8192);
    for (uint8_t& value : binary) value = random() % 256;
    testCompressor("Random binary", binary, huffman, lz77);
    testCompressor("Reuse after long input", {'a', 'b', 'c', 'a', 'b', 'c'}, huffman, lz77);
    LZ77 fresh;
    vector<uint8_t> shortInput = {'a', 'b', 'c', 'a', 'b', 'c'};
    if (lz77.lz77Encode(shortInput) != fresh.lz77Encode(shortInput)) {
        throw runtime_error("LZ77 search window was not reset");
    }

    testCompressor("lz77_test_120KB.txt", io.readFile("lz77_test_120KB.txt"), huffman, lz77);
    const string corpus[] = {"alice29.txt", "asyoulik.txt", "cp.html", "fields.c",
                             "grammar.lsp", "kennedy.xls", "lcet10.txt", "plrabn12.txt",
                             "ptt5", "sum", "xargs.1"};
    for (const string& filename : corpus) {
        testCompressor(filename, io.readFile("cantrbry/" + filename), huffman, lz77);
    }
    testCompressor("Reuse empty after corpus", {}, huffman, lz77);
    testCompressor("Reuse single byte after corpus", {255}, huffman, lz77);

    // FileIO's existing filename trailer must be removed before Huffman decoding.
    vector<uint8_t> original = io.readFile("sample.txt");
    vector<uint8_t> data = huffman.huffmanEncode(original);
    vector<uint8_t> payload = data;
    io.writeHeader(data);
    if (io.readHeader(data) != "sample.txt" || data != payload ||
        huffman.huffmanDecode(data) != original) {
        throw runtime_error("FileIO filename metadata round trip failed");
    }
    cout << "[PASS] FileIO filename metadata\n";
    testHuffmanFormat(huffman);
    cout << "=== All tests passed ===\n";
}
