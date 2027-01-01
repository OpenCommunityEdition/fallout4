// The inline functions and templates of headers that the original's compiler wrote out for hkcdVertexGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdVertexGeometry;
class __declspec(dllexport) hkIntVector;
struct __declspec(dllexport) hkcdIntAabb;

#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalbuffer.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/intaabb/hkcdintaabb.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.local.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128d (*phkMath_twoFabs)(const __m128d &) = &hkMath::twoFabs;
int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
void (*phkSimdInt128Impl_shlHelper_64_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<64, 1>;
void (*phkSimdInt128Impl_shlHelper_32_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<32, 1>;
void (*phkSimdInt128Impl_shlHelper_16_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<16, 1>;
void (*phkSimdInt128Impl_shlHelper_8_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<8, 1>;
void (*phkSimdInt128Impl_shlHelper_4_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<4, 1>;
void (*phkSimdInt128Impl_shlHelper_2_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<2, 1>;
void (*phkSimdInt128Impl_shlHelper_1_0)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shlHelper<1, 0>;
void (*phkSimdInt128Impl_shrHelper_64_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<64, 1>;
void (*phkSimdInt128Impl_shrHelper_32_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<32, 1>;
void (*phkSimdInt128Impl_shrHelper_16_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<16, 1>;
void (*phkSimdInt128Impl_shrHelper_8_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<8, 1>;
void (*phkSimdInt128Impl_shrHelper_4_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<4, 1>;
void (*phkSimdInt128Impl_shrHelper_2_1)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<2, 1>;
void (*phkSimdInt128Impl_shrHelper_1_0)(hkSimdInt<128> &, hkIntVector &, hkIntVector &) = &hkSimdInt128Impl::shrHelper<1, 0>;
__int64 (*phkMath_abs___int64)(__int64) = &hkMath::abs<__int64>;
unsigned int (*phkMath_max2_unsigned_int_unsigned___int64)(unsigned int, unsigned __int64) = &hkMath::max2<unsigned int, unsigned __int64>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template void hkArrayUtil::construct<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdVertexGeometry::Edge>(hkcdVertexGeometry::Edge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdVertexGeometry::Line>(hkcdVertexGeometry::Line *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdVertexGeometry::Vertex>(hkcdVertexGeometry::Vertex *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkcdVertexGeometryImpl::VertexLinePair>(hkcdVertexGeometryImpl::VertexLinePair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> *, int, hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> *, int, hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkcdVertexGeometry::Edge>(hkcdVertexGeometry::Edge *, int, hkcdVertexGeometry::Edge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkcdVertexGeometry::Line>(hkcdVertexGeometry::Line *, int, hkcdVertexGeometry::Line const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkcdIntAabb>(hkcdIntAabb *, int, hkcdIntAabb const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdVertexGeometry::Edge>(hkcdVertexGeometry::Edge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdVertexGeometry::Line>(hkcdVertexGeometry::Line *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdVertexGeometry::Vertex>(hkcdVertexGeometry::Vertex *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdVertexGeometryImpl::VertexLinePair>(hkcdVertexGeometryImpl::VertexLinePair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkKeyPair>(hkKeyPair *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdIntAabb>(hkcdIntAabb *, int, hkTrait::TraitBool<0>);
template int hkcdVertexGeometry::getEdgeVertex<1>(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>) const;
template int hkcdVertexGeometry::getEdgeVertex<0>(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>) const;
template hkcdVertexGeometry::Edge const * hkAddByteOffsetConst<hkcdVertexGeometry::Edge>(hkcdVertexGeometry::Edge const *, __int64);
template hkcdVertexGeometry::Line const * hkAddByteOffsetConst<hkcdVertexGeometry::Line>(hkcdVertexGeometry::Line const *, __int64);
template hkcdIntAabb const * hkAddByteOffsetConst<hkcdIntAabb>(hkcdIntAabb const *, __int64);
template hkcdVertexGeometryImpl::VertexPlanePair * hkAllocateStack<hkcdVertexGeometryImpl::VertexPlanePair>(int, char const *);
template void hkDeallocateStack<hkcdVertexGeometryImpl::VertexPlanePair>(hkcdVertexGeometryImpl::VertexPlanePair *, int);
template void hkAlgorithm::quickSort<hkcdVertexGeometry::Edge, unsigned int (*)(hkcdVertexGeometry::Edge const &, hkcdVertexGeometry::Edge const &)>(hkcdVertexGeometry::Edge *, int, unsigned int (*)(hkcdVertexGeometry::Edge const &, hkcdVertexGeometry::Edge const &));
template void hkAlgorithm::quickSort<hkcdVertexGeometry::Line, unsigned int (*)(hkcdVertexGeometry::Line const &, hkcdVertexGeometry::Line const &)>(hkcdVertexGeometry::Line *, int, unsigned int (*)(hkcdVertexGeometry::Line const &, hkcdVertexGeometry::Line const &));
template void hkAlgorithm::quickSort<hkcdVertexGeometry::Vertex, unsigned int (*)(hkcdVertexGeometry::Vertex const &, hkcdVertexGeometry::Vertex const &)>(hkcdVertexGeometry::Vertex *, int, unsigned int (*)(hkcdVertexGeometry::Vertex const &, hkcdVertexGeometry::Vertex const &));
template void hkAlgorithm::quickSort<hkcdVertexGeometryImpl::VertexLinePair, bool (*)(hkcdVertexGeometryImpl::VertexLinePair const &, hkcdVertexGeometryImpl::VertexLinePair const &)>(hkcdVertexGeometryImpl::VertexLinePair *, int, bool (*)(hkcdVertexGeometryImpl::VertexLinePair const &, hkcdVertexGeometryImpl::VertexLinePair const &));
template void hkAlgorithm::quickSortRecursive<hkcdVertexGeometry::Edge, unsigned int (*)(hkcdVertexGeometry::Edge const &, hkcdVertexGeometry::Edge const &)>(hkcdVertexGeometry::Edge *, int, int, unsigned int (*)(hkcdVertexGeometry::Edge const &, hkcdVertexGeometry::Edge const &));
template void hkAlgorithm::quickSortRecursive<hkcdVertexGeometry::Line, unsigned int (*)(hkcdVertexGeometry::Line const &, hkcdVertexGeometry::Line const &)>(hkcdVertexGeometry::Line *, int, int, unsigned int (*)(hkcdVertexGeometry::Line const &, hkcdVertexGeometry::Line const &));
template void hkAlgorithm::quickSortRecursive<hkcdVertexGeometry::Vertex, unsigned int (*)(hkcdVertexGeometry::Vertex const &, hkcdVertexGeometry::Vertex const &)>(hkcdVertexGeometry::Vertex *, int, int, unsigned int (*)(hkcdVertexGeometry::Vertex const &, hkcdVertexGeometry::Vertex const &));
template void hkAlgorithm::quickSortRecursive<hkcdVertexGeometryImpl::VertexLinePair, bool (*)(hkcdVertexGeometryImpl::VertexLinePair const &, hkcdVertexGeometryImpl::VertexLinePair const &)>(hkcdVertexGeometryImpl::VertexLinePair *, int, int, bool (*)(hkcdVertexGeometryImpl::VertexLinePair const &, hkcdVertexGeometryImpl::VertexLinePair const &));
template int hkAlgorithm::removeDuplicatesFromSortedList<hkcdVertexGeometryImpl::VertexLinePair, bool (*)(hkcdVertexGeometryImpl::VertexLinePair const &, hkcdVertexGeometryImpl::VertexLinePair const &)>(hkcdVertexGeometryImpl::VertexLinePair *__restrict, int, bool (*)(hkcdVertexGeometryImpl::VertexLinePair const &, hkcdVertexGeometryImpl::VertexLinePair const &));
template struct Emit<void (hkIntVector::*)(const hkIntVector &), &hkIntVector::setNegS32<4>>;
template struct Emit<void (hkIntVector::*)(const hkIntVector &, const hkIntVector &), &hkIntVector::setSelect<1>>;
template struct Emit<void (hkIntVector::*)(const hkIntVector &), &hkIntVector::setSortS32<2, 0>>;
template hkArray<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdVertexGeometryImpl::VertexLinePair, hkContainerHeapAllocator>::hkArray();
template hkArray<hkKeyPair, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdIntAabb, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hkcdVertexGeometry::Edge>::hkArrayBase();
template hkArrayBase<hkcdVertexGeometry::Line>::hkArrayBase();
template hkArrayBase<hkcdVertexGeometry::Vertex>::hkArrayBase();
template hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::hkArrayBase();
template hkArrayBase<hkKeyPair>::hkArrayBase();
template hkArrayBase<hkcdIntAabb>::hkArrayBase();
template hkFixedArray<hkcdVertexGeometryImpl::VertexPlanePair>::hkFixedArray();
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::hkHandle();
template hkLocalBuffer<hkcdVertexGeometryImpl::VertexPlanePair>::hkLocalBuffer(int, char const *);
template hkPadSpu<hkcdVertexGeometryImpl::VertexPlanePair *>::hkPadSpu();
template hkArray<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdVertexGeometryImpl::VertexLinePair, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkKeyPair, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdIntAabb, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkcdVertexGeometry::Edge>::~hkArrayBase();
template hkArrayBase<hkcdVertexGeometry::Line>::~hkArrayBase();
template hkArrayBase<hkcdVertexGeometry::Vertex>::~hkArrayBase();
template hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::~hkArrayBase();
template hkArrayBase<hkKeyPair>::~hkArrayBase();
template hkArrayBase<hkcdIntAabb>::~hkArrayBase();
template hkLocalBuffer<hkcdVertexGeometryImpl::VertexPlanePair>::~hkLocalBuffer();
template hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> & hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::operator=(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>);
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> & hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>::operator=(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>);
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant> & hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::operator=(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>);
template void hkPadSpu<hkcdVertexGeometryImpl::VertexPlanePair *>::operator=(hkcdVertexGeometryImpl::VertexPlanePair *);
template bool hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::operator==(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>) const;
template bool hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::operator!=(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>) const;
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::operator[](int);
template hkcdVertexGeometry::Edge & hkArrayBase<hkcdVertexGeometry::Edge>::operator[](int);
template hkcdVertexGeometry::Edge const & hkArrayBase<hkcdVertexGeometry::Edge>::operator[](int) const;
template hkcdVertexGeometry::Line & hkArrayBase<hkcdVertexGeometry::Line>::operator[](int);
template hkcdVertexGeometry::Line const & hkArrayBase<hkcdVertexGeometry::Line>::operator[](int) const;
template hkcdVertexGeometry::Vertex & hkArrayBase<hkcdVertexGeometry::Vertex>::operator[](int);
template hkcdVertexGeometry::Vertex const & hkArrayBase<hkcdVertexGeometry::Vertex>::operator[](int) const;
template hkcdVertexGeometryImpl::VertexLinePair & hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::operator[](int);
template hkKeyPair & hkArrayBase<hkKeyPair>::operator[](int);
template hkcdIntAabb const & hkArrayBase<hkcdIntAabb>::operator[](int) const;
template hkcdVertexGeometryImpl::VertexPlanePair & hkFixedArray<hkcdVertexGeometryImpl::VertexPlanePair>::operator[](int);
template struct EmitConversion<hkPadSpu<hkcdVertexGeometryImpl::VertexPlanePair *>, hkcdVertexGeometryImpl::VertexPlanePair *>;
template bool hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::operator<(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>) const;
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdVertexGeometry::Edge>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdVertexGeometry::Line>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdVertexGeometry::Vertex>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkKeyPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdIntAabb>::_clearAndDeallocate(hkMemoryAllocator &);
template hkcdVertexGeometry::Edge * hkArrayBase<hkcdVertexGeometry::Edge>::_expandBy(hkMemoryAllocator &, int);
template hkcdVertexGeometry::Line * hkArrayBase<hkcdVertexGeometry::Line>::_expandBy(hkMemoryAllocator &, int);
template hkcdVertexGeometry::Vertex * hkArrayBase<hkcdVertexGeometry::Vertex>::_expandBy(hkMemoryAllocator &, int);
template hkcdVertexGeometryImpl::VertexLinePair * hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::_expandBy(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> const &);
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> const &);
template void hkArrayBase<hkcdVertexGeometry::Edge>::_pushBack(hkMemoryAllocator &, hkcdVertexGeometry::Edge const &);
template void hkArrayBase<hkcdVertexGeometry::Line>::_pushBack(hkMemoryAllocator &, hkcdVertexGeometry::Line const &);
template void hkArrayBase<hkcdIntAabb>::_pushBack(hkMemoryAllocator &, hkcdIntAabb const &);
template hkResult hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdVertexGeometry::Edge>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdVertexGeometry::Line>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdVertexGeometry::Vertex>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdVertexGeometry::Edge>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdVertexGeometry::Line>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdVertexGeometry::Vertex>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::_setSize(hkMemoryAllocator &, int);
template struct Emit<hkIntVector & (hkcdVertexGeometry::Vertex::*)(), &hkcdVertexGeometry::Vertex::accessPlanes>;
template struct Emit<hkcdVertexGeometry::VPolygon & (hkcdVertexGeometry::VPolygonCollection::*)(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>), &hkcdVertexGeometry::VPolygonCollection::accessPolygon>;
template struct Emit<hkIntVector & (hkcdVertexGeometry::Vertex::*)(), &hkcdVertexGeometry::Vertex::accessPosition>;
template struct Emit<hkIntVector & (hkcdVertexGeometry::Edge::*)(), &hkcdVertexGeometry::Edge::accessVertices>;
template hkcdVertexGeometry::Edge * hkArrayBase<hkcdVertexGeometry::Edge>::begin();
template hkcdVertexGeometry::Line * hkArrayBase<hkcdVertexGeometry::Line>::begin();
template hkcdVertexGeometry::Vertex * hkArrayBase<hkcdVertexGeometry::Vertex>::begin();
template hkcdVertexGeometryImpl::VertexLinePair * hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::begin();
template hkcdVertexGeometryImpl::VertexPlanePair * hkFixedArray<hkcdVertexGeometryImpl::VertexPlanePair>::begin();
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::clear();
template void hkArrayBase<hkcdVertexGeometry::Edge>::clear();
template void hkArrayBase<hkcdVertexGeometry::Line>::clear();
template void hkArrayBase<hkcdVertexGeometry::Vertex>::clear();
template void hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::clear();
template void hkArrayBase<hkKeyPair>::clear();
template void hkArrayBase<hkcdIntAabb>::clear();
template void hkArray<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdVertexGeometryImpl::VertexLinePair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkKeyPair, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdIntAabb, hkContainerHeapAllocator>::clearAndDeallocate();
template hkcdVertexGeometry::Edge * hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::expandBy(int);
template hkcdVertexGeometry::Line * hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::expandBy(int);
template hkcdVertexGeometry::Vertex * hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::expandBy(int);
template hkcdVertexGeometryImpl::VertexLinePair * hkArray<hkcdVertexGeometryImpl::VertexLinePair, hkContainerHeapAllocator>::expandBy(int);
template struct Emit<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> (hkcdVertexGeometry::VPolygon::*)(int) const, &hkcdVertexGeometry::VPolygon::getBoundaryEdgeId>;
template int hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkcdVertexGeometry::Edge>::getCapacity() const;
template int hkArrayBase<hkcdVertexGeometry::Line>::getCapacity() const;
template int hkArrayBase<hkcdVertexGeometry::Vertex>::getCapacity() const;
template int hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::getCapacity() const;
template int hkArrayBase<hkcdIntAabb>::getCapacity() const;
template struct Emit<int (hkcdVertexGeometry::Edge::*)() const, &hkcdVertexGeometry::Edge::getEndVertex>;
template struct Emit<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant> (hkcdVertexGeometry::Edge::*)() const, &hkcdVertexGeometry::Edge::getLineId>;
template struct Emit<unsigned int (hkcdVertexGeometry::VPolygon::*)() const, &hkcdVertexGeometry::VPolygon::getMaterialId>;
template struct Emit<int (hkcdVertexGeometry::VPolygonCollection::*)(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const, &hkcdVertexGeometry::VPolygonCollection::getNumBoundaryEdges>;
template struct Emit<const hkIntVector & (hkcdVertexGeometry::Line::*)() const, &hkcdVertexGeometry::Line::getPlanes>;
template struct Emit<const hkIntVector & (hkcdVertexGeometry::Vertex::*)() const, &hkcdVertexGeometry::Vertex::getPlanes>;
template struct Emit<const hkcdVertexGeometry::VPolygon & (hkcdVertexGeometry::VPolygonCollection::*)(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>) const, &hkcdVertexGeometry::VPolygonCollection::getPolygon>;
template struct Emit<const hkIntVector & (hkcdVertexGeometry::Vertex::*)() const, &hkcdVertexGeometry::Vertex::getPosition>;
template int hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkcdVertexGeometry::Edge>::getSize() const;
template int hkArrayBase<hkcdVertexGeometry::Line>::getSize() const;
template int hkArrayBase<hkcdVertexGeometry::Vertex>::getSize() const;
template int hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::getSize() const;
template int hkArrayBase<hkKeyPair>::getSize() const;
template int hkArrayBase<hkcdIntAabb>::getSize() const;
template struct Emit<int (hkcdVertexGeometry::Edge::*)() const, &hkcdVertexGeometry::Edge::getStartVertex>;
template struct Emit<unsigned int (hkcdVertexGeometry::VPolygon::*)() const, &hkcdVertexGeometry::VPolygon::getUserData>;
template struct Emit<int (hkcdVertexGeometry::Edge::*)(int) const, &hkcdVertexGeometry::Edge::getVertex>;
template struct Emit<const hkIntVector & (hkcdVertexGeometry::Edge::*)() const, &hkcdVertexGeometry::Edge::getVertices>;
template struct Emit<const hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator> & (hkcdVertexGeometry::*)() const, &hkcdVertexGeometry::getVertices>;
template hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant> hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::invalid();
template bool hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::isValid() const;
template void hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> const &);
template void hkArray<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant> const &);
template void hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::pushBack(hkcdVertexGeometry::Edge const &);
template void hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::pushBack(hkcdVertexGeometry::Line const &);
template void hkArray<hkcdIntAabb, hkContainerHeapAllocator>::pushBack(hkcdIntAabb const &);
template void hkArrayBase<hkcdVertexGeometryImpl::VertexLinePair>::removeAt(int);
template hkResult hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hkcdVertexGeometry::Line::*)(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>), &hkcdVertexGeometry::Line::setId>;
template struct Emit<void (hkcdVertexGeometry::Edge::*)(hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>), &hkcdVertexGeometry::Edge::setLineId>;
template struct Emit<void (hkcdVertexGeometry::VPolygon::*)(int), &hkcdVertexGeometry::VPolygon::setMaterialId>;
template void hkArray<hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdVertexGeometryImpl::VertexLinePair, hkContainerHeapAllocator>::setSize(int);
template struct Emit<void (hkcdVertexGeometry::VPolygon::*)(unsigned int), &hkcdVertexGeometry::VPolygon::setUserData>;
template void hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator>::swap(hkArray<hkcdVertexGeometry::Edge, hkContainerHeapAllocator> &);
template void hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator>::swap(hkArray<hkcdVertexGeometry::Line, hkContainerHeapAllocator> &);
template void hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator>::swap(hkArray<hkcdVertexGeometry::Vertex, hkContainerHeapAllocator> &);
template hkcdVertexGeometryImpl::VertexPlanePair * hkPadSpu<hkcdVertexGeometryImpl::VertexPlanePair *>::val() const;
template unsigned int hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>::valueUnchecked() const;
template unsigned int hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::EdgeIdDiscriminant>::valueUnchecked() const;
template unsigned int hkHandle<unsigned int, 4294967295, hkcdVertexGeometry::LineIdDiscriminant>::valueUnchecked() const;
