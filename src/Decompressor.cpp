#include "../include/Decompressor.h"
#include "../include/BitReader.h"
#include "../include/Node.h"
#include <fstream>
#include <iostream>
#include <cstdint>
#include <cstdio>

using namespace std;

// Helper to delete a tree
void deleteTree(Node* node)
{
    if(!node) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

Node* Decompressor::readHeader(
    ifstream& in,
    unsigned int& originalSize,
    streampos& headerEnd,
    bool& valid)
{
    valid = false;
    originalSize = 0;

    uint32_t size = 0;
    if(!in.read(reinterpret_cast<char*>(&size), sizeof(size)))
        return nullptr;

    originalSize = static_cast<unsigned int>(size);

    uint32_t count = 0;
    if(!in.read(reinterpret_cast<char*>(&count), sizeof(count)))
        return nullptr;

    if(count > 256)
        return nullptr;

    if(count == 0)
    {
        if(originalSize != 0)
            return nullptr;

        headerEnd = in.tellg();
        valid = headerEnd != streampos(-1);
        return nullptr;
    }

    // Build a decoding trie from codes
    Node* root = new Node(0,0);
    bool symbols[256] = {};

    for(uint32_t i = 0; i < count; ++i)
    {
        unsigned char symbol = 0;
        uint32_t len = 0;
        if(!in.read(reinterpret_cast<char*>(&symbol), sizeof(symbol)) ||
           !in.read(reinterpret_cast<char*>(&len), sizeof(len)) ||
           len == 0 ||
           len > 256)
        {
            deleteTree(root);
            return nullptr;
        }

        string code;
        code.resize(len);
        if(!in.read(&code[0], static_cast<streamsize>(len)))
        {
            deleteTree(root);
            return nullptr;
        }

        // Insert into trie
        Node* cur = root;
        for(uint32_t position = 0; position < len; ++position)
        {
            if(cur->frequency != 0)
            {
                deleteTree(root);
                return nullptr;
            }

            const char c = code[position];
            if(c == '0')
            {
                if(!cur->left) cur->left = new Node(0,0);
                cur = cur->left;
            }
            else if(c == '1')
            {
                if(!cur->right) cur->right = new Node(0,0);
                cur = cur->right;
            }
            else
            {
                deleteTree(root);
                return nullptr;
            }
        }

        if(symbols[symbol] || cur->frequency != 0 || !cur->isLeaf())
        {
            deleteTree(root);
            return nullptr;
        }

        // set leaf
        cur->character = symbol;
        cur->frequency = 1;
        symbols[symbol] = true;
    }

    headerEnd = in.tellg();
    if(headerEnd == streampos(-1))
    {
        deleteTree(root);
        return nullptr;
    }

    valid = true;
    return root;
}

bool Decompressor::decompress(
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
        cerr << "Compressed input and decompressed output must be different files.\n";
        return false;
    }

    ifstream in(inputFile, ios::binary);
    if(!in)
    {
        cerr << "Failed to open input file: " << inputFile << "\n";
        return false;
    }

    unsigned int originalSize = 0;
    streampos headerEnd = 0;
    bool validHeader = false;
    Node* root = readHeader(in, originalSize, headerEnd, validHeader);
    in.close();

    if(!validHeader)
    {
        cerr << "Invalid compressed file header: " << inputFile << "\n";
        if(root) deleteTree(root);
        return false;
    }

    ofstream out(outputFile, ios::binary | ios::trunc);
    if(!out)
    {
        cerr << "Failed to open output file: " << outputFile << "\n";
        deleteTree(root);
        return false;
    }

    if(originalSize == 0)
    {
        out.close();
        if(!out)
        {
            cerr << "Failed while writing decompressed output: "
                 << outputFile << "\n";
            return false;
        }
        return true;
    }

    if(!root)
    {
        cerr << "Compressed file is missing its decoding tree.\n";
        out.close();
        deleteTree(root);
        remove(outputFile.c_str());
        return false;
    }

    // BitReader starting after header
    BitReader reader(inputFile, headerEnd);
    if(!reader.isOpen())
    {
        cerr << "Failed to read compressed data: " << inputFile << "\n";
        out.close();
        deleteTree(root);
        remove(outputFile.c_str());
        return false;
    }

    unsigned int written = 0;
    bool bit;
    Node* node = root;
    bool validData = true;

    while(written < originalSize && reader.readBit(bit))
    {
        if(bit)
        {
            if(node->right) node = node->right;
            else
            {
                validData = false;
                break;
            }
        }
        else
        {
            if(node->left) node = node->left;
            else
            {
                validData = false;
                break;
            }
        }

        if(node->left == nullptr && node->right == nullptr)
        {
            out.put(static_cast<char>(node->character));
            written++;
            node = root;
        }
    }

    out.close();
    reader.close();

    if(written != originalSize || node != root || !out)
        validData = false;

    deleteTree(root);

    if(!validData)
    {
        cerr << "Compressed data ended before the original file was reconstructed.\n";
        remove(outputFile.c_str());
        return false;
    }

    return true;
}
