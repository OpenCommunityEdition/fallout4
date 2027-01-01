#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbDelayedModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbDelayedModifierInternalState);
    hkbDelayedModifierInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbDelayedModifierInternalState() {}
    static const hkInternalClassMember Members[0];
    float m_secondsElapsed;  // 0x10
    hkBool m_isActive;  // 0x14
};
