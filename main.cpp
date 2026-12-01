// g++ -std=c++17 *.cpp -o compressor
// ./compressor --test

#include <iostream>
#include <string>
#include <filesystem>
#include "LZ77.h"
#include "Huffman.h"
#include "FileIO.h"
#include "test.h"

using namespace std;

int main(int argc, char* argv[]) {
    try {
        if (argc > 1 && string(argv[1]) == "--test") {
            runTests();
            return 0;
        }

        string action;
        cout << "Lossless Compression Tool\n"
             << "1. Compress\n2. Decompress\n3. Exit\nChoice: ";
        getline(cin, action);
        if (action == "3") {
            return 0;
        }
        if (action != "1" && action != "2") {
            cerr << "Invalid operation.\n";
            return 1;
        }

        string method;
        cout << "1. Huffman\n2. Hybrid (LZ77 + Huffman)\nMethod: ";
        getline(cin, method);
        if (method != "1" && method != "2") {
            cerr << "Invalid method.\n";
            return 1;
        }

        string inputPath;
        cout << "File path: ";
        getline(cin, inputPath);

        FileIO io;
        vector<uint8_t> data = io.readFile(inputPath);
        filesystem::path path(inputPath);
        filesystem::path outputPath;
        if (action == "1") {
            string filename = path.stem().string();
            if (method == "1") {
                filename += ".huffzip";
            } else {
                filename += ".hybridzip";
            }
            outputPath = path.parent_path() / filename;
        } else {
            string filename = io.readHeader(data);
            outputPath = path.parent_path() / filename;
        }

        if (filesystem::exists(filesystem::symlink_status(outputPath))) {
            cerr << "Output already exists: " << outputPath.string() << '\n';
            return 1;
        }

        Huffman huffman;
        LZ77 lz77;
        if (action == "1") {
            if (method == "2") {
                data = lz77.lz77Encode(data);
            }
            data = huffman.huffmanEncode(data);
            io.writeHeader(data);
        } else {
            data = huffman.huffmanDecode(data);
            if (method == "2") {
                data = lz77.lz77Decode(data);
            }
        }

        io.writeFile(outputPath.string(), data);
        cout << "Written: " << outputPath.string() << '\n';
    } catch (const exception& e) {
        cerr << "[FAIL] " << e.what() << '\n';
        return 1;
    }
    return 0;
}
