#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>

using namespace std;
namespace fs = std::filesystem;

class FileIO
{
private:
    string fname;
    /* data */
public:
    vector<uint8_t> readFile(const string& filename);
    void writeFile(const string& outputPath,
               const vector<uint8_t>& data);
    string readHeader(vector<uint8_t>& data);
    vector<u_int8_t> writeHeader(vector<uint8_t>& data);
};


