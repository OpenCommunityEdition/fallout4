#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkDataObject;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkResult;

class hkTagfileWriter : public hkReferencedObject {
public:
    class AddDataObjectListener : public hkReferencedObject {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject &) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    };
    struct Options {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Options(const hkTagfileWriter::Options &);
        Options();
        hkTagfileWriter::Options & useVerbose(hkBool);
        hkTagfileWriter::Options & useExact(hkBool);
        hkTagfileWriter::Options & useWriteSerializeIgnored(hkBool);
        hkBool m_verbose;  // 0x0
        hkBool m_exact;  // 0x1
        hkBool m_writeSerializeIgnored;  // 0x2
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;  // 0x8
    };
    virtual hkResult save(const hkDataObject &, hkStreamWriter *, hkTagfileWriter::AddDataObjectListener *, const hkTagfileWriter::Options &) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
