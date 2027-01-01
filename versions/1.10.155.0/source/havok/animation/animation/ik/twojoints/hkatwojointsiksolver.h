#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkaPose;

class hkaTwoJointsIkSolver : public hkReferencedObject {
public:
    struct Setup {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Setup();
        short m_firstJointIdx;  // 0x0
        short m_secondJointIdx;  // 0x2
        short m_endBoneIdx;  // 0x4
        short m_firstJointTwistIdx;  // 0x6
        short m_secondJointTwistIdx;  // 0x8
        hkVector4f m_hingeAxisLS;  // 0x10
        float m_cosineMaxHingeAngle;  // 0x20
        float m_cosineMinHingeAngle;  // 0x24
        float m_maxHingeAngleDifference;  // 0x28
        float m_firstJointIkGain;  // 0x2c
        float m_secondJointIkGain;  // 0x30
        float m_endJointIkGain;  // 0x34
        hkVector4f m_endTargetMS;  // 0x40
        hkQuaternionf m_endTargetRotationMS;  // 0x50
        hkVector4f m_endBoneOffsetLS;  // 0x60
        hkQuaternionf m_endBoneRotationOffsetLS;  // 0x70
        hkBool m_enforceEndPosition;  // 0x80
        hkBool m_enforceEndRotation;  // 0x81
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static hkBool solve(const hkaTwoJointsIkSolver::Setup &, hkaPose &);
};
