#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <string>
#include <fstream>
#include <unordered_map>

#include "HuffmanTree.h"

class Compressor
{
private:

    std::unordered_map<
        unsigned char,
        unsigned int> frequency;

    std::unordered_map<
        unsigned char,
        std::string> codes;

    HuffmanTree tree;

    bool buildFrequencyTable(
        const std::string& inputFile,
        unsigned int& originalSize);

    bool writeHeader(
        std::ofstream& out,
        unsigned int originalSize);

public:

    bool compress(
        const std::string& inputFile,
        const std::string& outputFile);
};

#endif
