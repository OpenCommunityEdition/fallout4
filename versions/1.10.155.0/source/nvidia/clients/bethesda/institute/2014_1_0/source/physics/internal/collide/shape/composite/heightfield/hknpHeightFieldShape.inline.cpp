// The inline functions and templates of headers that the original's compiler wrote out for hknpHeightFieldShape.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hktrait.h"
#ifdef BETAVERSION
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void hkArrayUtil::construct<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<unsigned int>(unsigned int *, int, unsigned int const &, hkTrait::TraitBool<1>);

#ifdef BETAVERSION
template struct Emit<int (*)(int), &hkMath::countLeadingZeros<int>>;
template struct Emit<int (*)(unsigned int), &hkMath::countLeadingZeros<unsigned int>>;
template int hkIntVector::getComponent<2>() const;
template int hkIntVector::getComponent<0>() const;
template hkVector4f const & hkVector4f::getConstant<42>();
template hkSimdFloat32 const hkVector4f::horizontalMax<4>() const;
template hkSimdFloat32 const hkVector4f::horizontalMin<4>() const;
template void hkIntVector::loadNotAligned<4>(unsigned int const *);
#endif
