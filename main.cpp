// LZ77 -> huffman -> zip -> huffman -> LZ77
// g++ -std=c++17 *.cpp -o compressor
// ./compressor

#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include "LZ77.h"
#include "FileIO.h"
#include "test.h"

using namespace std;

int main() {
    LZ77 lzcompressor;

    try {
    runTests();

    } catch (const exception& e) {
        cerr << "[FAIL] " << e.what() << '\n';
        return 1;
    }

    return 0;

}

// vector<uint8_t> huffmanCompress(vector<uint8_t> input){
//     vector<uint8_t> output;
    

//     return output;
// }

// vector<uint8_t> hybridCompress(vector<uint8_t> input){
//     vector<uint8_t> output;

//     LZ77 lzcompressor;
//     output = lzcompressor.lz77Encode(input);
//     return output;
// }

// vector<uint8_t> huffmanDecompress(vector<uint8_t> input){
//     vector<uint8_t> output;
//     return output;
// }

// vector<uint8_t> hybridDecompress(vector<uint8_t> input){
//     vector<uint8_t> output;

//     LZ77 lzcompressor;
//     output = lzcompressor.lz77Decode(input);
//     return output;
// }

// int main() {
//     string action;
//     string method;
//     string inputPath;
//     FileIO io;

//     cout << "===================================\n";
//     cout << "     Lossless Compression Tool\n";
//     cout << "===================================\n\n";

//     cout << "This tool supports any file type.\n";
//     cout << "Supported methods: Huffman, Hybrid\n\n";

//     cout << "Select an operation:\n";
//     cout << "1. Compress\n";
//     cout << "2. Decompress\n";
//     cout << "3. Exit\n";

//     cout << "\nEnter your choice: ";
//     getline(cin, action);

//     if (action == "3") {
//         return 0;
//     }

//     if (action != "1" && action != "2") {
//         cerr << "Invalid operation.\n";
//         return 1;
//     }

//     cout << "\nSelect a compression method:\n";
//     cout << "1. Huffman\n";
//     cout << "2. Hybrid (Huffman + LZ77)\n";

//     cout << "\nEnter your choice: ";
//     getline(cin, method);

//     if (method != "1" && method != "2" && method != "3") {
//         cerr << "Invalid method.\n";
//         return 1;
//     }

//     cout << "\nEnter your file path: ";
//     getline(cin, inputPath);

//     if (!filesystem::is_regular_file(inputPath)) {
//         cerr << "Invalid file path.\n";
//         return 1;
//     }

//     cout << "\nFile selected: " << inputPath << endl;

//     vector<uint8_t> data = io.readFile(inputPath);

//     filesystem::path path(inputPath);

//     string directory = path.parent_path().string();
//     string filename = path.filename().string();
//     string filenameNoExt = path.stem().string();

//     cout << "Directory: " << directory << endl;
//     cout << "Filename: " << filename << endl;

//     vector<uint8_t> result;
//     string outputPath;
//     string fileName;

//     if (action == "1") {
//         if (method == "1") {
//             result = huffmanCompress(data);
//             result = io.writeHeader(result);
//             outputPath = directory + "/" + filenameNoExt + ".huffzip";
//             io.writeFile(outputPath, result);
            
//         }
//         else if (method == "2") {
//             result = hybridCompress(data);
//             result = io.writeHeader(result);
//             outputPath = directory + "/" + filenameNoExt + ".hybridzip";
//             io.writeFile(outputPath, result);
//         }
//     }
//     else if (action == "2") {
//         if (method == "1") {
//             fileName = io.readHeader(data);
//             result = hybridDecompress(data);
//             outputPath = directory + "/" + fileName;
//             io.writeFile(outputPath, result);
//         }
//         else if (method == "2") {
//             fileName = io.readHeader(data);
//             result = hybridDecompress(data);
//             outputPath = directory + "/" + fileName;
//             io.writeFile(outputPath, result);
//         }
//     }

//     return 0;
// }