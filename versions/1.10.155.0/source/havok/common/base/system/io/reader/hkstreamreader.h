#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkSeekableStreamReader;
struct hkResult;

class hkStreamReader : public hkReferencedObject {
public:
    virtual hkBool isOk() const = 0;
    virtual int read(void *, int) = 0;
    virtual int skip(int);
    virtual int peek(void *, int);
    virtual hkSeekableStreamReader *isSeekTellSupported() { return 0; }
    HK_DECLARE_CLASS_ALLOCATOR(hkStreamReader);
    hkStreamReader();
};

class hkSeekableStreamReader : public hkStreamReader {
public:
    enum SeekWhence {
        STREAM_SET,
        STREAM_CUR,
        STREAM_END,
    };
    virtual hkResult seek(int, SeekWhence) = 0;
    virtual int tell() const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkSeekableStreamReader);
    virtual hkSeekableStreamReader *isSeekTellSupported() { return this; }
};
