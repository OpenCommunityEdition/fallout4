#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/writer/hkstreamwriter.h"

class hkBool;
struct hkResult;

class hkOffsetOnlyStreamWriter : public hkStreamWriter {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkOffsetOnlyStreamWriter);
    hkOffsetOnlyStreamWriter();
    virtual hkBool isOk() const;
    virtual int write(const void *, int);
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const;
protected:
    int m_offset;
    int m_eofOffset;
};
