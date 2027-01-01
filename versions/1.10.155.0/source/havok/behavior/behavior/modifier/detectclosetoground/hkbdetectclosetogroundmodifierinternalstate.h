#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbDetectCloseToGroundModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbDetectCloseToGroundModifierInternalState);
    hkbDetectCloseToGroundModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbDetectCloseToGroundModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    hkBool m_isCloseToGround;  // 0x10
};
