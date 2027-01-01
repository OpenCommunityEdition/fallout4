#pragma once
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;
struct hkResult;

class hkSubStreamWriter : public hkStreamWriter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSubStreamWriter(hkStreamWriter *, int);
    hkSubStreamWriter(hkStreamWriter *);
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const;
protected:
    hkStreamWriter * m_childStream;  // 0x10
    int m_startOffset;  // 0x18
};
