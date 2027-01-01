// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryPolygonCollection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdPlanarGeometryPolygonCollection;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/source/common/base/container/array/hkarray.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template int * hkArrayBase<int>::_expandBy(hkMemoryAllocator &, int);
template void hkArrayBase<int>::_optimizeCapacity(hkMemoryAllocator &, int, unsigned int);
template int * hkArray<int, hkContainerHeapAllocator>::expandBy(int);
template struct Emit<unsigned int (hkcdPlanarGeometryPolygonCollection::Polygon::*)() const, &hkcdPlanarGeometryPolygonCollection::Polygon::getNegCellId>;
template struct Emit<unsigned int (hkcdPlanarGeometryPolygonCollection::Polygon::*)() const, &hkcdPlanarGeometryPolygonCollection::Polygon::getPosCellId>;
template void hkArray<int, hkContainerHeapAllocator>::optimizeCapacity(int, unsigned int);
template struct Emit<void (hkcdPlanarGeometryPolygonCollection::Polygon::*)(unsigned int), &hkcdPlanarGeometryPolygonCollection::Polygon::setNegCellId>;
template struct Emit<void (hkcdPlanarGeometryPolygonCollection::Polygon::*)(unsigned int), &hkcdPlanarGeometryPolygonCollection::Polygon::setPosCellId>;
