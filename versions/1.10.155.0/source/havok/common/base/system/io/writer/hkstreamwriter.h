#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
struct hkResult;

class hkStreamWriter : public hkReferencedObject {
public:
    enum SeekWhence {
        STREAM_SET,
        STREAM_CUR,
        STREAM_END,
    };
    virtual hkBool isOk() const = 0;
    virtual int write(const void *, int) = 0;
    virtual void flush() {}
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, SeekWhence);
    virtual int tell() const;
    virtual hkBool isBuffered() const;
    HK_DECLARE_CLASS_ALLOCATOR(hkStreamWriter);
    hkStreamWriter() {}
};
