#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include "facegen/binaryfile.hpp"

void fr2Assert(const char *fname, int line);

FutBinaryFileC::FutBinaryFileC(const std::basic_string<char, std::char_traits<char>, std::allocator<char> > &a_fileId) {
    fileId = a_fileId;
    if (fileId.size() != 8)
        fr2Assert("binaryFile.cpp", 31);
    fptr = 0;
    fileId[5] = '0';
}

bool FutBinaryFileC::write(const void *data, unsigned int size, unsigned int num) {
    return writeHeader(data, size, num);
}

bool FutBinaryFileC::read(void *data, unsigned int size, unsigned int num) {
    return readHeader(data, size, num);
}
