// The inline functions and templates of headers that the original's compiler wrote out for hkGeometry.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkMatrix4f;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hkmatrix4f.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkGeometry::Triangle * hkMemoryAllocator::_bufAlloc<hkGeometry::Triangle>(int &);
template void hkMemoryAllocator::_bufFree<hkGeometry::Triangle>(void *, int);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::append<hkGeometry::Triangle>(hkArrayBase<hkGeometry::Triangle> const &);
template void hkArrayUtil::constructWithArray<hkGeometry::Triangle>(hkGeometry::Triangle *, int, hkGeometry::Triangle const *, hkTrait::TraitBool<1>);
template hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkVector4f, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkGeometry::Triangle>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkVector4f>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> & hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::operator=(hkArray<hkGeometry::Triangle, hkContainerHeapAllocator> const &);
template void hkArrayBase<hkGeometry::Triangle>::_append(hkMemoryAllocator &, hkGeometry::Triangle const *, int);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::append(hkGeometry::Triangle const *, int);
template hkGeometry::Triangle const * hkArrayBase<hkGeometry::Triangle>::begin() const;
template void hkArrayBase<hkGeometry::Triangle>::copy(hkGeometry::Triangle *, hkGeometry::Triangle const *, int);
template hkArrayBase<hkGeometry::Triangle> & hkArrayBase<hkGeometry::Triangle>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkGeometry::Triangle> const &, hkTrait::TraitBool<1>);
