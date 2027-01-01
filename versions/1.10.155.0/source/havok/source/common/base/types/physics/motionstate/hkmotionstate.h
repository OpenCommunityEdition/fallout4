#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkufloat8.h"
#include "havok/source/common/base/math/swepttransform/hkswepttransformf.h"

class hkClass;
class hkQuaternionf;
struct hkInternalClassMember;

class hkMotionState {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkMotionState();
    void initMotionState(const hkVector4f &, const hkQuaternionf &);
    const hkTransformf & getTransform() const;
    hkTransformf & getTransform();
    hkSweptTransformf & getSweptTransform();
    const hkSweptTransformf & getSweptTransform() const;
    static const hkInternalClassMember Members[0];
protected:
    hkTransformf m_transform;  // 0x0
    hkSweptTransformf m_sweptTransform;  // 0x40
public:
    hkVector4f m_deltaAngle;  // 0x90
    float m_objectRadius;  // 0xa0
    hkHalf m_linearDamping;  // 0xa4
    hkHalf m_angularDamping;  // 0xa6
    hkHalf m_timeFactor;  // 0xa8
    hkUFloat8 m_maxLinearVelocity;  // 0xaa
    hkUFloat8 m_maxAngularVelocity;  // 0xab
    unsigned char m_deactivationClass;  // 0xac
};
