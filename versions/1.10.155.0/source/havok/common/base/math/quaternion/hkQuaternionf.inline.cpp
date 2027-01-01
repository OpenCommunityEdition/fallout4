// The inline functions and templates of headers that the original's compiler wrote out for hkQuaternionf.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

template hkSimdFloat32 const hkSimdFloat32::getConstant<50>();
template hkSimdFloat32 const hkSimdFloat32::getConstant<54>();
template int hkVector4f::getIndexOfMaxAbsComponent<3>() const;

#ifdef BETAVERSION
template unsigned int hkVector4f::isOk<4>() const;
#endif
