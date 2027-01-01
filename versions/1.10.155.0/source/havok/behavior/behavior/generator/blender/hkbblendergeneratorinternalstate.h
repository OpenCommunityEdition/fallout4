#pragma once
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbBlenderGeneratorInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbBlenderGeneratorInternalState);

    hkbBlenderGeneratorInternalState(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_childrenInternalStates(flag), m_sortedChildren(flag) {}

    hkbBlenderGeneratorInternalState() {}
    static const hkInternalClassMember Members[0];
    hkArray<hkbBlenderGenerator::ChildInternalState, hkContainerHeapAllocator> m_childrenInternalStates;  // 0x10
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;  // 0x20
    float m_endIntervalWeight;  // 0x30
    int m_numActiveChildren;  // 0x34
    short m_beginIntervalIndex;  // 0x38
    short m_endIntervalIndex;  // 0x3a
    hkBool m_initSync;  // 0x3c
    hkBool m_doSubtractiveBlend;  // 0x3d
};
