#ifndef NODE_H
#define NODE_H

class Node
{
public:
    unsigned char character;
    unsigned int frequency;

    Node* left;
    Node* right;

    Node(unsigned char ch,
         unsigned int freq)
        : character(ch),
          frequency(freq),
          left(nullptr),
          right(nullptr)
    {
    }

    bool isLeaf() const
    {
        return left == nullptr &&
               right == nullptr;
    }
};

#endif