#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbCharacterControllerModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacterControllerModifierInternalState);
    hkbCharacterControllerModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbCharacterControllerModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkVector4f m_gravity;  // 0x10
    hkBool m_isInitialVelocityAdded;  // 0x20
    hkBool m_isTouchingGround;  // 0x21
};
