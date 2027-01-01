// The inline functions and templates of headers that the original's compiler wrote out for hknpDeactivationViewer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpDeactivationViewer;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/common/visualize/shape/hkdisplayaabb.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/visualize/shape/hkdisplaygeometry.h"
#include "havok/source/physics/physics/dynamics/simulation/deactivation/hknpdeactivationmanager.h"

template void hkArrayUtil::construct<hkDisplayAABB>(hkDisplayAABB *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkDisplayAABB>(hkDisplayAABB *, int, hkTrait::TraitBool<0>);
template hkArray<hkDisplayGeometry *, hkContainerTempAllocator>::hkArray();
template hkArray<hkDisplayAABB, hkContainerTempAllocator>::hkArray();
template hkArrayBase<hkDisplayAABB>::hkArrayBase();
template hkArray<hkDisplayGeometry *, hkContainerTempAllocator>::~hkArray();
template hkArray<hkDisplayAABB, hkContainerTempAllocator>::~hkArray();
template hkArrayBase<hkDisplayAABB>::~hkArrayBase();
template hknpDeactivatedIsland *const & hkArrayBase<hknpDeactivatedIsland *>::operator[](int) const;
template void hkArrayBase<hkDisplayAABB>::_clearAndDeallocate(hkMemoryAllocator &);
template hkDisplayGeometry *& hkArrayBase<hkDisplayGeometry *>::_expandOne(hkMemoryAllocator &);
template hkDisplayAABB & hkArrayBase<hkDisplayAABB>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkDisplayGeometry *>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkDisplayAABB>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkDisplayAABB>::clear();
template void hkArray<hkDisplayGeometry *, hkContainerTempAllocator>::clearAndDeallocate();
template void hkArray<hkDisplayAABB, hkContainerTempAllocator>::clearAndDeallocate();
template hkDisplayGeometry *& hkArray<hkDisplayGeometry *, hkContainerTempAllocator>::expandOne();
template hkDisplayAABB & hkArray<hkDisplayAABB, hkContainerTempAllocator>::expandOne();
template int hkArrayBase<hkDisplayAABB>::getCapacity() const;
template hkResult hkArray<hkDisplayGeometry *, hkContainerTempAllocator>::reserve(int);
template hkResult hkArray<hkDisplayAABB, hkContainerTempAllocator>::reserve(int);
