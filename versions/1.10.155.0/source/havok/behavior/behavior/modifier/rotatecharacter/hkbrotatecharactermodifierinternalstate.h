#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbRotateCharacterModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbRotateCharacterModifierInternalState);
    hkbRotateCharacterModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbRotateCharacterModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    float m_angle;  // 0x10
};
