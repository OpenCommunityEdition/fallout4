#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbLookAtModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbLookAtModifierInternalState);
    hkbLookAtModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbLookAtModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkVector4f m_lookAtLastTargetWS;  // 0x10
    float m_lookAtWeight;  // 0x20
    hkBool m_isTargetInsideLimitCone;  // 0x24
};
