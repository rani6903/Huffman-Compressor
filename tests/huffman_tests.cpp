#include <cstdio>
#include <cerrno>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "Compressor.h"
#include "Decompressor.h"

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

using namespace std;

namespace
{
bool makeDirectory(const string& path)
{
#ifdef _WIN32
    return _mkdir(path.c_str()) == 0 || errno == EEXIST;
#else
    return mkdir(path.c_str(), 0755) == 0 || errno == EEXIST;
#endif
}

bool writeBytes(const string& path, const vector<unsigned char>& bytes)
{
    ofstream out(path, ios::binary | ios::trunc);
    if(!out)
        return false;

    if(!bytes.empty())
        out.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
    return static_cast<bool>(out);
}

vector<unsigned char> readBytes(const string& path)
{
    ifstream in(path, ios::binary);
    vector<unsigned char> bytes;
    char value;
    while(in.get(value))
        bytes.push_back(static_cast<unsigned char>(value));
    return bytes;
}

bool roundTrip(
    const string& directory,
    const string& name,
    const vector<unsigned char>& input)
{
    const string source = directory + "/" + name + ".input";
    const string compressed = directory + "/" + name + ".huff";
    const string restored = directory + "/" + name + ".output";

    if(!writeBytes(source, input))
        return false;

    Compressor compressor;
    Decompressor decompressor;
    return compressor.compress(source, compressed) &&
           decompressor.decompress(compressed, restored) &&
           readBytes(restored) == input;
}
}

int main()
{
    const string directory = "huffman_test_output";
    if(!makeDirectory(directory))
    {
        cerr << "Could not create test directory.\n";
        return 1;
    }

    vector<unsigned char> empty;

    vector<unsigned char> binary;
    for(unsigned int value = 0; value < 256; ++value)
        binary.push_back(static_cast<unsigned char>(value));
    binary.insert(binary.end(), binary.begin(), binary.end());

    vector<unsigned char> singleCharacter(8192, 0xA5);

    vector<unsigned char> large;
    large.reserve(2 * 1024 * 1024);
    for(size_t i = 0; i < 2 * 1024 * 1024; ++i)
        large.push_back(static_cast<unsigned char>((i / 97) % 11));

    const bool passed =
        roundTrip(directory, "empty", empty) &&
        roundTrip(directory, "binary", binary) &&
        roundTrip(directory, "single_character", singleCharacter) &&
        roundTrip(directory, "large", large);

    const string missingOutput = directory + "/missing.huff";
    Compressor compressor;
    const bool invalidInputRejected =
        !compressor.compress(
            directory + "/does_not_exist",
            missingOutput);

    if(!passed || !invalidInputRejected)
    {
        cerr << "Huffman round-trip tests failed.\n";
        return 1;
    }

    cout << "Huffman round-trip tests passed.\n";
    return 0;
}
