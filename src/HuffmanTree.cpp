#include "../include/HuffmanTree.h"

using namespace std;

HuffmanTree::HuffmanTree()
{
    root = nullptr;
}

HuffmanTree::~HuffmanTree()
{
    destroy(root);
}

void HuffmanTree::destroy(Node* node)
{
    if(node == nullptr)
        return;

    destroy(node->left);
    destroy(node->right);

    delete node;
}

Node* HuffmanTree::getRoot() const
{
    return root;
}

void HuffmanTree::buildTree(
    const unordered_map<
        unsigned char,
        unsigned int>& frequency)
{
    destroy(root);
    root = nullptr;

    priority_queue<
        Node*,
        vector<Node*>,
        Compare> minHeap;

    for(auto pair : frequency)
    {
        minHeap.push(
            new Node(
                pair.first,
                pair.second));
    }

    while(minHeap.size() > 1)
    {
        Node* left = minHeap.top();
        minHeap.pop();

        Node* right = minHeap.top();
        minHeap.pop();

        Node* parent =
            new Node(
                0,
                left->frequency +
                right->frequency);

        parent->left = left;
        parent->right = right;

        minHeap.push(parent);
    }

    if(!minHeap.empty())
        root = minHeap.top();
}

void HuffmanTree::generateCodes(
    Node* node,
    string code,
    unordered_map<
        unsigned char,
        string>& codes)
{
    if(node == nullptr)
        return;

    if(node->isLeaf())
    {
        if(code.empty())
            code = "0";

        codes[node->character] = code;
        return;
    }

    generateCodes(
        node->left,
        code + "0",
        codes);

    generateCodes(
        node->right,
        code + "1",
        codes);
}