#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbSequenceInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbSequenceInternalState);

    hkbSequenceInternalState(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_nextSampleEvents(flag), m_nextSampleReals(flag), m_nextSampleBools(flag), m_nextSampleInts(flag) {}

    hkbSequenceInternalState() {}
    static const hkInternalClassMember Members[0];
    hkArray<int, hkContainerHeapAllocator> m_nextSampleEvents;  // 0x10
    hkArray<int, hkContainerHeapAllocator> m_nextSampleReals;  // 0x20
    hkArray<int, hkContainerHeapAllocator> m_nextSampleBools;  // 0x30
    hkArray<int, hkContainerHeapAllocator> m_nextSampleInts;  // 0x40
    float m_time;  // 0x50
    hkBool m_isEnabled;  // 0x54
};
