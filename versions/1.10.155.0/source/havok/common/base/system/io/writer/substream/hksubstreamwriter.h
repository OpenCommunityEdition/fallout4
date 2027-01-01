#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;
struct hkResult;

class hkSubStreamWriter : public hkStreamWriter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkSubStreamWriter);
    hkSubStreamWriter(hkStreamWriter *, int);
    hkSubStreamWriter(hkStreamWriter *);
    virtual hkBool isOk() const { return m_childStream->isOk(); }
    virtual int write(const void *, int);
    virtual void flush() { m_childStream->flush(); }
    virtual hkBool seekTellSupported() const { return m_childStream->seekTellSupported(); }
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const { return m_childStream->tell() - m_startOffset; }
protected:
    hkStreamWriter *m_childStream;
    int m_startOffset;
};
