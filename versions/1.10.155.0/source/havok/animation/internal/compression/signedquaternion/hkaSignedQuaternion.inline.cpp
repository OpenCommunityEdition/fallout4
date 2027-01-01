// The inline functions and templates of headers that the original's compiler wrote out for hkaSignedQuaternion.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

template unsigned int hkVector4fComparison::allAreSet<3>() const;
template hkSimdFloat32 const hkSimdFloat32::getConstant<9>();
template hkVector4f const & hkVector4f::getConstant<9>();
