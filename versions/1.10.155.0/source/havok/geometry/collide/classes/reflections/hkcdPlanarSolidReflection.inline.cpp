// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarSolidReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdPlanarSolid;

#include <new>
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

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkcdPlanarSolid::Node(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkcdPlanarSolid::NodeStorage(a0); }
void EmitCall3(hkcdPlanarSolid::NodeStorage *p) { p->hkcdPlanarSolid::NodeStorage::~NodeStorage(); }
#pragma inline_depth()
