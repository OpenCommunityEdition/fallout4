#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

struct hkResult;

class hkMemoryStreamReader : public hkSeekableStreamReader {
public:
    enum MemoryType {
        MEMORY_COPY,
        MEMORY_TAKE,
        MEMORY_INPLACE,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMemoryStreamReader(const void *, int, hkMemoryStreamReader::MemoryType);
    virtual ~hkMemoryStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual hkBool isOk() const;
    virtual int peek(void *, int);
    virtual hkResult seek(int, hkSeekableStreamReader::SeekWhence);
    virtual int tell() const;
protected:
    char * m_buf;  // 0x10
    int m_bufCurrent;  // 0x18
    int m_bufSize;  // 0x1c
    hkMemoryStreamReader::MemoryType m_memType;  // 0x20
    hkBool m_hitEof;  // 0x24
};
