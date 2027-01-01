#pragma once
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;

template <class T, int U>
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkCrc32StreamWriter(unsigned int);
};

class hkCrc64StreamWriter : public hkCrcStreamWriter<unsigned __int64, -3932672073523589310> {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkCrc64StreamWriter(unsigned __int64);
    static const unsigned __int64 g_crc64lookupTable[256];
};
