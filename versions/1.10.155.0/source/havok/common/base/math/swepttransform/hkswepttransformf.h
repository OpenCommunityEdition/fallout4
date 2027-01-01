#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
struct hkInternalClassMember;

class hkSweptTransformf {
public:
    static const hkClass &staticClass();
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSweptTransformf);
    hkSweptTransformf();
    void _approxTransformAt(const hkSimdFloat32 &, hkTransformf &) const;
    void _approxTransformAt(float, hkTransformf &) const;
    void approxTransformAt(const hkSimdFloat32 &, hkTransformf &) const;
    void approxTransformAt(float, hkTransformf &) const;
    hkSimdFloat32 getInterpolationValue(const hkSimdFloat32 &) const;
    float getInterpolationValue(float) const;
    hkSimdFloat32 getInterpolationValueHiAccuracy(const hkSimdFloat32 &, const hkSimdFloat32 &) const;
    float getInterpolationValueHiAccuracy(float, float) const;
    float getBaseTime() const;
    hkSimdFloat32 getBaseTimeSr() const;
    float getInvDeltaTime() const;
    hkSimdFloat32 getInvDeltaTimeSr() const;
    void initSweptTransform(const hkVector4f &, const hkQuaternionf &);
    static const hkInternalClassMember Members[];
    hkVector4f m_centerOfMass0;
    hkVector4f m_centerOfMass1;
    hkQuaternionf m_rotation0;
    hkQuaternionf m_rotation1;
    hkVector4f m_centerOfMassLocal;
};

#include "havok/common/base/math/swepttransform/hkswepttransformf.inl"
