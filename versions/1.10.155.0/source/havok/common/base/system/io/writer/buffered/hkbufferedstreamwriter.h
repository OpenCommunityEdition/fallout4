#pragma once
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkResult;

class hkBufferedStreamWriter : public hkStreamWriter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkBufferedStreamWriter(void *, int, hkBool);
    hkBufferedStreamWriter(hkStreamWriter *, int);
    virtual ~hkBufferedStreamWriter();
    virtual int write(const void *, int);
    virtual void flush();
    virtual hkBool isOk() const;
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const;
    virtual hkBool isBuffered() const;
    virtual const hkClass * getClassType() const;
protected:
    int flushBuffer();
    hkStreamWriter * m_stream;  // 0x10
    char * m_buf;  // 0x18
    int m_bufSize;  // 0x20
    int m_bufCapacity;  // 0x24
    hkBool m_ownBuffer;  // 0x28
};
