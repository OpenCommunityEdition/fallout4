#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbGetUpModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbGetUpModifierInternalState);
    hkbGetUpModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbGetUpModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    float m_timeSinceBegin;  // 0x10
    float m_timeStep;  // 0x14
    hkBool m_initNextModify;  // 0x18
};
