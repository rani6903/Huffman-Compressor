#ifndef HUFFMAN_TREE_H
#define HUFFMAN_TREE_H

#include <unordered_map>
#include <queue>
#include <string>

#include "Node.h"
#include "compare.h"

class HuffmanTree
{
private:
    Node* root;

    void destroy(Node* node);

public:
    HuffmanTree();
    ~HuffmanTree();

    void buildTree(
        const std::unordered_map<
            unsigned char,
            unsigned int>& frequency);

    void generateCodes(
        Node* node,
        std::string code,
        std::unordered_map<
            unsigned char,
            std::string>& codes);

    Node* getRoot() const;
};

#endif