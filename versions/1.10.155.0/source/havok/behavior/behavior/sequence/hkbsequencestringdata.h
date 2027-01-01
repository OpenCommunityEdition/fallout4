#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbSequenceStringData : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbSequenceStringData(hkFinishLoadedObjectFlag);
    hkbSequenceStringData();
    static const hkInternalClassMember Members[0];
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_eventNames;  // 0x10
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_variableNames;  // 0x20
};
