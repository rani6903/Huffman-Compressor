#ifndef COMPARE_H
#define COMPARE_H

#include "Node.h"

class Compare
{
public:
    bool operator()(Node* a,
                    Node* b)
    {
        if (a->frequency == b->frequency)
            return a->character > b->character;
        return a->frequency > b->frequency;
    }
};

#endif