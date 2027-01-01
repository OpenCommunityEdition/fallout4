#pragma once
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
    virtual hkSeekableStreamReader * isSeekTellSupported();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkStreamReader();
};

class hkSeekableStreamReader : public hkStreamReader {
public:
    enum SeekWhence {
        STREAM_SET,
        STREAM_CUR,
        STREAM_END,
    };
    virtual hkResult seek(int, hkSeekableStreamReader::SeekWhence) = 0;
    virtual int tell() const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual hkSeekableStreamReader * isSeekTellSupported();
};
