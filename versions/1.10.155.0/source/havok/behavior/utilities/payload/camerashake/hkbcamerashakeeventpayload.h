#pragma once
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbCameraShakeEventPayload : public hkbEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCameraShakeEventPayload(hkFinishLoadedObjectFlag);
    hkbCameraShakeEventPayload();
    static const hkInternalClassMember Members[0];
    float m_amplitude;  // 0x10
    float m_halfLife;  // 0x14
};
