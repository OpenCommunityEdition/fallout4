#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"

class hkBool;
struct hkContainerHeapAllocator;

class hkReplayStreamReader : public hkStreamReader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkReplayStreamReader(hkStreamReader *);
    virtual ~hkReplayStreamReader();
    virtual int read(void *, int);
    virtual hkBool isOk() const;
    void rewind();
private:
    hkStreamReader * m_stream;  // 0x10
    unsigned int m_current;  // 0x18
    hkArray<char, hkContainerHeapAllocator> m_buf;  // 0x20
};
