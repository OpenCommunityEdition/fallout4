#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbManualSelectorTransitionEffectInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbManualSelectorTransitionEffectInternalState);
    hkbManualSelectorTransitionEffectInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbManualSelectorTransitionEffectInternalState() {}
    static const hkInternalClassMember Members[0];
    unsigned char m_currentTransitionEffectIndex;  // 0x10
};
