#pragma once
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkDataArray;
class hkIArchive;
struct hkContainerTempAllocator;

namespace `anonymous-namespace' {

struct IntReader {
    IntReader(hkIArchive *, int);
    unsigned char _fillBuffer();
    unsigned char readUint8();
    int readInt();
    void readArray(hkDataArray &);
    hkBool isAtEnd() const;
    int m_remaining;  // 0x0
    hkIArchive * m_archive;  // 0x8
    const unsigned char * m_cur;  // 0x10
    const unsigned char * m_end;  // 0x18
    hkArray<unsigned char, hkContainerTempAllocator> m_buffer;  // 0x20
};

}  // namespace `anonymous-namespace'
