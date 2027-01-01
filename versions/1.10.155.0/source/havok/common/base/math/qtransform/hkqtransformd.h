#pragma once
#include "havok/common/base/math/quaternion/hkquaterniond.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQTransformd;
class hkSimdDouble64;
class hkTransformd;
struct hkInternalClassMember;

class hkQTransformd {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQTransformd);
    hkQTransformd(hkFinishLoadedObjectFlag);
    hkQTransformd(const hkQTransformd &);
    hkQTransformd(const hkQuaterniond &, const hkVector4d &);
    hkQTransformd();
    void set(const hkTransformd &);
    void set(const hkQuaterniond &q, const hkVector4d &t);
    void setIdentity();
    void setZero();
    void add(const hkQTransformd &);
    static const hkQTransformd &getIdentity();
    const hkVector4d &getTranslation() const;
    void setTranslation(const hkVector4d &t);
    const hkQuaterniond &getRotation() const;
    void setRotation(const hkQuaterniond &q);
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
    hkQuaterniond m_rotation;
    hkVector4d m_translation;
};

#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/qtransform/hkqtransformd.inl"
