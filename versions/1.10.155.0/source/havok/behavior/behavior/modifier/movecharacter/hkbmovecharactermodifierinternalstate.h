#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbMoveCharacterModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbMoveCharacterModifierInternalState);
    hkbMoveCharacterModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbMoveCharacterModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    float m_timeSinceLastModify;  // 0x10
};
