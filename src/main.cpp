#include <chrono>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

#include "../include/Compressor.h"
#include "../include/Decompressor.h"

using namespace std;

long long getFileSize(const string& filename)
{
    ifstream file(filename, ios::binary | ios::ate);
    if(!file)
        return -1;

    return static_cast<long long>(file.tellg());
}

bool filesMatch(const string& first, const string& second)
{
    ifstream left(first, ios::binary);
    ifstream right(second, ios::binary);
    if(!left || !right)
        return false;

    char leftBuffer[8192];
    char rightBuffer[8192];
    do
    {
        left.read(leftBuffer, sizeof(leftBuffer));
        right.read(rightBuffer, sizeof(rightBuffer));

        const streamsize leftCount = left.gcount();
        const streamsize rightCount = right.gcount();
        if(leftCount != rightCount ||
           !equal(leftBuffer, leftBuffer + leftCount, rightBuffer))
        {
            return false;
        }
    } while(left && right);

    return left.eof() && right.eof();
}

void printUsage(const char* program)
{
    cout << "Usage: " << program
         << " [input-file compressed-file decompressed-file]\n\n"
         << "With no arguments, the bundled Data/large_repetitive.txt demo "
            "is compressed to output/.\n"
         << "Provide three filenames to process arbitrary binary or text files.\n";
}

int main(int argc, char* argv[])
{
    if(argc == 2 &&
       (string(argv[1]) == "--help" || string(argv[1]) == "-h"))
    {
        printUsage(argv[0]);
        return 0;
    }

    if(argc != 1 && argc != 4)
    {
        cerr << "Expected either no arguments or three filenames.\n";
        printUsage(argv[0]);
        return 2;
    }

    const string inputFile = argc == 4
        ? argv[1]
        : "Data/large_repetitive.txt";
    const string compressedFile = argc == 4
        ? argv[2]
        : "output/large_repetitive.huff";
    const string decompressedFile = argc == 4
        ? argv[3]
        : "output/large_repetitive_out.txt";

    Compressor compressor;
    const auto compressionStart = chrono::steady_clock::now();
    if(!compressor.compress(inputFile, compressedFile))
        return 1;
    const auto compressionEnd = chrono::steady_clock::now();

    Decompressor decompressor;
    const auto decompressionStart = chrono::steady_clock::now();
    if(!decompressor.decompress(compressedFile, decompressedFile))
        return 1;
    const auto decompressionEnd = chrono::steady_clock::now();

    const long long originalSize = getFileSize(inputFile);
    const long long compressedSize = getFileSize(compressedFile);
    const long long decompressedSize = getFileSize(decompressedFile);
    if(originalSize < 0 || compressedSize < 0 || decompressedSize < 0)
    {
        cerr << "Unable to inspect one of the generated files.\n";
        return 1;
    }

    const double compressionRatio =
        originalSize == 0
            ? 0.0
            : (1.0 - static_cast<double>(compressedSize) / originalSize) * 100.0;
    const auto compressionTime =
        chrono::duration_cast<chrono::milliseconds>(
            compressionEnd - compressionStart).count();
    const auto decompressionTime =
        chrono::duration_cast<chrono::milliseconds>(
            decompressionEnd - decompressionStart).count();
    const bool verified = originalSize == decompressedSize &&
                          filesMatch(inputFile, decompressedFile);

    cout << "Input             : " << inputFile << "\n"
         << "Compressed output : " << compressedFile << "\n"
         << "Decompressed      : " << decompressedFile << "\n\n"
         << "Original Size      : " << originalSize << " bytes\n"
         << "Compressed Size    : " << compressedSize << " bytes\n"
         << "Decompressed Size  : " << decompressedSize << " bytes\n"
         << "Compression Ratio  : ";
    if(originalSize == 0)
        cout << "N/A (empty input)\n";
    else
        cout << fixed << setprecision(1) << compressionRatio << "%\n";

    cout << "Compression Time   : " << compressionTime << " ms\n"
         << "Decompression Time : " << decompressionTime << " ms\n"
         << "Verification       : "
         << (verified ? "PASS" : "FAIL")
         << "\n";

    return verified ? 0 : 1;
}
