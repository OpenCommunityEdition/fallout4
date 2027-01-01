// The inline functions and templates of headers that the original's compiler wrote out for hkMatrix3d.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix3d;
class __declspec(dllexport) hkSimdDouble64;
class __declspec(dllexport) hkVector4d;

#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4util.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
template hkSimdDouble64 const hkSimdDouble64::getConstant<4>();
template hkVector4d const & hkVector4d::getConstant<29>();
template hkVector4d const & hkVector4d::getConstant<30>();
template hkVector4d const & hkVector4d::getConstant<31>();
template hkSimdDouble64 const hkMatrix3d::getElement<1, 1>() const;
template hkSimdDouble64 const hkMatrix3d::getElement<1, 2>() const;
template hkSimdDouble64 const hkMatrix3d::getElement<2, 2>() const;
template hkSimdDouble64 const hkMatrix3d::getElement<0, 1>() const;
template hkSimdDouble64 const hkMatrix3d::getElement<0, 2>() const;
template hkSimdDouble64 const hkMatrix3d::getElement<0, 0>() const;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::horizontalAdd<3>>;
template struct Emit<unsigned int (hkVector4d::*)() const, &hkVector4d::isOk<3>>;
template void hkVector4UtilImpl<double>::rotatePoints(hkMatrix3d const &, hkVector4d const *, int, hkVector4d *);
