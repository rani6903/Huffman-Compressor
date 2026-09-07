#ifndef DECOMPRESSOR_H
#define DECOMPRESSOR_H

#include <string>
#include <fstream>
#include <unordered_map>

#include "HuffmanTree.h"

class Decompressor
{
private:
    std::unordered_map<unsigned char, unsigned int> frequency;
    HuffmanTree tree;

    Node* readHeader(
        std::ifstream& in,
        unsigned int& originalSize,
        std::streampos& headerEnd,
        bool& valid);

public:
    bool decompress(const std::string& inputFile, const std::string& outputFile);
};

#endif
