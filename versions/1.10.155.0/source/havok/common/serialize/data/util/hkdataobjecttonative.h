#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"

class hkClass;
class hkClassMember;
class hkClassNameRegistry;
class hkDataArray;
class hkDataObject;
class hkDataObject_Value;
struct hkContainerTempAllocator;
struct hkResult;
struct hkVariant;

class hkDataObjectToNative {
public:
    struct PointerInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(PointerInfo);
        hkDataObject_Handle m_handle;
        void *m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
    struct Alloc {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Alloc);
        void set(void *p, int n) {
            m_addr = p;
            m_size = n;
        }

        void *m_addr;
        int m_size;
    };
    struct DummyArray {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DummyArray);
        void *data;
        int size;
        int capacity;
    };
    struct DummyRelArray {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(DummyRelArray);
        unsigned short size;
        unsigned short offset;
    };
    struct CopyInfoOut {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CopyInfoOut);
        CopyInfoOut();
        void addPointer(const hkDataObject &, void *, unsigned int);
        void addVariant(const hkDataObject &, hkVariant *, unsigned int);
        void addAlloc(void *, int);
        hkArray<PointerInfo, hkContainerTempAllocator> pointersOut;
        hkArray<Alloc, hkContainerTempAllocator> allocs;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkDataObjectToNative);
    hkDataObjectToNative(const hkClassNameRegistry *apClassNameRegistry, unsigned int auiValue) :
        m_classReg(apClassNameRegistry),
        m_allocatedOnHeap(auiValue) {
    }
    hkVariant allocateObject(const hkDataObject &, CopyInfoOut &);
    hkResult fillNativeMembers(void *, const hkDataObject &, CopyInfoOut &);
protected:
    const hkClass *findClassOf(const hkDataObject &);
    hkResult copyIntoNativeArray(void *, const hkClassMember &, const hkDataArray &, CopyInfoOut &);
    hkResult copyIntoRelArray(void *, const hkClassMember &, const hkDataArray &, CopyInfoOut &, void *&, void *);
    hkResult fillNativeEnumMember(void *, const hkClassMember &, const hkDataObject_Value &, const hkClass &);
    const hkClass *getMemberClassAndCheck(const hkClassMember &, const hkDataObject &);
    const hkClassNameRegistry *m_classReg;
    unsigned int m_allocatedOnHeap;
};
