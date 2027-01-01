// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryBooleanUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.local.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::construct<hkcdBspBooleanImpl::StackEntry>(hkcdBspBooleanImpl::StackEntry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdBspBooleanImpl::StackEntry>(hkcdBspBooleanImpl::StackEntry *, int, hkTrait::TraitBool<0>);
template void hkMemUtil::memCpyOneAligned<24, 4>(void *, void const *);
template void hkAlgorithm::swap<bool>(bool &, bool &);
template hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>();
template hkArrayBase<hkcdBspBooleanImpl::StackEntry>::hkArrayBase<hkcdBspBooleanImpl::StackEntry>();
template hkRefPtr<hkcdPlanarCsgOperand const>::hkRefPtr(hkcdPlanarCsgOperand const *);
template hkRefPtr<hkcdPlanarCsgOperand>::hkRefPtr(hkcdPlanarCsgOperand *);
template hkRefPtr<hkcdPlanarCsgOperand>::hkRefPtr<hkcdPlanarCsgOperand>();
template hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::~hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>();
template hkArrayBase<hkcdBspBooleanImpl::StackEntry>::~hkArrayBase<hkcdBspBooleanImpl::StackEntry>();
template hkRefPtr<hkcdPlanarCsgOperand const>::~hkRefPtr<hkcdPlanarCsgOperand const>();
template hkRefPtr<hkcdPlanarCsgOperand>::~hkRefPtr<hkcdPlanarCsgOperand>();
template void hkRefPtr<hkcdPlanarCsgOperand const>::operator=(hkcdPlanarCsgOperand const *);
template void hkRefPtr<hkcdConvexCellsTree3D>::operator=(hkRefPtr<hkcdConvexCellsTree3D> const &);
template void hkRefPtr<hkcdPlanarCsgOperand>::operator=(hkRefPtr<hkcdPlanarCsgOperand> const &);
template void hkRefPtr<hkcdPlanarCsgOperand>::operator=(hkcdPlanarCsgOperand *);
template void hkRefPtr<hkcdPlanarSolid>::operator=(hkRefPtr<hkcdPlanarSolid> const &);
template hkcdBspBooleanImpl::StackEntry & hkArrayBase<hkcdBspBooleanImpl::StackEntry>::operator[](int);
template hkcdPlanarCsgOperand * hkRefPtr<hkcdPlanarCsgOperand>::operator->() const;
template void hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_clearAndDeallocate(hkMemoryAllocator &);
template hkcdBspBooleanImpl::StackEntry * hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_expandBy(hkMemoryAllocator &, int);
template hkcdBspBooleanImpl::StackEntry & hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdBspBooleanImpl::StackEntry>::clear();
template void hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::clearAndDeallocate();
template hkcdBspBooleanImpl::StackEntry * hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandBy(int);
template hkcdBspBooleanImpl::StackEntry & hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkcdBspBooleanImpl::StackEntry>::getCapacity() const;
template int hkArrayBase<hkcdBspBooleanImpl::StackEntry>::getSize() const;
template void hkArrayBase<hkcdBspBooleanImpl::StackEntry>::removeAt(int);
template hkResult hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::reserve(int);
template hkcdPlanarCsgOperand const * hkRefPtr<hkcdPlanarCsgOperand const>::val() const;
template hkcdPlanarCsgOperand * hkRefPtr<hkcdPlanarCsgOperand>::val() const;
