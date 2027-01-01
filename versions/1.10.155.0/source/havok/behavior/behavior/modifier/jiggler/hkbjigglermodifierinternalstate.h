#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbJigglerModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbJigglerModifierInternalState);

    hkbJigglerModifierInternalState(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_currentVelocitiesWS(flag), m_currentPositions(flag) {}

    hkbJigglerModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;  // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;  // 0x20
    float m_timeStep;  // 0x30
    hkBool m_initNextModify;  // 0x34
};
