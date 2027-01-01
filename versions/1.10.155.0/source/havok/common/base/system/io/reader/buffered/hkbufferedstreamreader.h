#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"

class hkBool;
class hkStreamReader;
struct hkResult;

class hkBufferedStreamReader : public hkSeekableStreamReader {
public:
    struct Buffer {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Buffer);
        Buffer(int);
        ~Buffer();
        char *begin;
        int current;
        int size;
        int capacity;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkBufferedStreamReader);
    hkBufferedStreamReader(hkStreamReader *, int);
    virtual ~hkBufferedStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual int peek(void *, int);
    virtual hkBool isOk() const;
    virtual hkSeekableStreamReader *isSeekTellSupported();
    virtual hkResult seek(int, hkSeekableStreamReader::SeekWhence);
    virtual int tell() const;
    static const int iReadBufferBlockSizeC;
protected:
    hkStreamReader *m_stream;
    hkSeekableStreamReader *m_seekStream;
    Buffer m_buf;
};
