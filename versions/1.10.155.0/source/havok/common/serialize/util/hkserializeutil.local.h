#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/system/io/reader/hkstreamreader.h"
#include "havok/common/serialize/packfile/hkpackfilewriter.h"
#include "havok/common/serialize/tagfile/hktagfilewriter.h"

class hkBool;
class hkClass;
class hkClassNameRegistry;
class hkDataObject;
class hkDataWorldNative;
class hkSeekableStreamReader;
struct hkContainerTempAllocator;

namespace  {

class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener {
public:
    ForwardingPackfileListerer(hkPackfileWriter::AddObjectListener *, hkDataWorldNative &, hkClassNameRegistry *);
    virtual hkDataObject addDataObjectCallback(const hkDataObject &);
private:
    hkDataObject wrapObject(void *, const hkClass &) const;
    hkPackfileWriter::AddObjectListener *m_listener;
    hkDataWorldNative &m_nativeWorld;
    hkClassNameRegistry *m_classReg;
};

class PeekStreamReader : public hkStreamReader {
public:
    HK_DECLARE_CLASS_ALLOCATOR(PeekStreamReader);
    PeekStreamReader(hkStreamReader *);
    virtual hkBool isOk() const;
    virtual int read(void *, int);
    virtual int peek(void *, int);
    virtual hkSeekableStreamReader *isSeekTellSupported();
    void resetPos();
private:
    void expandPeekBuffer(const int);
    hkStreamReader *m_underlyingStream;
    hkArray<char, hkContainerTempAllocator> m_peekBuffer;
    int m_curPos;
};

}  // namespace
