#pragma once
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
struct hkContainerDebugAllocator;

class hkVdbCommandWriter : public hkStreamWriter {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkVdbCommandWriter(hkStreamWriter *, unsigned char, unsigned int);
    virtual void flush();
    virtual ~hkVdbCommandWriter();
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
protected:
    void writeCommand(hkBool);
    hkArray<char, hkContainerDebugAllocator> m_buffer;  // 0x10
    hkStreamWriter * m_writer;  // 0x20
    int m_writePos;  // 0x28
    unsigned char m_command;  // 0x2c
};
