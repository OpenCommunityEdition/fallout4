#pragma once
#include "havok/common/base/types/hktrait.h"
#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkQuaterniond;
class hkRotationd;
class hkSimdDouble64;
class hkVector4d;

class hkRotationd : public hkMatrix3d {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkRotationd);
    HK_DECLARE_POD_TYPE();
    void set(const hkQuaterniond &);
    void setAxisAngle(const hkVector4d &, const hkSimdDouble64 &);
    void setAxisAngle(const hkVector4d &, double);
    bool isOrthonormal(double) const;
    static const hkRotationd &getIdentity();
    bool isOk() const;
    void renormalize();
};

#include "havok/common/base/math/matrix/hkrotationd.inl"
