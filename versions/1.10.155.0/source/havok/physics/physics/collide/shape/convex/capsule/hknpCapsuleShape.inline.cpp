// The inline functions and templates of headers that the original's compiler wrote out for hknpCapsuleShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkSimdFloat32 const hkVector4f::dot<2>(hkVector4f const &) const;
template hkSimdFloat32 const hkVector4f::lengthSquared<2>() const;
template struct Emit<void (hkVector4f::*)(const hkVector4f &), &hkVector4f::setNeg<1>>;
