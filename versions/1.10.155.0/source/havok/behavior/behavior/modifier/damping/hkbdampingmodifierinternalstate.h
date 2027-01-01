#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbDampingModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbDampingModifierInternalState);
    hkbDampingModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbDampingModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkVector4f m_dampedVector;  // 0x10
    hkVector4f m_vecErrorSum;  // 0x20
    hkVector4f m_vecPreviousError;  // 0x30
    float m_dampedValue;  // 0x40
    float m_errorSum;  // 0x44
    float m_previousError;  // 0x48
};
