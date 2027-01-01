#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbBehaviorGraphStringData : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbBehaviorGraphStringData(hkFinishLoadedObjectFlag);
    hkbBehaviorGraphStringData();
    static const hkInternalClassMember Members[0];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames;  // 0x10
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_attributeNames;  // 0x20
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_variableNames;  // 0x30
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_characterPropertyNames;  // 0x40
};
