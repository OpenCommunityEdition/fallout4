#pragma once

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

struct hkbKeyFrameControlData {
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbKeyFrameControlData(hkFinishLoadedObjectFlag);
    hkbKeyFrameControlData();
    static const hkInternalClassMember Members[0];
    float m_hierarchyGain;  // 0x0
    float m_velocityDamping;  // 0x4
    float m_accelerationGain;  // 0x8
    float m_velocityGain;  // 0xc
    float m_positionGain;  // 0x10
    float m_positionMaxLinearVelocity;  // 0x14
    float m_positionMaxAngularVelocity;  // 0x18
    float m_snapGain;  // 0x1c
    float m_snapMaxLinearVelocity;  // 0x20
    float m_snapMaxAngularVelocity;  // 0x24
    float m_snapMaxLinearDistance;  // 0x28
    float m_snapMaxAngularDistance;  // 0x2c
};

struct hkbRigidBodyRagdollControlData {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbRigidBodyRagdollControlData(hkFinishLoadedObjectFlag);
    hkbRigidBodyRagdollControlData();
    static const hkInternalClassMember Members[0];
    hkbKeyFrameControlData m_keyFrameControlData;  // 0x0
    float m_durationToBlend;  // 0x30
};
