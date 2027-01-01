#pragma once
#include "havok/common/base/math/matrix/hkmatrix3f.h"

class hkQuaternionf;
class hkRotationf;
class hkSimdFloat32;
class hkVector4f;
namespace hkTrait { template <int T> struct TraitBool; }

class hkRotationf : public hkMatrix3f {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    void set(const hkQuaternionf &);
    void setAxisAngle(const hkVector4f &, const hkSimdFloat32 &);
    void setAxisAngle(const hkVector4f &, float);
    bool isOrthonormal(float) const;
    static const hkRotationf & getIdentity();
    bool isOk() const;
    void renormalize();
};
