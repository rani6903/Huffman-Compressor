#include "../include/BitWriter.h"

using namespace std;

BitWriter::BitWriter(const string& filename)
{
    outFile.open(filename, ios::binary | ios::app);

    buffer = 0;

    bitCount = 0;
}

BitWriter::~BitWriter()
{
    close();
}

void BitWriter::writeBit(bool bit)
{
    buffer <<= 1;

    if(bit)
        buffer |= 1;

    bitCount++;

    if(bitCount == 8)
    {
        outFile.put(buffer);

        buffer = 0;

        bitCount = 0;
    }
}

void BitWriter::writeCode(const string& code)
{
    for(char bit : code)
    {
        writeBit(bit == '1');
    }
}

void BitWriter::flush()
{
    if(bitCount > 0)
    {
        buffer <<= (8 - bitCount);

        outFile.put(buffer);

        buffer = 0;

        bitCount = 0;
    }
}

bool BitWriter::isOpen() const
{
    return outFile.is_open();
}

bool BitWriter::good() const
{
    return !outFile.fail();
}

void BitWriter::close()
{
    if(outFile.is_open())
    {
        flush();
        outFile.close();
    }
}
