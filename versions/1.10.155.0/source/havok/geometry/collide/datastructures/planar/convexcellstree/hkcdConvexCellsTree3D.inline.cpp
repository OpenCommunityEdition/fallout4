// The inline functions and templates of headers that the original's compiler wrote out for hkcdConvexCellsTree3D.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hkintvector.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> * hkMemoryAllocator::_bufAlloc<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>(int &);
template void hkArrayUtil::construct<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkIntVector>(hkIntVector *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> *, int, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template void hkAlgorithm::quickSortRecursive<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *, int, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template int hkAlgorithm::removeDuplicatesFromSortedList<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *__restrict, int);
template int hkAlgorithm::removeDuplicatesFromSortedList<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::eq<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *__restrict, int, hkAlgorithm::eq<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>);
template int hkAlgorithm::removeDuplicatesFromSortedList<hkIntVector, unsigned int (*)(hkIntVector const &, hkIntVector const &)>(hkIntVector *__restrict, int, unsigned int (*)(hkIntVector const &, hkIntVector const &));
template hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::hkArray(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, int);
template hkArray<hkIntVector, hkContainerHeapAllocator>::hkArray(hkIntVector *, int, int);
template hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::hkArrayBase(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, int);
template hkArrayBase<hkIntVector>::hkArrayBase(hkIntVector *, int, int);
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::hkHandle(int);
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::hkHandle();
template hkInplaceArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, 512, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkInplaceArray<hkIntVector, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkRefPtr<hkcdConvexCellsCollection>::hkRefPtr(hkcdConvexCellsCollection *);
template hkInplaceArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, 512, hkContainerHeapAllocator>::~hkInplaceArray();
template hkInplaceArray<hkIntVector, 128, hkContainerHeapAllocator>::~hkInplaceArray();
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
template hkResult hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::_setDataUnchecked(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> *, int, int);
template void hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkIntVector>::_setSize(hkMemoryAllocator &, int);
template hkIntVector * hkArrayBase<hkIntVector>::begin();
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> * hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::expandBy(int);
template hkIntVector * hkArray<hkIntVector, hkContainerHeapAllocator>::expandBy(int);
template hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> & hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkIntVector>::getSize() const;
template struct Emit<unsigned int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::getUserData>;
template hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::invalid();
template struct Emit<int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::isEmpty>;
template struct Emit<int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::isSolid>;
template bool hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::isValid() const;
template struct Emit<int (hkcdConvexCellsCollection::Cell::*)() const, &hkcdConvexCellsCollection::Cell::isVisited>;
template void hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> const &);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::removeAt(int);
template hkResult hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(), &hkcdConvexCellsCollection::Cell::setEmpty>;
template void hkArray<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int);
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(), &hkcdConvexCellsCollection::Cell::setSolid>;
template struct Emit<void (hkcdConvexCellsCollection::Cell::*)(unsigned int), &hkcdConvexCellsCollection::Cell::setUserData>;
template unsigned int hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>::valueUnchecked() const;
