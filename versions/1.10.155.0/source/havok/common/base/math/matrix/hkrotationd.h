#pragma once
#include "havok/common/base/math/matrix/hkmatrix3d.h"

class hkQuaterniond;
class hkRotationd;
class hkSimdDouble64;
class hkVector4d;
namespace hkTrait { template <int T> struct TraitBool; }

class hkRotationd : public hkMatrix3d {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    void set(const hkQuaterniond &);
    void setAxisAngle(const hkVector4d &, const hkSimdDouble64 &);
    void setAxisAngle(const hkVector4d &, double);
    bool isOrthonormal(double) const;
    static const hkRotationd & getIdentity();
    bool isOk() const;
    void renormalize();
};
