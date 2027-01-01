// The inline functions and templates of headers that the original's compiler wrote out for hkcdConvexCellsTree3D.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdConvexCellsTree3D;
class __declspec(dllexport) hkcdConvexCellsCollection;
class __declspec(dllexport) hkInt64Vector4;
class __declspec(dllexport) hkcdPlanarSolid;
class __declspec(dllexport) hkSimdDouble64;

#include <emmintrin.h>
#include <xmmintrin.h>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/math/header/hkmathheaderenums.h"
#include "havok/common/base/math/largeint/hkint64vector4.h"
#include "havok/common/base/math/largeint/hksimdint.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/math/vector/hksimddouble64.h"
#include "havok/common/base/math/vector/hkvector4d.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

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
int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
bool (*phkcdPlanarGeometryPrimitives_sameOrientationPlaneIds)(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>) = &hkcdPlanarGeometryPrimitives::sameOrientationPlaneIds;
unsigned int (*phkMath_max2_unsigned_int_unsigned___int64)(unsigned int, unsigned __int64) = &hkMath::max2<unsigned int, unsigned __int64>;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> * hkMemoryAllocator::_bufAlloc<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>(int &);
template void hkArrayUtil::construct<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkIntVector>(hkIntVector *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> *, int, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template int hkInt64Vector4::getIndexOfMaxComponent<3>() const;
template void hkAlgorithm::quickSort<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template void hkAlgorithm::quickSortRecursive<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *, int, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template int hkAlgorithm::removeDuplicatesFromSortedList<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *__restrict, int);
template int hkAlgorithm::removeDuplicatesFromSortedList<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::eq<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *__restrict, int, hkAlgorithm::eq<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>);
template int hkAlgorithm::removeDuplicatesFromSortedList<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *__restrict, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template void hkVector4d::store<4, (hkMathIoMode)1>(float *) const;
template hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::hkArray(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, int);
template hkArray<hkIntVector, hkContainerHeapAllocator>::hkArray(hkIntVector *, int, int);
template hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::hkArrayBase(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, int);
template hkArrayBase<hkIntVector>::hkArrayBase(hkIntVector *, int, int);
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::hkHandle();
template hkInplaceArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, 512, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, 512, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, 1024, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkIntVector, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkRefPtr<hkcdConvexCellsCollection>::hkRefPtr(hkcdConvexCellsCollection *);
template hkInplaceArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, 512, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, 512, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, 1024, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkIntVector, 128, hkContainerHeapAllocator>::~hkInplaceArray();
template hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>::~hkcdConvexCellsTree();
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::operator delete(void *, unsigned __int64);
template void hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>::operator delete(void *, unsigned __int64);
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> & hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::operator=(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>);
template bool hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::operator==(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const;
template bool hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::operator!=(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>) const;
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::operator[](int);
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::operator[](int) const;
template unsigned int hkAlgorithm::eq<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::operator()(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const &, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const &);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> * hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_expandBy(hkMemoryAllocator &, int);
template hkIntVector * hkArrayBase<hkIntVector>::_expandBy(hkMemoryAllocator &, int);
template hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> const &);
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> const &);
template hkResult hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::_setDataUnchecked(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> *, int, int);
template void hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator &, int);
template hkIntVector * hkArrayBase<hkIntVector>::begin();
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> * hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::expandBy(int);
template hkIntVector * hkArray<hkIntVector, hkContainerHeapAllocator>::expandBy(int);
template hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> & hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
template struct Emit<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> (hkcdConvexCellsCollection::Cell::*)(int) const, &hkcdConvexCellsCollection::Cell::getBoundaryPolygonId>;
template int hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>::getCapacity() const;
template struct Emit<hkcdConvexCellsCollection::Labels (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::getLabel>;
template struct Emit<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> (hkcdConvexCellsCollection::*)() const, &hkcdConvexCellsCollection::getLastCellId>;
template struct Emit<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> (hkcdConvexCellsCollection::*)(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>) const, &hkcdConvexCellsCollection::getPrevCellId>;
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkIntVector>::getSize() const;
template struct Emit<unsigned int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::getUserData>;
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::invalid();
template struct Emit<int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::isEmpty>;
template struct Emit<int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::isSolid>;
template bool hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::isValid() const;
template struct Emit<int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::isVisited>;
template void hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> const &);
template void hkArray<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> const &);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::removeAt(int);
template void hkArrayBase<hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>>::removeAt(int);
template hkResult hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(), &hkcdConvexCellsCollection::Cell::setEmpty>;
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(hkcdConvexCellsCollection::Labels), &hkcdConvexCellsCollection::Cell::setLabel>;
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(bool), &hkcdConvexCellsCollection::Cell::setLeaf>;
template void hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int);
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(), &hkcdConvexCellsCollection::Cell::setSolid>;
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(unsigned int), &hkcdConvexCellsCollection::Cell::setUserData>;
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(bool), &hkcdConvexCellsCollection::Cell::setVisited>;
template unsigned int hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::valueUnchecked() const;
