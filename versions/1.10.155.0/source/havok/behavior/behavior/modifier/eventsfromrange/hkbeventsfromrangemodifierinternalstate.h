#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbEventsFromRangeModifierInternalState(hkFinishLoadedObjectFlag);
    hkbEventsFromRangeModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkArray<hkBool, hkContainerHeapAllocator> m_wasActiveInPreviousFrame;  // 0x10
};
