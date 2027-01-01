#pragma once
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbCameraShakeEventPayload : public hkbEventPayload {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbCameraShakeEventPayload);
    static const hkClass & staticClass();
    hkbCameraShakeEventPayload(hkFinishLoadedObjectFlag flag) : hkbEventPayload(flag) {}
    hkbCameraShakeEventPayload();
    static const hkInternalClassMember Members[0];
    float m_amplitude;  // 0x10
    float m_halfLife;  // 0x14
};
