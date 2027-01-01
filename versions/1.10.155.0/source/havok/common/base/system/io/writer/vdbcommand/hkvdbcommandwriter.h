#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;
struct hkContainerDebugAllocator;

class hkVdbCommandWriter : public hkStreamWriter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkVdbCommandWriter);
    hkVdbCommandWriter(hkStreamWriter *, unsigned char, unsigned int);
    virtual void flush();
    virtual ~hkVdbCommandWriter();
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
protected:
    void writeCommand(hkBool);
    hkArray<char, hkContainerDebugAllocator> m_buffer;
    hkStreamWriter *m_writer;
    int m_writePos;
    unsigned char m_command;
};
