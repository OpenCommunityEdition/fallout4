#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkDataObject;
class hkStreamWriter;
struct hkContainerHeapAllocator;
struct hkResult;

class hkTagfileWriter : public hkReferencedObject {
public:
    class AddDataObjectListener : public hkReferencedObject {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject &) = 0;
        HK_DECLARE_CLASS_ALLOCATOR(AddDataObjectListener);
    };
    struct Options {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Options);
        Options(const Options &);
        Options() : m_verbose(false), m_exact(true), m_writeSerializeIgnored(false) {}
        Options &useVerbose(hkBool b) {
            m_verbose = b;
            return *this;
        }

        Options &useExact(hkBool b) {
            m_exact = b;
            return *this;
        }

        Options &useWriteSerializeIgnored(hkBool);
        hkBool m_verbose;
        hkBool m_exact;
        hkBool m_writeSerializeIgnored;
        hkArray<unsigned short, hkContainerHeapAllocator> m_truePredicates;
    };
    virtual hkResult save(const hkDataObject &, hkStreamWriter *, AddDataObjectListener *, const Options &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkTagfileWriter);
};
