#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkOstream;
class hkTraceStream;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkTraceStream : public hkReferencedObject, public hkSingleton<hkTraceStream> {
public:
    struct Title {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Title(const char *);
        Title();
        static const hkInternalClassMember Members[0];
        char m_value[32];  // 0x0
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void disableTitle(const char *);
    void reset();
    void printf(const char *, const char *, ...);
    void dontPrintf(const char *, const char *, ...);
    hkTraceStream(hkFinishLoadedObjectFlag);
    hkTraceStream();
    hkOstream * m_stream;  // 0x10
    int m_counter;  // 0x18
    hkArray<hkTraceStream::Title, hkContainerHeapAllocator> m_titles;  // 0x20
};
