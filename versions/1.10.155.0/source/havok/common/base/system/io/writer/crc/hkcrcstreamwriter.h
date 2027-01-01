#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;

template <class T, int N>
class hkCrcStreamWriter : public hkStreamWriter {
public:
    hkCrcStreamWriter(T);
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
    T getCrc() const;
    static T calcPermute(T);
protected:
    T m_crc;
};

class hkCrc32StreamWriter : public hkCrcStreamWriter<unsigned int, 3988292384> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkCrc32StreamWriter);
    hkCrc32StreamWriter(unsigned int);
};

class hkCrc64StreamWriter : public hkCrcStreamWriter<unsigned __int64, -3932672073523589310> {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkCrc64StreamWriter);
    hkCrc64StreamWriter(unsigned __int64);
    static const unsigned __int64 g_crc64lookupTable[256];
};
