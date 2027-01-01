#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkbPoweredRagdollControlData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbPoweredRagdollControlData(hkFinishLoadedObjectFlag);
    hkbPoweredRagdollControlData();
    static const hkInternalClassMember Members[0];
    float m_maxForce;  // 0x0
    float m_tau;  // 0x4
    float m_damping;  // 0x8
    float m_proportionalRecoveryVelocity;  // 0xc
    float m_constantRecoveryVelocity;  // 0x10
};
