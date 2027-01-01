#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkpRigidBody;

class hkpKeyFrameUtility {
public:
    struct KeyFrameInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(KeyFrameInfo);
        void setUsingPositionOrientationPair(const hkVector4f &, const hkQuaternionf &, const hkVector4f &, const hkQuaternionf &, float);
        void fastSetUsingPositionOrientationPair(const hkVector4f &, const hkQuaternionf &, const hkVector4f &, const hkQuaternionf &, float);
        hkVector4f m_position;
        hkQuaternionf m_orientation;
        hkVector4f m_linearVelocity;
        hkVector4f m_angularVelocity;
    };
    struct AccelerationInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(AccelerationInfo);
        AccelerationInfo();
        hkVector4f m_linearPositionFactor;
        hkVector4f m_angularPositionFactor;
        hkVector4f m_linearVelocityFactor;
        hkVector4f m_angularVelocityFactor;
        float m_maxLinearAcceleration;
        float m_maxAngularAcceleration;
        float m_maxAllowedDistance;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpKeyFrameUtility);
    static void applySoftKeyFrame(const KeyFrameInfo &, AccelerationInfo &, float, float, hkpRigidBody *);
    static void applyHardKeyFrame(const hkVector4f &, const hkQuaternionf &, float, hkpRigidBody *);
    static void applyHardKeyFrameAsynchronously(const hkVector4f &, const hkQuaternionf &, float, hkpRigidBody *);
};
