// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.local.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include "havok/common/base/math/vector/hksimdfloat32.h"
#endif

template hkRadixSort::SortData32 * hkMemoryAllocator::_bufAlloc<hkRadixSort::SortData32>(int &);
template weldVerticesVirtualNs::VertexRef * hkMemoryAllocator::_bufAlloc<weldVerticesVirtualNs::VertexRef>(int &);
template triInfo * hkMemoryAllocator::_bufAlloc<triInfo>(int &);
template void hkArrayUtil::construct<weldVerticesVirtualNs::VertexRef>(weldVerticesVirtualNs::VertexRef *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<triInfo>(triInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<weldVerticesVirtualNs::VertexRef>(weldVerticesVirtualNs::VertexRef *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<triInfo>(triInfo *, int, hkTrait::TraitBool<0>);
template void hkAlgorithm::quickSort<weldVerticesVirtualNs::VertexRef>(weldVerticesVirtualNs::VertexRef *, int);
template void hkAlgorithm::quickSort<weldVerticesVirtualNs::VertexRef, hkAlgorithm::less<weldVerticesVirtualNs::VertexRef>>(weldVerticesVirtualNs::VertexRef *, int, hkAlgorithm::less<weldVerticesVirtualNs::VertexRef>);
template void hkAlgorithm::quickSort<triInfo, sortByIndex>(triInfo *, int, sortByIndex);
template void hkAlgorithm::quickSort<triInfo, sortByKey>(triInfo *, int, sortByKey);
template void hkAlgorithm::swap<unsigned int>(unsigned int &, unsigned int &);
template hkArray<hkRadixSort::SortData32, hkContainerHeapAllocator>::hkArray(int);
template hkArray<weldVerticesVirtualNs::VertexRef, hkContainerHeapAllocator>::hkArray(int);
template hkArray<triInfo, hkContainerTempAllocator>::hkArray(int);
template hkArrayBase<weldVerticesVirtualNs::VertexRef>::hkArrayBase();
template hkArrayBase<triInfo>::hkArrayBase();
template hkArray<weldVerticesVirtualNs::VertexRef, hkContainerHeapAllocator>::~hkArray();
template hkArray<triInfo, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<weldVerticesVirtualNs::VertexRef>::~hkArrayBase();
template hkArrayBase<triInfo>::~hkArrayBase();
template weldVerticesVirtualNs::VertexRef & hkArrayBase<weldVerticesVirtualNs::VertexRef>::operator[](int);
template triInfo & hkArrayBase<triInfo>::operator[](int);
template void hkArrayBase<weldVerticesVirtualNs::VertexRef>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<triInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator &, hkGeometry::Triangle const &);
template void hkArrayBase<hkRadixSort::SortData32>::_setDataUnchecked(hkRadixSort::SortData32 *, int, int);
template void hkArrayBase<weldVerticesVirtualNs::VertexRef>::_setDataUnchecked(weldVerticesVirtualNs::VertexRef *, int, int);
template void hkArrayBase<triInfo>::_setDataUnchecked(triInfo *, int, int);
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::begin();
template weldVerticesVirtualNs::VertexRef * hkArrayBase<weldVerticesVirtualNs::VertexRef>::begin();
template triInfo * hkArrayBase<triInfo>::begin();
template void hkArrayBase<weldVerticesVirtualNs::VertexRef>::clear();
template void hkArrayBase<triInfo>::clear();
template void hkArray<weldVerticesVirtualNs::VertexRef, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<triInfo, hkContainerTempAllocator>::clearAndDeallocate();
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::expandByUnchecked(int);
template int hkArrayBase<weldVerticesVirtualNs::VertexRef>::getCapacity() const;
template int hkArrayBase<triInfo>::getCapacity() const;
template int hkArrayBase<triInfo>::getSize() const;
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::pushBack(hkGeometry::Triangle const &);
template void hkArrayBase<triInfo>::removeAt(int);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::swap(hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> &);

#ifdef BETAVERSION
template hkSimdFloat32 const hkSimdFloat32::getConstant<22>();
#endif
