#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdio.h>
#include <windows.h>

// @f4 0x141896c70
// hkStdioStreamReader::hkStdioStreamReader   hkstdiostreamreader.cpp:33
namespace f4m_141896c80 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142dcd5e8[];

Object* hkStdioStreamReader_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dcd5e8;
    apArg1->m10 = apArg2;
    apArg1->m18 = (apArg2 != 0);
    return apArg1;
}
}   // namespace f4m_141896c80

// @f4 0x141896d30
// hkStdioStreamReader::peek   hkstdiostreamreader.cpp:61
namespace f4m_141896d40 {
struct Stream_141896d40
{
    char unk00[0x10];
    FILE* file;
    bool ok;
};

int hkStdioStreamReader_peek(Stream_141896d40* stream, void* buffer, int count)
{
    FILE* file = stream->file;
    int read = (int)fread(buffer, 1, (size_t)count, file);
    if (fseek(file, -read, 1) < 0 || read == 0)
        stream->ok = false;
    return read;
}
}   // namespace f4m_141896d40
