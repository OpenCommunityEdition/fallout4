#pragma once
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

class hkBool;
class hkStreamReader;
struct hkResult;

class hkBufferedStreamReader : public hkSeekableStreamReader {
public:
    struct Buffer {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Buffer(int);
        ~Buffer();
        char * begin;  // 0x0
        int current;  // 0x8
        int size;  // 0xc
        int capacity;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBufferedStreamReader(hkStreamReader *, int);
    virtual ~hkBufferedStreamReader();
    virtual int read(void *, int);
    virtual int skip(int);
    virtual int peek(void *, int);
    virtual hkBool isOk() const;
    virtual hkSeekableStreamReader * isSeekTellSupported();
    virtual hkResult seek(int, hkSeekableStreamReader::SeekWhence);
    virtual int tell() const;
    static const int iReadBufferBlockSizeC;
protected:
    hkStreamReader * m_stream;  // 0x10
    hkSeekableStreamReader * m_seekStream;  // 0x18
    hkBufferedStreamReader::Buffer m_buf;  // 0x20
};
