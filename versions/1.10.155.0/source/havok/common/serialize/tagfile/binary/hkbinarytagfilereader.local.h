#pragma once
#include "havok/common/base/container/array/hkarray.h"

class hkBool;
class hkDataArray;
class hkIArchive;
struct hkContainerTempAllocator;

namespace  {

struct IntReader {
    IntReader(hkIArchive *, int);
    unsigned char _fillBuffer();
    unsigned char readUint8();
    int readInt();
    void readArray(hkDataArray &);
    hkBool isAtEnd() const;
    int m_remaining;
    hkIArchive *m_archive;
    const unsigned char *m_cur;
    const unsigned char *m_end;
    hkArray<unsigned char, hkContainerTempAllocator> m_buffer;
};

}  // namespace
