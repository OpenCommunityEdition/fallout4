#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/serialize/data/hkdataobjectdeclarations.h"
#include "havok/source/common/base/container/array/hkarray.h"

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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        hkDataObject_Handle m_handle;  // 0x0
        void * m_addr;  // 0x10
        hkBool m_isVariant;  // 0x18
        hkBool m_isOwning;  // 0x19
    };
    struct Alloc {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void set(void *, int);
        void * m_addr;  // 0x0
        int m_size;  // 0x8
    };
    struct DummyArray {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        void * data;  // 0x0
        int size;  // 0x8
        int capacity;  // 0xc
    };
    struct DummyRelArray {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        unsigned short size;  // 0x0
        unsigned short offset;  // 0x2
    };
    struct CopyInfoOut {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        CopyInfoOut();
        void addPointer(const hkDataObject &, void *, unsigned int);
        void addVariant(const hkDataObject &, hkVariant *, unsigned int);
        void addAlloc(void *, int);
        hkArray<hkDataObjectToNative::PointerInfo, hkContainerTempAllocator> pointersOut;  // 0x0
        hkArray<hkDataObjectToNative::Alloc, hkContainerTempAllocator> allocs;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkDataObjectToNative(const hkClassNameRegistry *, unsigned int);
    hkVariant allocateObject(const hkDataObject &, hkDataObjectToNative::CopyInfoOut &);
    hkResult fillNativeMembers(void *, const hkDataObject &, hkDataObjectToNative::CopyInfoOut &);
protected:
    const hkClass * findClassOf(const hkDataObject &);
    hkResult copyIntoNativeArray(void *, const hkClassMember &, const hkDataArray &, hkDataObjectToNative::CopyInfoOut &);
    hkResult copyIntoRelArray(void *, const hkClassMember &, const hkDataArray &, hkDataObjectToNative::CopyInfoOut &, void *&, void *);
    hkResult fillNativeEnumMember(void *, const hkClassMember &, const hkDataObject_Value &, const hkClass &);
    const hkClass * getMemberClassAndCheck(const hkClassMember &, const hkDataObject &);
    const hkClassNameRegistry * m_classReg;  // 0x0
    unsigned int m_allocatedOnHeap;  // 0x8
};
