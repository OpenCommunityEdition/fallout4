// The inline functions and templates of headers that the original's compiler wrote out for hkcdGsk.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"
#ifdef BETAVERSION
#include "external/depot/clients/bethesda/2014_1_0/source/geometry/internal/algorithms/gsk/hkcdgsk.local.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template unsigned int hkVector4f::allLess<3>(hkVector4f const &) const;
template void hkArrayUtil::destruct<hkcdVertex>(hkcdVertex *, int, hkTrait::TraitBool<1>);
template hkVector4f const & hkVector4f::getConstant<33>();
template int hkVector4f::getIndexOfMaxComponent<3>() const;
template hkSimdFloat32 const hkVector4f::horizontalAdd<3>() const;
template void hkVector4fComparison::set<7>();

#ifdef BETAVERSION
template hkArray<hkcdVertex, hkContainerHeapAllocator>::hkArray();
template hkLocalArray<hkcdVertex>::hkLocalArray(int);
template hkArray<hkcdVertex, hkContainerHeapAllocator>::~hkArray();
template hkLocalArray<hkcdVertex>::~hkLocalArray();
template void hkcdGskBase::RayCastShapeInterface<hkcdGsk_Vector4Shape>::operator delete(void *, unsigned __int64);
template int hkPadSpu<int>::operator++(int);
template int hkPadSpu<int>::operator--(int);
template void hkPadSpu<int>::operator+=(int);
template void hkPadSpu<int>::operator-=(int);
template void hkArray<hkcdVertex, hkContainerHeapAllocator>::clearAndDeallocate();
template struct Emit<void (*)(const hkVector4f &, const hkVector4f &, const hkVector4f &, const hkVector4f &, hkVector4f &), &hkVector4UtilImpl<float>::dot3_1vs3>;
template hkBool hkLocalArray<hkcdVertex>::wasReallocated() const;
#endif
