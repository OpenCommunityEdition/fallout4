// The inline functions and templates of headers that the original's compiler wrote out for hkpDeformableFixedConstraintData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkpDeformableAngConstraintAtom;
struct __declspec(dllexport) hkpDeformableLinConstraintAtom;
class __declspec(dllexport) hkpDeformableFixedConstraintData;

#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/physics/constraint/atom/hkpconstraintatom.h"
#include "havok/physics/constraint/data/deformablefixed/hkpdeformablefixedconstraintdata.h"
#include "havok/source/common/base/math/symmetricmatrix/hksymmetricmatrix3.h"
#include "havok/source/physics/constraint/atom/hkpconstraintatom.h"

__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
float (*phkMath_sqrt)(const float) = &hkMath::sqrt;
template void hkSymmetricMatrix3Impl<float>::setDiagonal(hkSimdFloat32 const &);
