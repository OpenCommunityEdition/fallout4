#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
struct hkResult;

extern const hkClass hkBufferedStreamWriterClass;

class hkBufferedStreamWriter : public hkStreamWriter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkBufferedStreamWriter);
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
    virtual const hkClass *getClassType() const { return &hkBufferedStreamWriterClass; }
protected:
    int flushBuffer();
    hkStreamWriter *m_stream;
    char *m_buf;
    int m_bufSize;
    int m_bufCapacity;
    hkBool m_ownBuffer;
};
