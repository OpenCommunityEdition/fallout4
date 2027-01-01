// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarSolidReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdPlanarSolid;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"

template void hkArrayUtil::destruct<hkcdPlanarSolid::Node>(hkcdPlanarSolid::Node *, int, hkTrait::TraitBool<0>);
template hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdPlanarSolid::Node>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::hkHandle();
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::hkHandle(hkFinishLoadedObjectFlag);
template hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::hkHandle();
template hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkcdPlanarSolid::Node>::~hkArrayBase();
template void hkArrayBase<hkcdPlanarSolid::Node>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdPlanarSolid::Node>::clear();
template void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkcdPlanarSolid::Node>::getCapacity() const;
