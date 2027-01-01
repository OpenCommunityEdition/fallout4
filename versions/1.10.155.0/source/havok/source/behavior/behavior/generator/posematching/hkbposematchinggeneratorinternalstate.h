#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbPoseMatchingGeneratorInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbPoseMatchingGeneratorInternalState);
    hkbPoseMatchingGeneratorInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbPoseMatchingGeneratorInternalState() {}
    static const hkInternalClassMember Members[0];
    int m_currentMatch;  // 0x10
    int m_bestMatch;  // 0x14
    float m_timeSinceBetterMatch;  // 0x18
    float m_error;  // 0x1c
    hkBool m_resetCurrentMatchLocalTime;  // 0x20
};
