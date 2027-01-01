#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/system/io/reader/hkstreamreader.h"
#include "havok/source/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/source/common/serialize/tagfile/hktagfilewriter.h"

class hkBool;
class hkClass;
class hkClassNameRegistry;
class hkDataObject;
class hkDataWorldNative;
class hkSeekableStreamReader;
struct hkContainerTempAllocator;

namespace `anonymous-namespace' {

class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener {
public:
    ForwardingPackfileListerer(hkPackfileWriter::AddObjectListener *, hkDataWorldNative &, hkClassNameRegistry *);
    virtual hkDataObject addDataObjectCallback(const hkDataObject &);
private:
    hkDataObject wrapObject(void *, const hkClass &) const;
    hkPackfileWriter::AddObjectListener * m_listener;  // 0x10
    hkDataWorldNative & m_nativeWorld;  // 0x18
    hkClassNameRegistry * m_classReg;  // 0x20
};

class PeekStreamReader : public hkStreamReader {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    PeekStreamReader(hkStreamReader *);
    virtual hkBool isOk() const;
    virtual int read(void *, int);
    virtual int peek(void *, int);
    virtual hkSeekableStreamReader * isSeekTellSupported();
    void resetPos();
private:
    void expandPeekBuffer(const int);
    hkStreamReader * m_underlyingStream;  // 0x10
    hkArray<char, hkContainerTempAllocator> m_peekBuffer;  // 0x18
    int m_curPos;  // 0x28
};

}  // namespace `anonymous-namespace'
