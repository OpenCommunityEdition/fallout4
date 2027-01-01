// The inline functions and templates of headers that the original's compiler wrote out for hkPlaneEquationUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/internal/convexhull/hkplaneequationutil.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void hkArrayUtil::constructWithCopy<hkPlaneEquationUtil::IntersectionPoint>(hkPlaneEquationUtil::IntersectionPoint *, int, hkPlaneEquationUtil::IntersectionPoint const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkPlaneEquationUtil::VisitedEdge>(hkPlaneEquationUtil::VisitedEdge *, int, hkPlaneEquationUtil::VisitedEdge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkPlaneEquationUtil::IntersectionPoint>(hkPlaneEquationUtil::IntersectionPoint *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, hkTrait::TraitBool<0>);
template hkPlaneEquationUtil::IntersectionPoint const * hkAddByteOffsetConst<hkPlaneEquationUtil::IntersectionPoint>(hkPlaneEquationUtil::IntersectionPoint const *, __int64);
template hkPlaneEquationUtil::VisitedEdge const * hkAddByteOffsetConst<hkPlaneEquationUtil::VisitedEdge>(hkPlaneEquationUtil::VisitedEdge const *, __int64);
template hkPlaneEquationUtil::hkpPlaneEqnIndexPair const * hkAddByteOffsetConst<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>(hkPlaneEquationUtil::hkpPlaneEqnIndexPair const *, __int64);
template hkArray<hkPlaneEquationUtil::IntersectionPoint, hkContainerHeapAllocator>::hkArray();
template hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair, hkContainerHeapAllocator>::hkArray(hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, int);
template hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::hkArrayBase();
template hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::hkArrayBase(hkPlaneEquationUtil::hkpPlaneEqnIndexPair *, int, int);
template hkInplaceArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkArray<hkPlaneEquationUtil::IntersectionPoint, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::~hkArrayBase();
template hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::~hkArrayBase();
template hkInplaceArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair, 32, hkContainerHeapAllocator>::~hkInplaceArray();
template struct Emit<hkBool (hkPlaneEquationUtil::VisitedEdge::*)(const hkPlaneEquationUtil::VisitedEdge &), &hkPlaneEquationUtil::VisitedEdge::operator==>;
template struct Emit<hkBool (hkPlaneEquationUtil::hkpPlaneEqnIndexPair::*)(const hkPlaneEquationUtil::hkpPlaneEqnIndexPair &), &hkPlaneEquationUtil::hkpPlaneEqnIndexPair::operator==>;
template hkPlaneEquationUtil::IntersectionPoint & hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::operator[](int);
template void hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::_pushBack(hkMemoryAllocator &, hkPlaneEquationUtil::IntersectionPoint const &);
template void hkArrayBase<hkPlaneEquationUtil::VisitedEdge>::_pushBack(hkMemoryAllocator &, hkPlaneEquationUtil::VisitedEdge const &);
template void hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::_pushBack(hkMemoryAllocator &, hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &);
template void hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::clear();
template void hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::clear();
template void hkArray<hkPlaneEquationUtil::IntersectionPoint, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::getCapacity() const;
template int hkArrayBase<hkPlaneEquationUtil::VisitedEdge>::getCapacity() const;
template int hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::getCapacity() const;
template int hkArrayBase<hkPlaneEquationUtil::IntersectionPoint>::getSize() const;
template int hkArrayBase<hkPlaneEquationUtil::VisitedEdge>::indexOf(hkPlaneEquationUtil::VisitedEdge const &, int, int) const;
template int hkArrayBase<hkPlaneEquationUtil::hkpPlaneEqnIndexPair>::indexOf(hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &, int, int) const;
template void hkArray<hkPlaneEquationUtil::IntersectionPoint, hkContainerHeapAllocator>::pushBack(hkPlaneEquationUtil::IntersectionPoint const &);
template void hkArray<hkPlaneEquationUtil::VisitedEdge, hkContainerHeapAllocator>::pushBack(hkPlaneEquationUtil::VisitedEdge const &);
template void hkArray<hkPlaneEquationUtil::hkpPlaneEqnIndexPair, hkContainerHeapAllocator>::pushBack(hkPlaneEquationUtil::hkpPlaneEqnIndexPair const &);
template struct Emit<void (hkPlaneEquationUtil::IntersectionPoint::*)(), &hkPlaneEquationUtil::IntersectionPoint::sort>;
