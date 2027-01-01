#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"
#include "havok/common/base/types/hkbasetypes.h"

struct hkResult;

class hkMemoryStreamReader : public hkSeekableStreamReader {
public:
    enum MemoryType {
        MEMORY_COPY,
        MEMORY_TAKE,
        MEMORY_INPLACE,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkMemoryStreamReader);
    hkMemoryStreamReader(const void *, int, MemoryType);
    virtual ~hkMemoryStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual hkBool isOk() const;
    virtual int peek(void *, int);
    virtual hkResult seek(int, hkSeekableStreamReader::SeekWhence);
    virtual int tell() const;
protected:
    char *m_buf;
    int m_bufCurrent;
    int m_bufSize;
    MemoryType m_memType;
    hkBool m_hitEof;
};
