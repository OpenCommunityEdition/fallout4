// The inline functions and templates of headers that the original's compiler wrote out for hkGeometryUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkAabb;
#ifdef BETAVERSION
class __declspec(dllexport) hkMatrix4f;
#endif

#include <xmmintrin.h>
#include "havok/common/base/algorithm/collide/1axissweep/hk1axissweep.h"
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/string/hkstring.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/math/vector/hkvector4util.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.h"
#include "havok/common/geometryutilities/misc/hkgeometryutils.local.h"
#include "havok/source/common/base/algorithm/sort/hkradixsort.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#ifdef BETAVERSION
#include "havok/common/base/math/matrix/hkmatrix4f.h"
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
float (*phkMath_fabs)(const float) = &hkMath::fabs;
__m128 (*phkMath_quadAsin)(const __m128 &) = &hkMath::quadAsin;
template hk1AxisSweep::AabbInt * hkMemoryAllocator::_bufAlloc<hk1AxisSweep::AabbInt>(int &);
template hkRadixSort::SortData32 * hkMemoryAllocator::_bufAlloc<hkRadixSort::SortData32>(int &);
template weldVerticesVirtualNs::VertexRef * hkMemoryAllocator::_bufAlloc<weldVerticesVirtualNs::VertexRef>(int &);
template triInfo * hkMemoryAllocator::_bufAlloc<triInfo>(int &);
template void hkArrayUtil::construct<hk1AxisSweep::AabbInt>(hk1AxisSweep::AabbInt *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<weldVerticesVirtualNs::VertexRef>(weldVerticesVirtualNs::VertexRef *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<triInfo>(triInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge *, int, hkGeometryUtils::Node::Edge const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Triangle>(hkGeometryUtils::Node::Triangle *, int, hkGeometryUtils::Node::Triangle const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge *, int, hkGeometryUtils::Node::Edge const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkGeometryUtils::Node>(hkGeometryUtils::Node *, int, hkGeometryUtils::Node const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkGeometryUtils::Node::Triangle>(hkGeometryUtils::Node::Triangle *, int, hkGeometryUtils::Node::Triangle const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hk1AxisSweep::AabbInt>(hk1AxisSweep::AabbInt *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryUtils::Node>(hkGeometryUtils::Node *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkGeometryUtils::Node::Triangle>(hkGeometryUtils::Node::Triangle *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<weldVerticesVirtualNs::VertexRef>(weldVerticesVirtualNs::VertexRef *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<triInfo>(triInfo *, int, hkTrait::TraitBool<0>);
template hkGeometryUtils::Node::Edge const * hkAddByteOffsetConst<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge const *, __int64);
template hkGeometryUtils::Node const * hkAddByteOffsetConst<hkGeometryUtils::Node>(hkGeometryUtils::Node const *, __int64);
template hkGeometryUtils::Node::Triangle const * hkAddByteOffsetConst<hkGeometryUtils::Node::Triangle>(hkGeometryUtils::Node::Triangle const *, __int64);
template void hkAlgorithm::quickSort<weldVerticesVirtualNs::VertexRef>(weldVerticesVirtualNs::VertexRef *, int);
template void hkAlgorithm::quickSort<weldVerticesVirtualNs::VertexRef, hkAlgorithm::less<weldVerticesVirtualNs::VertexRef>>(weldVerticesVirtualNs::VertexRef *, int, hkAlgorithm::less<weldVerticesVirtualNs::VertexRef>);
template void hkAlgorithm::quickSort<triInfo, sortByIndex>(triInfo *, int, sortByIndex);
template void hkAlgorithm::quickSort<triInfo, sortByKey>(triInfo *, int, sortByKey);
template void hkAlgorithm::swap<unsigned int>(unsigned int &, unsigned int &);
template hkArray<hk1AxisSweep::AabbInt, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::hkArray();
template hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::hkArray();
template hkArray<hkRadixSort::SortData32, hkContainerHeapAllocator>::hkArray(int);
template hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator>::hkArray();
template hkArray<weldVerticesVirtualNs::VertexRef, hkContainerHeapAllocator>::hkArray(int);
template hkArray<triInfo, hkContainerTempAllocator>::hkArray(int);
template hkArrayBase<hk1AxisSweep::AabbInt>::hkArrayBase();
template hkArrayBase<hkGeometryUtils::Node::Edge>::hkArrayBase();
template hkArrayBase<hkGeometryUtils::Node>::hkArrayBase();
template hkArrayBase<hkGeometryUtils::Node::Triangle>::hkArrayBase();
template hkArrayBase<weldVerticesVirtualNs::VertexRef>::hkArrayBase();
template hkArrayBase<triInfo>::hkArrayBase();
template hkArray<hk1AxisSweep::AabbInt, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::~hkArray();
template hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator>::~hkArray();
template hkArray<weldVerticesVirtualNs::VertexRef, hkContainerHeapAllocator>::~hkArray();
template hkArray<triInfo, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hk1AxisSweep::AabbInt>::~hkArrayBase();
template hkArrayBase<hkGeometryUtils::Node::Edge>::~hkArrayBase();
template hkArrayBase<hkGeometryUtils::Node>::~hkArrayBase();
template hkArrayBase<hkGeometryUtils::Node::Triangle>::~hkArrayBase();
template hkArrayBase<weldVerticesVirtualNs::VertexRef>::~hkArrayBase();
template hkArrayBase<triInfo>::~hkArrayBase();
template hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator> & hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::operator=(hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator> const &);
template hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator> & hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator>::operator=(hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator> const &);
template hk1AxisSweep::AabbInt & hkArrayBase<hk1AxisSweep::AabbInt>::operator[](int);
template hkGeometryUtils::Node::Edge & hkArrayBase<hkGeometryUtils::Node::Edge>::operator[](int);
template hkGeometryUtils::Node::Edge const & hkArrayBase<hkGeometryUtils::Node::Edge>::operator[](int) const;
template hkGeometryUtils::Node & hkArrayBase<hkGeometryUtils::Node>::operator[](int);
template hkGeometryUtils::Node::Triangle & hkArrayBase<hkGeometryUtils::Node::Triangle>::operator[](int);
template weldVerticesVirtualNs::VertexRef & hkArrayBase<weldVerticesVirtualNs::VertexRef>::operator[](int);
template triInfo & hkArrayBase<triInfo>::operator[](int);
template void hkArrayBase<hk1AxisSweep::AabbInt>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryUtils::Node::Edge>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryUtils::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryUtils::Node::Triangle>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<weldVerticesVirtualNs::VertexRef>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<triInfo>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometryUtils::Node::Edge>::_pushBack(hkMemoryAllocator &, hkGeometryUtils::Node::Edge const &);
template void hkArrayBase<hkGeometryUtils::Node>::_pushBack(hkMemoryAllocator &, hkGeometryUtils::Node const &);
template void hkArrayBase<hkGeometryUtils::Node::Triangle>::_pushBack(hkMemoryAllocator &, hkGeometryUtils::Node::Triangle const &);
template void hkArrayBase<hkGeometry::Triangle>::_pushBack(hkMemoryAllocator &, hkGeometry::Triangle const &);
template hkResult hkArrayBase<hkGeometryUtils::Node::Edge>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkGeometryUtils::Node::Triangle>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hk1AxisSweep::AabbInt>::_setDataUnchecked(hk1AxisSweep::AabbInt *, int, int);
template void hkArrayBase<hkRadixSort::SortData32>::_setDataUnchecked(hkRadixSort::SortData32 *, int, int);
template void hkArrayBase<weldVerticesVirtualNs::VertexRef>::_setDataUnchecked(weldVerticesVirtualNs::VertexRef *, int, int);
template void hkArrayBase<triInfo>::_setDataUnchecked(triInfo *, int, int);
template struct Emit<hkSimdFloat32 (*)(const hkSimdFloat32 &), &hkVector4UtilImpl<float>::aSin>;
template hk1AxisSweep::AabbInt * hkArrayBase<hk1AxisSweep::AabbInt>::begin();
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::begin();
template weldVerticesVirtualNs::VertexRef * hkArrayBase<weldVerticesVirtualNs::VertexRef>::begin();
template triInfo * hkArrayBase<triInfo>::begin();
template void hkArrayBase<hk1AxisSweep::AabbInt>::clear();
template void hkArrayBase<hkGeometryUtils::Node::Edge>::clear();
template void hkArrayBase<hkGeometryUtils::Node>::clear();
template void hkArrayBase<hkGeometryUtils::Node::Triangle>::clear();
template void hkArrayBase<weldVerticesVirtualNs::VertexRef>::clear();
template void hkArrayBase<triInfo>::clear();
template void hkArray<hk1AxisSweep::AabbInt, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<weldVerticesVirtualNs::VertexRef, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<triInfo, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArrayBase<hkGeometryUtils::Node::Edge>::copy(hkGeometryUtils::Node::Edge *, hkGeometryUtils::Node::Edge const *, int);
template void hkArrayBase<hkGeometryUtils::Node::Triangle>::copy(hkGeometryUtils::Node::Triangle *, hkGeometryUtils::Node::Triangle const *, int);
template hkArrayBase<hkGeometryUtils::Node::Edge> & hkArrayBase<hkGeometryUtils::Node::Edge>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkGeometryUtils::Node::Edge> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkGeometryUtils::Node::Triangle> & hkArrayBase<hkGeometryUtils::Node::Triangle>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkGeometryUtils::Node::Triangle> const &, hkTrait::TraitBool<0>);
template hkGeometry::Triangle * hkArrayBase<hkGeometry::Triangle>::expandByUnchecked(int);
template int hkArrayBase<hk1AxisSweep::AabbInt>::getCapacity() const;
template int hkArrayBase<hkGeometryUtils::Node::Edge>::getCapacity() const;
template int hkArrayBase<hkGeometryUtils::Node>::getCapacity() const;
template int hkArrayBase<hkGeometryUtils::Node::Triangle>::getCapacity() const;
template int hkArrayBase<weldVerticesVirtualNs::VertexRef>::getCapacity() const;
template int hkArrayBase<triInfo>::getCapacity() const;
template struct Emit<unsigned int & (hk1AxisSweep::AabbInt::*)(), &hk1AxisSweep::AabbInt::getKey>;
template int hkArrayBase<hkGeometryUtils::Node::Edge>::getSize() const;
template int hkArrayBase<hkGeometryUtils::Node::Triangle>::getSize() const;
template int hkArrayBase<triInfo>::getSize() const;
template void hkArray<hkGeometryUtils::Node::Edge, hkContainerHeapAllocator>::pushBack(hkGeometryUtils::Node::Edge const &);
template void hkArray<hkGeometryUtils::Node, hkContainerTempAllocator>::pushBack(hkGeometryUtils::Node const &);
template void hkArray<hkGeometryUtils::Node::Triangle, hkContainerHeapAllocator>::pushBack(hkGeometryUtils::Node::Triangle const &);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::pushBack(hkGeometry::Triangle const &);
template void hkArrayBase<triInfo>::removeAt(int);
template struct Emit<void (hk1AxisSweep::AabbInt::*)(), &hk1AxisSweep::AabbInt::setEndMarker>;
template void hkArrayBase<hk1AxisSweep::AabbInt>::setSizeUnchecked(int);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::swap(hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> &);
template void hkArray<hkVector4f, hkContainerHeapAllocator>::swap(hkArray<hkVector4f, hkContainerHeapAllocator> &);

#ifdef BETAVERSION
template hkSimdFloat32 const hkSimdFloat32::getConstant<22>();
template hkVector4f & hkArray<hkVector4f, hkContainerTempAllocator>::expandOne();
#endif
