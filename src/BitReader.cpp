#include "../include/BitReader.h"

using namespace std;

BitReader::BitReader(const string& filename, streampos offset)
{
    inFile.open(filename, ios::binary);

    buffer = 0;
    bitsRemaining = 0;

    if(offset > 0 && inFile)
    {
        inFile.seekg(offset, ios::beg);
    }
}

BitReader::~BitReader()
{
    close();
}

bool BitReader::readBit(bool& bit)
{
    if(bitsRemaining == 0)
    {
        if(!inFile.read(reinterpret_cast<char*>(&buffer), 1))
            return false;

        bitsRemaining = 8;
    }

    bit = (buffer & 0x80) != 0;

    buffer <<= 1;

    bitsRemaining--;

    return true;
}

bool BitReader::isOpen() const
{
    return inFile.is_open() &&
           !inFile.fail();
}

void BitReader::close()
{
    if(inFile.is_open())
        inFile.close();
}
