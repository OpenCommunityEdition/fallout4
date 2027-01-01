// The inline functions and templates of headers that the original's compiler wrote out for hkpSimpleConstraintUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#endif

#ifdef BETAVERSION
template hkSimdFloat32 const hkMatrix3f::getElement<1, 1>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<1, 2>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<2, 2>() const;
template hkSimdFloat32 const hkMatrix3f::getElement<3, 1>() const;
#endif
