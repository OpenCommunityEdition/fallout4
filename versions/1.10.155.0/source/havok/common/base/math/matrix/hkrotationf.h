#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
class hkVector4f;

class hkRotationf : public hkMatrix3f {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRotationf);
    HK_DECLARE_POD_TYPE();
    void set(const hkQuaternionf &);
    void setAxisAngle(const hkVector4f &, const hkSimdFloat32 &);
    void setAxisAngle(const hkVector4f &, float);
    bool isOrthonormal(float) const;
    static const hkRotationf &getIdentity();
    bool isOk() const;
    void renormalize();
};

#include "havok/common/base/math/matrix/hkrotationf.inl"
