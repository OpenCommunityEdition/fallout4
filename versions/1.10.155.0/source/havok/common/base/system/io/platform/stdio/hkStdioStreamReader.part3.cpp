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

// @f4 0x141896ce0
// hkStdioStreamReader::read   hkstdiostreamreader.cpp:45
namespace f4m_141896cf0 {
// hkStdioStreamReader (Havok): stream reader over a stdio file handle.
class hkStdioStreamReader
{
public:
    virtual int read(void* buf, int nbytes);

    int unk08;
    int unk0c;
    void* m_handle;
    char m_isOk;
};

// src: PC_PDB_2019 0x141896cf0
int hkStdioStreamReader::read(void* buf, int nbytes)
{
    int nread = (int)fread(buf, 1, nbytes, (FILE*)m_handle);
    if (nread <= 0)
    {
        m_isOk = false;
    }
    return nread;
}
}   // namespace f4m_141896cf0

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

// @f4 0x141896da0
// hkStdioStreamReader::seek   hkstdiostreamreader.cpp:74
namespace f4m_141896db0 {
struct FileHandle_141896db0
{
    uint64_t unk00;
    uint64_t unk08;
    void* stream;                     
    uint8_t succeeded;                
};

int* hkStdioStreamReader_seek(FileHandle_141896db0* handle, int* result, int offset, int origin)
{
    if (fseek((FILE*)handle->stream, offset, origin) == 0) {
        handle->succeeded = 1;
        *result = 0;
    } else {
        *result = 1;
        handle->succeeded = 0;
    }
    return result;
}
}   // namespace f4m_141896db0
