// The inline functions and templates of headers that the original's compiler wrote out for hkQsTransformf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkTransformf;
class __declspec(dllexport) hkMatrix4f;

#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

template unsigned int hkVector4f::allEqual<4>(hkVector4f const &, hkSimdFloat32 const &) const;
