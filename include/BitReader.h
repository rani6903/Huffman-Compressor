#ifndef BIT_READER_H
#define BIT_READER_H

#include <fstream>
#include <string>

class BitReader
{
private:

    std::ifstream inFile;

    unsigned char buffer;

    int bitsRemaining;

public:

    BitReader(const std::string& filename, std::streampos offset = 0);

    ~BitReader();

    bool readBit(bool& bit);

    bool isOpen() const;

    void close();
};

#endif
