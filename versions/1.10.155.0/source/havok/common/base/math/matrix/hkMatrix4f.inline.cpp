// The inline functions and templates of headers that the original's compiler wrote out for hkMatrix4f.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

template hkSimdFloat32 const hkMatrix4f::getElement<3, 1>() const;
template hkSimdFloat32 const hkMatrix4f::getElement<3, 2>() const;
template hkSimdFloat32 const hkMatrix4f::getElement<3, 3>() const;
template hkSimdFloat32 const hkMatrix4f::getElement<3, 0>() const;
template void hkMatrix4f::getRow<3>(hkVector4f &) const;
