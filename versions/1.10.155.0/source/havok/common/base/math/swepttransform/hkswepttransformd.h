#pragma once
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkSimdDouble64;
class hkTransformd;

class hkSweptTransformd {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSweptTransformd);
    hkSweptTransformd();
    void _approxTransformAt(const hkSimdDouble64 &, hkTransformd &) const;
    void _approxTransformAt(float, hkTransformd &) const;
    void approxTransformAt(const hkSimdDouble64 &, hkTransformd &) const;
    void approxTransformAt(float, hkTransformd &) const;
    hkSimdDouble64 getInterpolationValue(const hkSimdDouble64 &) const;
    double getInterpolationValue(float) const;
    hkSimdDouble64 getInterpolationValueHiAccuracy(const hkSimdDouble64 &, const hkSimdDouble64 &) const;
    double getInterpolationValueHiAccuracy(float, double) const;
    float getBaseTime() const;
    hkSimdDouble64 getBaseTimeSr() const;
    double getInvDeltaTime() const;
    hkSimdDouble64 getInvDeltaTimeSr() const;
    void initSweptTransform(const hkVector4d &, const hkQuaterniond &);
    hkVector4d m_centerOfMass0;
    hkVector4d m_centerOfMass1;
    hkQuaterniond m_rotation0;
    hkQuaterniond m_rotation1;
    hkVector4d m_centerOfMassLocal;
};
