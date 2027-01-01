// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPolygonCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdPlanarGeometryPolygonCollection;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/container/array/hkarray.h"

template int * hkArrayBase<int>::_expandBy(hkMemoryAllocator &, int);
template void hkArrayBase<int>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template int * hkArray<int, hkContainerHeapAllocator>::expandBy(int);
template void hkArray<int, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
