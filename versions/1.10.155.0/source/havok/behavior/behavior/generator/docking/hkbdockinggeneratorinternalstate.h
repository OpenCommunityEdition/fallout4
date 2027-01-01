#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbDockingGeneratorInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbDockingGeneratorInternalState);
    hkbDockingGeneratorInternalState(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbDockingGeneratorInternalState() {}
    static const hkInternalClassMember Members[0];
    float m_localTime;  // 0x10
    float m_previousLocalTime;  // 0x14
    float m_intervalStartLocalTime;  // 0x18
    float m_intervalEndLocalTime;  // 0x1c
};
