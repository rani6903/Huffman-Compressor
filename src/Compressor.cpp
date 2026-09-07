#include "../include/Compressor.h"
#include "../include/BitWriter.h"
#include <fstream>
#include <iostream>
#include <cstdint>
#include <limits>

using namespace std;

bool Compressor::buildFrequencyTable(
    const string& inputFile,
    unsigned int& originalSize)
{
    frequency.clear();
    originalSize = 0;

    ifstream in(inputFile, ios::binary);
    if(!in)
    {
        cerr << "Failed to open input file: " << inputFile << "\n";
        return false;
    }

    unsigned char ch;
    while(in.read(reinterpret_cast<char*>(&ch), 1))
    {
        if(originalSize == numeric_limits<unsigned int>::max())
        {
            cerr << "Input file is too large for the file format: "
                 << inputFile << "\n";
            return false;
        }

        frequency[ch]++;
        originalSize++;
    }

    if(!in.eof())
    {
        cerr << "Failed while reading input file: " << inputFile << "\n";
        return false;
    }

    return true;
}

bool Compressor::writeHeader(ofstream& out, unsigned int originalSize)
{
    // Write original size (4 bytes)
    uint32_t size = static_cast<uint32_t>(originalSize);
    out.write(reinterpret_cast<const char*>(&size), sizeof(size));

    // Write number of codes
    uint32_t count = static_cast<uint32_t>(codes.size());
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    // For each code: write 1 byte symbol, 4 bytes code length, then the code as '0'/'1' chars
    for(auto& p : codes)
    {
        unsigned char symbol = p.first;
        const std::string& code = p.second;
        uint32_t len = static_cast<uint32_t>(code.size());
        out.write(reinterpret_cast<const char*>(&symbol), sizeof(symbol));
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(code.data(), len);
    }

    return static_cast<bool>(out);
}

bool Compressor::compress(
    const string& inputFile,
    const string& outputFile)
{
    if(inputFile.empty() || outputFile.empty())
    {
        cerr << "Input and output filenames must not be empty.\n";
        return false;
    }

    if(inputFile == outputFile)
    {
        cerr << "Input and compressed output must be different files.\n";
        return false;
    }

    unsigned int originalSize = 0;
    if(!buildFrequencyTable(inputFile, originalSize))
        return false;

    if(originalSize > 0)
    {
        tree.buildTree(frequency);
        codes.clear();
        tree.generateCodes(tree.getRoot(), "", codes);
    }
    else
    {
        codes.clear();
    }

    // Write header to output file (truncate/create)
    ofstream out(outputFile, ios::binary | ios::trunc);
    if(!out)
    {
        cerr << "Failed to open output file for header: " << outputFile << "\n";
        return false;
    }

    if(!writeHeader(out, originalSize))
    {
        cerr << "Failed to write compressed file header: "
             << outputFile << "\n";
        return false;
    }
    out.close();
    if(!out)
    {
        cerr << "Failed to close compressed output: "
             << outputFile << "\n";
        return false;
    }

    if(originalSize == 0)
        return true;

    // Append bitstream after header
    BitWriter writer(outputFile);
    if(!writer.isOpen())
    {
        cerr << "Failed to open compressed output: " << outputFile << "\n";
        return false;
    }

    // Re-open input and encode
    ifstream in(inputFile, ios::binary);
    if(!in)
    {
        cerr << "Failed to reopen input file: " << inputFile << "\n";
        writer.close();
        return false;
    }

    unsigned char ch;
    unsigned int encodedSize = 0;
    while(in.read(reinterpret_cast<char*>(&ch), 1))
    {
        encodedSize++;
        auto it = codes.find(ch);
        if(it != codes.end())
            writer.writeCode(it->second);
        else
        {
            cerr << "Failed to find a code for an input byte.\n";
            writer.close();
            return false;
        }
    }

    if(!in.eof())
    {
        cerr << "Failed while reading input file: " << inputFile << "\n";
        writer.close();
        return false;
    }

    writer.close();
    if(encodedSize != originalSize)
    {
        cerr << "Input changed while it was being compressed: "
             << inputFile << "\n";
        return false;
    }

    if(!writer.good())
    {
        cerr << "Failed while writing compressed output: "
             << outputFile << "\n";
        return false;
    }

    return true;
}
