#include "FileIO.h"


vector<uint8_t> FileIO::readFile (const string& input) {
    ifstream file(input, ios::binary);
    fname = fs::path(input).filename().string();

    if (!file) {
        throw runtime_error("Cannot open file: " + input);
    }

    vector<uint8_t> data(
        (istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>()
    );

    return data;
}


void FileIO::writeFile(const string& outputPath,
               const vector<uint8_t>& data) {

    ofstream file(outputPath, ios::binary);

    if (!file) {
        throw runtime_error("Failed to create output file.");
    }

    file.write(
        reinterpret_cast<const char*>(data.data()),
        static_cast<streamsize>(data.size())
    );

    if (!file) {
        throw runtime_error("Failed to write output file.");
    }

    file.close();
}


string FileIO::readHeader(vector<uint8_t>& data){
    if (data.empty()) {
    throw runtime_error("Empty compressed file");
    }

    size_t headerSize = data.back();

    if (headerSize > data.size() - 1) {
        throw runtime_error("Invalid header size");
    }
    // // 마지막 Byte에서 Header 길이 확인
    // size_t headerSize = data.back();

    // Header 시작 위치 계산
    size_t headerStart = data.size() - 1 - headerSize;

    // Header 읽기
    string header(
        data.begin() + headerStart,
        data.end() - 1
    );

    cout << header << endl;

    // Header와 길이 정보를 제거
    data.resize(headerStart);
    return header;
}
vector<u_int8_t> FileIO::writeHeader(vector<uint8_t>& data){
    data.insert(data.end(), fname.begin(), fname.end());
    data.push_back(static_cast<uint8_t>(fname.size())); 
    return data;
}