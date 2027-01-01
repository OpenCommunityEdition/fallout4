// The inline functions and templates of headers that the original's compiler wrote out for hknpConvexShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkStridedVertices;
struct __declspec(dllexport) hknpShapeMassProperties;
class __declspec(dllexport) hkVector4f;
class __declspec(dllexport) hkIntVector;
class __declspec(dllexport) hknpConvexPolytopeShape;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) hkMatrix3f;
class __declspec(dllexport) hkVector4fComparison;
class __declspec(dllexport) hknpShape;
namespace hkcdGsk { struct __declspec(dllexport) Cache; }

#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/relarray/hkrelarray.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/matrix/hkmatrix3f.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/math/vector/mx/hkmxvectorf.h"
#include "havok/common/base/math/vector/mx/hkmxvectorutil.h"
#include "havok/common/base/types/geometry/hkstridedvertices.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/convex/hknpconvexshapeutil.h"
#include "havok/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/relarray/hkrelarray.h"
#include "havok/source/common/base/types/geometry/hkstridedvertices.h"
#include "havok/source/physics/physics/collide/shape/convex/polytope/hknpconvexpolytopeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskdata.h"
#include "havok/source/geometry/internal/algorithms/gsk/hkcdgskdata.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
void (*phkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH)(const hkMxVectorf<4> &, const hkMxVectorf<4> &, hkMxVectorf<4> &) = &hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirectionH;
template hkIntVector const & hkIntVector::getConstant<5>();
template float const * hkAddByteOffsetConst<float>(float const *, __int64);
template hkSimdFloat32 const hkVector4f::lengthInverse<3, (hkMathAccuracyMode)2, (hkMathNegSqrtMode)0>() const;
template void hkVector4f::normalize<3, (hkMathAccuracyMode)2, (hkMathNegSqrtMode)0>();
template unsigned int hkVector4f::normalizeIfNotZero<3, (hkMathAccuracyMode)1, (hkMathNegSqrtMode)1>();
template unsigned int hkVector4f::normalizeIfNotZero<3>();
template void hkVector4f::setConstant<1>();
template void hkVector4f::setConstant<4>();
template void hkVector4f::setDiv<(hkMathAccuracyMode)1, (hkMathDivByZeroMode)0>(hkVector4f const &, hkVector4f const &);
template void hkIntVector::splatImmediate32<4>();
template hkSimdFloat32 const hkSimdFloat32::sqrtInverse<(hkMathAccuracyMode)2, (hkMathNegSqrtMode)0>() const;
template hkVector4f * hkArrayBase<hkVector4f>::begin();
template hkVector4f const * hkRelArray<hkVector4f>::begin() const;
template struct Emit<float (hknpShape::MassConfig::*)(float) const, &hknpShape::MassConfig::calcMassFromVolume>;
template struct Emit<void (*)(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::dot4_1vs4>;
template hkVector4f * hkArrayBase<hkVector4f>::expandByUnchecked(int);
template struct Emit<hknpShape::MassConfig (*)(float, float, hknpShape::MassConfig::Quality), &hknpShape::MassConfig::fromDensity>;
