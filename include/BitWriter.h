#ifndef BIT_WRITER_H
#define BIT_WRITER_H

#include <fstream>
#include <string>

class BitWriter
{
private:

    std::ofstream outFile;

    unsigned char buffer;

    int bitCount;

public:

    BitWriter(const std::string& filename);

    ~BitWriter();

    void writeBit(bool bit);

    void writeCode(const std::string& code);

    void flush();

    bool isOpen() const;

    bool good() const;

    void close();
};

#endif