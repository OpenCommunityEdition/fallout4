// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarGeometryBooleanUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdConvexCellsTree2D;
class __declspec(dllexport) hkcdPlanarCsgOperand;
class __declspec(dllexport) hkcdPlanarSolid;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/util/hkmemutil.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree2d.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanargeometrybooleanutil.local.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

int (*phkMath_countBitsSet)(unsigned int) = &hkMath::countBitsSet;
unsigned int (*phkMath_min2_unsigned_int_unsigned_int)(unsigned int, unsigned int) = &hkMath::min2<unsigned int, unsigned int>;
template void hkArrayUtil::construct<hkcdBspBooleanImpl::StackEntry>(hkcdBspBooleanImpl::StackEntry *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdBspBooleanImpl::StackEntry>(hkcdBspBooleanImpl::StackEntry *, int, hkTrait::TraitBool<0>);
template void hkMemUtil::memCpyOneAligned<24, 4>(void *, void const *);
template void hkAlgorithm::swap<bool>(bool &, bool &);
template hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkcdBspBooleanImpl::StackEntry>::hkArrayBase();
template hkRefPtr<hkcdPlanarCsgOperand const>::hkRefPtr(hkcdPlanarCsgOperand const *);
template hkRefPtr<hkcdPlanarCsgOperand>::hkRefPtr(hkcdPlanarCsgOperand *);
template hkRefPtr<hkcdPlanarCsgOperand>::hkRefPtr();
template hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkcdBspBooleanImpl::StackEntry>::~hkArrayBase();
template hkRefPtr<hkcdPlanarCsgOperand const>::~hkRefPtr();
template hkRefPtr<hkcdPlanarCsgOperand>::~hkRefPtr();
template hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> & hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::operator=(hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> const &);
template void hkRefPtr<hkcdPlanarCsgOperand const>::operator=(hkcdPlanarCsgOperand const *);
template void hkRefPtr<hkcdConvexCellsTree3D>::operator=(hkRefPtr<hkcdConvexCellsTree3D> const &);
template void hkRefPtr<hkcdPlanarCsgOperand>::operator=(hkRefPtr<hkcdPlanarCsgOperand> const &);
template void hkRefPtr<hkcdPlanarCsgOperand>::operator=(hkcdPlanarCsgOperand *);
template void hkRefPtr<hkcdPlanarSolid>::operator=(hkRefPtr<hkcdPlanarSolid> const &);
template hkcdBspBooleanImpl::StackEntry & hkArrayBase<hkcdBspBooleanImpl::StackEntry>::operator[](int);
template struct EmitConversion<hkRefPtr<hkcdPlanarCsgOperand const>, hkcdPlanarCsgOperand const *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarCsgOperand>, hkcdPlanarCsgOperand *>;
template hkcdPlanarCsgOperand * hkRefPtr<hkcdPlanarCsgOperand>::operator->() const;
template void hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_clearAndDeallocate(hkMemoryAllocator &);
template hkcdBspBooleanImpl::StackEntry * hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_expandBy(hkMemoryAllocator &, int);
template hkcdBspBooleanImpl::StackEntry & hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_expandOne(hkMemoryAllocator &);
template hkResult hkArrayBase<hkcdBspBooleanImpl::StackEntry>::_reserve(hkMemoryAllocator &, int);
template hkcdPlanarGeometry * hkcdConvexCellsTree<hkcdPlanarGeometryPolygonCollection::Polygon, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkcdPlanarGeometry>::accessCells();
template void hkArrayBase<hkcdBspBooleanImpl::StackEntry>::clear();
template void hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copy(hkcdPlanarCsgOperand::GeomSource *, hkcdPlanarCsgOperand::GeomSource const *, int);
template hkArrayBase<hkcdPlanarCsgOperand::GeomSource> & hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkcdPlanarCsgOperand::GeomSource> const &, hkTrait::TraitBool<0>);
template hkcdBspBooleanImpl::StackEntry * hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandBy(int);
template hkcdBspBooleanImpl::StackEntry & hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkcdBspBooleanImpl::StackEntry>::getCapacity() const;
template int hkArrayBase<hkcdBspBooleanImpl::StackEntry>::getSize() const;
template void hkArrayBase<hkcdBspBooleanImpl::StackEntry>::removeAt(int);
template hkResult hkArray<hkcdBspBooleanImpl::StackEntry, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hkcdPlanarSolid::Node::*)(int, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>), &hkcdPlanarSolid::Node::setChildId>;
template hkcdPlanarCsgOperand const * hkRefPtr<hkcdPlanarCsgOperand const>::val() const;
template hkcdPlanarCsgOperand * hkRefPtr<hkcdPlanarCsgOperand>::val() const;
