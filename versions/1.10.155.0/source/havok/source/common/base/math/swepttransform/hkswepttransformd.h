#pragma once
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkSimdDouble64;
class hkTransformd;

class hkSweptTransformd {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    hkVector4d m_centerOfMass0;  // 0x0
    hkVector4d m_centerOfMass1;  // 0x20
    hkQuaterniond m_rotation0;  // 0x40
    hkQuaterniond m_rotation1;  // 0x60
    hkVector4d m_centerOfMassLocal;  // 0x80
};
