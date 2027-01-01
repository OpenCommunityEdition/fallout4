// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPredicates.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkIntVector;

#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template struct Emit<void (hkVector4fComparison::*)(const hkVector4fComparison &, const hkVector4fComparison &), &hkVector4fComparison::setSelect<1>>;
template void hkVector4fComparison::setSelect<4>(hkVector4fComparison const &, hkVector4fComparison const &);
template void hkIntVector::setShiftRight32<2>(hkIntVector const &);
