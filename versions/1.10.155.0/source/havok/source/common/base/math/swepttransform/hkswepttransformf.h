#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkClass;
class hkSimdFloat32;
class hkTransformf;
struct hkInternalClassMember;

class hkSweptTransformf {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    static const hkInternalClassMember Members[0];
    hkVector4f m_centerOfMass0;  // 0x0
    hkVector4f m_centerOfMass1;  // 0x10
    hkQuaternionf m_rotation0;  // 0x20
    hkQuaternionf m_rotation1;  // 0x30
    hkVector4f m_centerOfMassLocal;  // 0x40
};
