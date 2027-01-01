// The inline functions and templates of headers that the original's compiler wrote out for hkMatrix4d.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkVector4d;
class __declspec(dllexport) hkQTransformd;
class __declspec(dllexport) hkTransformd;
class __declspec(dllexport) hkMatrix4d;

#include "havok/common/base/math/matrix/hkmatrix3d.h"
#include "havok/common/base/math/matrix/hkmatrix4d.h"
#include "havok/common/base/math/matrix/hkmatrix4util.h"
#include "havok/common/base/math/matrix/hktransformd.h"
#include "havok/common/base/math/qtransform/hkqtransformd.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/math/vector/hkvector4dcomparison.h"
#include "havok/common/base/types/hkbasetypes.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int hkVector4dComparison::allAreSet<7>() const;
template unsigned int hkVector4d::allExactlyEqual<3>(hkVector4d const &) const;
template hkVector4d & hkMatrix3d::getColumn<1>();
template hkVector4d const & hkMatrix3d::getColumn<1>() const;
template hkVector4d const & hkTransformd::getColumn<1>() const;
template hkVector4d & hkMatrix3d::getColumn<2>();
template hkVector4d const & hkMatrix3d::getColumn<2>() const;
template hkVector4d const & hkTransformd::getColumn<2>() const;
template hkVector4d & hkMatrix3d::getColumn<0>();
template hkVector4d const & hkMatrix3d::getColumn<0>() const;
template hkVector4d const & hkTransformd::getColumn<0>() const;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::getComponent<1>>;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::getComponent<2>>;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::getComponent<3>>;
template struct Emit<const hkSimdDouble64 (hkVector4d::*)() const, &hkVector4d::getComponent<0>>;
template hkSimdDouble64 const hkSimdDouble64::getConstant<3>();
template hkVector4d const & hkVector4d::getConstant<32>();
template hkSimdDouble64 const hkMatrix4d::getElement<3, 1>() const;
template hkSimdDouble64 const hkMatrix4d::getElement<3, 2>() const;
template hkSimdDouble64 const hkMatrix4d::getElement<3, 3>() const;
template hkSimdDouble64 const hkMatrix4d::getElement<3, 0>() const;
template void hkMatrix4d::getRow<3>(hkVector4d &) const;
template struct Emit<unsigned int (hkVector4d::*)() const, &hkVector4d::isOk<4>>;
template void hkVector4d::load<4>(float const *);
template void hkVector4d::load<4>(double const *);
template struct Emit<void (hkVector4d::*)(const hkSimdDouble64 &), &hkVector4d::setComponent<3>>;
template void hkVector4d::store<4>(float *) const;
template void hkVector4d::store<4>(double *) const;
template struct Emit<void (hkVector4d::*)(), &hkVector4d::zeroComponent<3>>;
template struct Emit<int (*)(int, int), &calcMask>;
template hkResult hkMatrix4UtilImpl<double>::setInverse(hkMatrix4d const &, hkMatrix4d &, hkSimdDouble64 const &);
