#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"

class hkBool;
struct hkContainerHeapAllocator;

class hkReplayStreamReader : public hkStreamReader {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkReplayStreamReader);
    hkReplayStreamReader(hkStreamReader *);
    virtual ~hkReplayStreamReader();
    virtual int read(void *, int);
    virtual hkBool isOk() const;
    void rewind();
private:
    hkStreamReader *m_stream;
    unsigned int m_current;
    hkArray<char, hkContainerHeapAllocator> m_buf;
};
