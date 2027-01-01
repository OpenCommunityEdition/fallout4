#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/swepttransform/hkswepttransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkufloat8.h"

class hkClass;
class hkQuaternionf;
struct hkInternalClassMember;

class hkMotionState {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkMotionState);
    hkMotionState();
    void initMotionState(const hkVector4f &, const hkQuaternionf &);
    const hkTransformf &getTransform() const { return m_transform; }
    hkTransformf &getTransform();
    hkSweptTransformf &getSweptTransform();
    const hkSweptTransformf &getSweptTransform() const { return m_sweptTransform; }
    static const hkInternalClassMember Members[];
protected:
    hkTransformf m_transform;
    hkSweptTransformf m_sweptTransform;
public:
    hkVector4f m_deltaAngle;
    float m_objectRadius;
    hkHalf m_linearDamping;
    hkHalf m_angularDamping;
    hkHalf m_timeFactor;
    hkUFloat8 m_maxLinearVelocity;
    hkUFloat8 m_maxAngularVelocity;
    unsigned char m_deactivationClass;
};
