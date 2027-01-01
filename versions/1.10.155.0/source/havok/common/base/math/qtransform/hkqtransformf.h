#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQTransformf;
class hkSimdFloat32;
class hkTransformf;
struct hkInternalClassMember;

class hkQTransformf {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQTransformf);
    static const hkClass &staticClass();
    hkQTransformf(hkFinishLoadedObjectFlag) {}
    hkQTransformf(const hkQTransformf &);
    hkQTransformf(const hkQuaternionf &, const hkVector4f &);
    hkQTransformf();
    void set(const hkTransformf &);
    void set(const hkQuaternionf &q, const hkVector4f &t);
    void setIdentity();
    void setZero();
    void add(const hkQTransformf &);
    static const hkQTransformf &getIdentity();
    const hkVector4f &getTranslation() const;
    void setTranslation(const hkVector4f &t);
    const hkQuaternionf &getRotation() const;
    void setRotation(const hkQuaternionf &q);
    void setInverse(const hkQTransformf &);
    void _setInverse(const hkQTransformf &);
    void setMul(const hkQTransformf &, const hkTransformf &);
    void setMul(const hkTransformf &, const hkTransformf &);
    void setMul(const hkTransformf &, const hkQTransformf &);
    void setMul(const hkQTransformf &, const hkQTransformf &);
    void _setMul(const hkQTransformf &, const hkQTransformf &);
    void setMulInverseMul(const hkTransformf &, const hkTransformf &);
    void setMulInverseMul(const hkQTransformf &, const hkTransformf &);
    void setMulInverseMul(const hkTransformf &, const hkQTransformf &);
    void setMulInverseMul(const hkQTransformf &, const hkQTransformf &);
    void _setMulInverseMul(const hkQTransformf &, const hkQTransformf &);
    void setMulMulInverse(const hkQTransformf &, const hkQTransformf &);
    void _setMulMulInverse(const hkQTransformf &, const hkQTransformf &);
    bool isApproximatelyEqual(const hkQTransformf &, float) const;
    bool _isApproximatelyEqual(const hkQTransformf &, const hkSimdFloat32 &) const;
    void setInterpolate4(const hkQTransformf &, const hkQTransformf &, const hkSimdFloat32 &);
    bool isOk() const;
    static const hkInternalClassMember Members[];
    hkQuaternionf m_rotation;
    hkVector4f m_translation;
};

#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qtransform/hkqtransformf.inl"
