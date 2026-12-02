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

#include <iostream>
#include <vector>
#include <cstdint>
#include <string>
using namespace std;

void byteCheck(
    const vector<uint8_t>& original,
    const vector<uint8_t>& decompressed
) {
    if (original == decompressed) {
        cout << "\n[PASS] Byte check successful!\n";
        cout << "All bytes match the original file.\n";
    }
    else {
        cout << "\n[FAIL] Byte check failed!\n";

        cout << "Original size: "
             << original.size() << " bytes\n";

        cout << "Decompressed size: "
             << decompressed.size() << " bytes\n";

        size_t minSize = min(original.size(), decompressed.size());

        for (size_t i = 0; i < minSize; i++) {
            if (original[i] != decompressed[i]) {
                cout << "First mismatch at index: " << i << "\n";
                cout << "Original byte: "
                     << static_cast<int>(original[i]) << "\n";
                cout << "Decompressed byte: "
                     << static_cast<int>(decompressed[i]) << "\n";
                return;
            }
        }

        cout << "All shared bytes match, but file sizes differ.\n";
    }
}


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

        // For byte checker
        vector<uint8_t> originalData = data;
        vector<uint8_t> checkData = data;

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
        clock_t start, finish;
        double duration;
    
        start = clock();
        
        /*실행 시간을 측정하고 싶은 코드*/
    
        
        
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

        finish = clock();
    
        duration = (double)(finish - start) / CLOCKS_PER_SEC;

        cout << duration << "seconds" << endl;

        io.writeFile(outputPath.string(), data);
        cout << "Written: " << outputPath.string() << '\n';

        string inputNumber;

        cout << "Compressor byte check?\n";
        cout << "Verify lossless compression by comparing the restored file with the original.\n";
        cout << "1. Yes\n2. No\n";
        getline(cin, inputNumber);

        if (inputNumber == "1") {

            string algorithm;

            cout << "\nSelect algorithm:\n";
            cout << "1. Huffman\n";
            cout << "2. LZ77 + Huffman\n";
            getline(cin, algorithm);

            vector<uint8_t> compressed;
            vector<uint8_t> decompressed;

            Huffman h;
            LZ77 l;

            if (algorithm == "1") {

                // Replace these with your existing Huffman methods.
                compressed = h.huffmanEncode(originalData);
                decompressed = h.huffmanDecode(compressed);

            }
            else if (algorithm == "2") {

                // First: LZ77 compression
                vector<uint8_t> lz77Data = l.lz77Encode(originalData);

                // Second: Huffman compression
                compressed = h.huffmanEncode(lz77Data);

                // Reverse order for decompression
                vector<uint8_t> decodedHuffman = h.huffmanDecode(compressed);

                // Finally: LZ77 decompression
                decompressed = l.lz77Decode(decodedHuffman);

            }
            else {
                cout << "Invalid algorithm selection.\n";
            }

            if (algorithm == "1" || algorithm == "2") {
                byteCheck(originalData, decompressed);
            }
        }
    } catch (const exception& e) {
        cerr << "[FAIL] " << e.what() << '\n';
        return 1;
    }


    return 0;
}
