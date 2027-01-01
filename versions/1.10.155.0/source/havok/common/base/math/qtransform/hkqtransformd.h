#pragma once
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hkvector4d.h"

class hkFinishLoadedObjectFlag;
class hkQTransformd;
class hkSimdDouble64;
class hkTransformd;

class hkQTransformd {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkQTransformd(hkFinishLoadedObjectFlag);
    hkQTransformd(const hkQTransformd &);
    hkQTransformd(const hkQuaterniond &, const hkVector4d &);
    hkQTransformd();
    void set(const hkTransformd &);
    void set(const hkQuaterniond &, const hkVector4d &);
    void setIdentity();
    void setZero();
    void add(const hkQTransformd &);
    static const hkQTransformd & getIdentity();
    const hkVector4d & getTranslation() const;
    void setTranslation(const hkVector4d &);
    const hkQuaterniond & getRotation() const;
    void setRotation(const hkQuaterniond &);
    void setInverse(const hkQTransformd &);
    void _setInverse(const hkQTransformd &);
    void setMul(const hkQTransformd &, const hkTransformd &);
    void setMul(const hkTransformd &, const hkTransformd &);
    void setMul(const hkTransformd &, const hkQTransformd &);
    void setMul(const hkQTransformd &, const hkQTransformd &);
    void _setMul(const hkQTransformd &, const hkQTransformd &);
    void setMulInverseMul(const hkTransformd &, const hkTransformd &);
    void setMulInverseMul(const hkQTransformd &, const hkTransformd &);
    void setMulInverseMul(const hkTransformd &, const hkQTransformd &);
    void setMulInverseMul(const hkQTransformd &, const hkQTransformd &);
    void _setMulInverseMul(const hkQTransformd &, const hkQTransformd &);
    void setMulMulInverse(const hkQTransformd &, const hkQTransformd &);
    void _setMulMulInverse(const hkQTransformd &, const hkQTransformd &);
    bool isApproximatelyEqual(const hkQTransformd &, double) const;
    bool _isApproximatelyEqual(const hkQTransformd &, const hkSimdDouble64 &) const;
    void setInterpolate4(const hkQTransformd &, const hkQTransformd &, const hkSimdDouble64 &);
    bool isOk() const;
    hkQuaterniond m_rotation;  // 0x0
    hkVector4d m_translation;  // 0x20
};
