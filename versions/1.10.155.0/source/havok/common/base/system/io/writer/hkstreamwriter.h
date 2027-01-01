#pragma once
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
    virtual void flush();
    virtual hkBool seekTellSupported() const;
    virtual hkResult seek(int, hkStreamWriter::SeekWhence);
    virtual int tell() const;
    virtual hkBool isBuffered() const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStreamWriter();
};
