#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/object/hksingleton.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkOstream;
class hkTraceStream;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkTraceStream : public hkReferencedObject, public hkSingleton<hkTraceStream> {
public:
    struct Title {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Title);
        static const hkClass &staticClass();
        Title(const char *);
        Title();
        static const hkInternalClassMember Members[];
        char m_value[32];
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkTraceStream);
    void disableTitle(const char *);
    void reset();
    void printf(const char *, const char *, ...);
    void dontPrintf(const char *, const char *, ...);
    hkTraceStream(hkFinishLoadedObjectFlag);
    hkTraceStream() {
        m_stream = 0;
        m_counter = 0;
    }
    hkOstream *m_stream;
    int m_counter;
    hkArray<Title, hkContainerHeapAllocator> m_titles;
};
