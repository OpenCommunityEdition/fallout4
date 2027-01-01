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
    HK_DECLARE_CLASS_ALLOCATOR(hkbEventsFromRangeModifierInternalState);
    hkbEventsFromRangeModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_wasActiveInPreviousFrame(flag) {}
    hkbEventsFromRangeModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkArray<hkBool, hkContainerHeapAllocator> m_wasActiveInPreviousFrame;  // 0x10
};
