// The inline functions and templates of headers that the original's compiler wrote out for hkcdPlanarCsgOperand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkcdConvexCellsCollection;
class __declspec(dllexport) hkcdConvexCellsTree3D;
class __declspec(dllexport) hkcdPlanarCsgOperand;
class __declspec(dllexport) hkcdPlanarGeometry;
class __declspec(dllexport) hkcdPlanarGeometryPlanesCollection;
class __declspec(dllexport) hkcdPlanarGeometryPolygonCollection;
class __declspec(dllexport) hkcdPlanarSolid;

#include <new>
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/bitfield/hkbitfield.h"
#include "havok/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree.h"
#include "havok/geometry/collide/datastructures/planar/convexcellstree/hkcdconvexcellstree3d.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.h"
#include "havok/geometry/collide/datastructures/planar/csg/hkcdplanarcsgoperand.local.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdplanargeometry.h"
#include "havok/geometry/collide/datastructures/planar/geometry/hkcdvertexgeometry.h"
#include "havok/geometry/collide/datastructures/planar/hkcdplanarentity.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdconvexcellscollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryplanescollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometrypolygoncollection.h"
#include "havok/geometry/collide/datastructures/planar/memory/hkcdplanargeometryprimitivescollection.h"
#include "havok/geometry/collide/datastructures/planar/primitives/hkcdplanargeometryprimitives.h"
#include "havok/geometry/collide/datastructures/planar/solid/hkcdplanarsolid.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/bitfield/hkbitfield.h"
#include "havok/source/common/base/container/freelistarray/hkfreelistarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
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

unsigned int (*phkBitFieldImpl_op_not_b)(unsigned int, unsigned int) = &hkBitFieldImpl::op_not_b;
void (*phkBitFieldImpl_inplaceBitwiseOp_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_unsigned_int___cdecl_unsigned_int_unsigned_int)(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, const hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > &, unsigned int (*)(unsigned int, unsigned int)) = &hkBitFieldImpl::inplaceBitwiseOp<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >, unsigned int (__cdecl*)(unsigned int, unsigned int)>;
template void hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::append<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>> const &);
template void hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::append<hkcdPlanarCsgOperand::GeomSource>(hkArrayBase<hkcdPlanarCsgOperand::GeomSource> const &);
template void hkArrayUtil::construct<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkcdOperandImpl::SrcPoly>(hkcdOperandImpl::SrcPoly *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkRefPtr<hkcdPlanarSolid::ArrayMgr>>(hkRefPtr<hkcdPlanarSolid::ArrayMgr> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkRefPtr<hkcdConvexCellsCollection>>(hkRefPtr<hkcdConvexCellsCollection> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkRefPtr<hkcdPlanarGeometryPolygonCollection>>(hkRefPtr<hkcdPlanarGeometryPolygonCollection> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const *, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithArray<hkcdPlanarCsgOperand::GeomSource>(hkcdPlanarCsgOperand::GeomSource *, int, hkcdPlanarCsgOperand::GeomSource const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkcdPlanarCsgOperand::GeomSource>(hkcdPlanarCsgOperand::GeomSource *, int, hkcdPlanarCsgOperand::GeomSource const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkRefPtr<hkcdPlanarSolid>>(hkRefPtr<hkcdPlanarSolid> *, int, hkRefPtr<hkcdPlanarSolid> const &, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>(hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>(hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkcdPlanarCsgOperand::GeomSource>(hkcdPlanarCsgOperand::GeomSource *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkcdOperandImpl::SrcPoly>(hkcdOperandImpl::SrcPoly *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>(hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkRefPtr<hkcdPlanarSolid>>(hkRefPtr<hkcdPlanarSolid> *, int, hkTrait::TraitBool<0>);
template hkcdPlanarCsgOperand::GeomSource const * hkAddByteOffsetConst<hkcdPlanarCsgOperand::GeomSource>(hkcdPlanarCsgOperand::GeomSource const *, __int64);
template hkRefPtr<hkcdPlanarSolid> const * hkAddByteOffsetConst<hkRefPtr<hkcdPlanarSolid>>(hkRefPtr<hkcdPlanarSolid> const *, __int64);
template void hkAlgorithm::quickSort<hkcdOperandImpl::SrcPoly, bool (*)(hkcdOperandImpl::SrcPoly const &, hkcdOperandImpl::SrcPoly const &)>(hkcdOperandImpl::SrcPoly *, int, bool (*)(hkcdOperandImpl::SrcPoly const &, hkcdOperandImpl::SrcPoly const &));
template void hkAlgorithm::quickSortRecursive<hkcdOperandImpl::SrcPoly, bool (*)(hkcdOperandImpl::SrcPoly const &, hkcdOperandImpl::SrcPoly const &)>(hkcdOperandImpl::SrcPoly *, int, int, bool (*)(hkcdOperandImpl::SrcPoly const &, hkcdOperandImpl::SrcPoly const &));
template void hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>::setNot<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>>(hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator>>> const &);
template hkcdPlanarGeometryPrimitives::Collection<28>::Collection();
template hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::hkArray();
template hkArray<hkcdOperandImpl::SrcPoly, hkContainerHeapAllocator>::hkArray();
template hkArray<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::hkArray();
template hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::hkArrayBase();
template hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::hkArrayBase();
template hkArrayBase<hkcdOperandImpl::SrcPoly>::hkArrayBase();
template hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::hkArrayBase();
template hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::hkArrayBase();
template hkFreeListArray<hkcdPlanarSolid::ArraySlot, hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::ArrayIdDiscriminant>, 128, hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot>>::hkFreeListArray();
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::hkHandle();
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::hkHandle(int);
template hkRefPtr<hkcdPlanarSolid::ArrayMgr>::hkRefPtr(hkcdPlanarSolid::ArrayMgr *);
template hkRefPtr<hkcdPlanarSolid::ArrayMgr>::hkRefPtr();
template hkRefPtr<hkcdConvexCellsCollection>::hkRefPtr();
template hkRefPtr<hkcdConvexCellsTree3D>::hkRefPtr(hkcdConvexCellsTree3D *);
template hkRefPtr<hkcdConvexCellsTree3D>::hkRefPtr();
template hkRefPtr<hkcdPlanarGeometry>::hkRefPtr(hkRefPtr<hkcdPlanarGeometry> const &);
template hkRefPtr<hkcdPlanarGeometry>::hkRefPtr(hkcdPlanarGeometry *);
template hkRefPtr<hkcdPlanarGeometry>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkcdPlanarGeometry>::hkRefPtr();
template hkRefPtr<hkcdPlanarGeometryPolygonCollection>::hkRefPtr();
template hkRefPtr<hkcdPlanarSolid>::hkRefPtr(hkRefPtr<hkcdPlanarSolid> const &);
template hkRefPtr<hkcdPlanarSolid>::hkRefPtr(hkcdPlanarSolid *);
template hkRefPtr<hkcdPlanarSolid>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkcdOperandImpl::SrcPoly, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::~hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::~hkArrayBase();
template hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::~hkArrayBase();
template hkArrayBase<hkcdOperandImpl::SrcPoly>::~hkArrayBase();
template hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::~hkArrayBase();
template hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::~hkArrayBase();
template hkRefPtr<hkcdPlanarSolid::ArrayMgr>::~hkRefPtr();
template hkRefPtr<hkcdConvexCellsCollection>::~hkRefPtr();
template hkRefPtr<hkcdConvexCellsTree3D>::~hkRefPtr();
template hkRefPtr<hkcdPlanarGeometry>::~hkRefPtr();
template hkRefPtr<hkcdPlanarGeometryPolygonCollection>::~hkRefPtr();
template hkRefPtr<hkcdPlanarSolid>::~hkRefPtr();
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::operator delete(void *, unsigned __int64);
template void hkRefPtr<hkcdPlanarSolid>::operator delete(void *, unsigned __int64);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> & hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::operator=(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>);
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> & hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::operator=(hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>);
template void hkRefPtr<hkcdPlanarSolid::ArrayMgr>::operator=(hkRefPtr<hkcdPlanarSolid::ArrayMgr> const &);
template void hkRefPtr<hkcdConvexCellsCollection>::operator=(hkRefPtr<hkcdConvexCellsCollection> const &);
template void hkRefPtr<hkcdConvexCellsTree3D>::operator=(hkcdConvexCellsTree3D *);
template void hkRefPtr<hkcdPlanarGeometry>::operator=(hkRefPtr<hkcdPlanarGeometry> const &);
template void hkRefPtr<hkcdPlanarGeometry>::operator=(hkcdPlanarGeometry *);
template void hkRefPtr<hkcdPlanarGeometryPolygonCollection>::operator=(hkRefPtr<hkcdPlanarGeometryPolygonCollection> const &);
template void hkRefPtr<hkcdPlanarGeometryPolygonCollection>::operator=(hkcdPlanarGeometryPolygonCollection *);
template void hkRefPtr<hkcdPlanarSolid>::operator=(hkcdPlanarSolid *);
template hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot> & hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::operator[](int);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::operator[](int);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const & hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::operator[](int) const;
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> & hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::operator[](int);
template hkcdPlanarCsgOperand::GeomSource & hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::operator[](int);
template hkcdPlanarCsgOperand::GeomSource const & hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::operator[](int) const;
template hkcdPlanarSolid::Node const & hkArrayBase<hkcdPlanarSolid::Node>::operator[](int) const;
template hkcdOperandImpl::SrcPoly & hkArrayBase<hkcdOperandImpl::SrcPoly>::operator[](int);
template hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator> & hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::operator[](int);
template hkRefPtr<hkcdPlanarSolid::ArrayMgr> & hkArrayBase<hkRefPtr<hkcdPlanarSolid::ArrayMgr>>::operator[](int);
template hkRefPtr<hkcdConvexCellsCollection> & hkArrayBase<hkRefPtr<hkcdConvexCellsCollection>>::operator[](int);
template hkRefPtr<hkcdPlanarGeometryPolygonCollection> & hkArrayBase<hkRefPtr<hkcdPlanarGeometryPolygonCollection>>::operator[](int);
template hkRefPtr<hkcdPlanarSolid> & hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::operator[](int);
template hkRefPtr<hkcdPlanarSolid> const & hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::operator[](int) const;
template struct EmitConversion<hkRefPtr<hkcdPlanarGeometryPlanesCollection const>, hkcdPlanarGeometryPlanesCollection const *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarSolid::ArrayMgr>, hkcdPlanarSolid::ArrayMgr *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarSolid::NodeStorage>, hkcdPlanarSolid::NodeStorage *>;
template struct EmitConversion<hkRefPtr<hkcdConvexCellsCollection>, hkcdConvexCellsCollection *>;
template struct EmitConversion<hkRefPtr<hkcdConvexCellsTree3D>, hkcdConvexCellsTree3D *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarEntityDebugger>, hkcdPlanarEntityDebugger *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarGeometry>, hkcdPlanarGeometry *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarGeometryPlanesCollection>, hkcdPlanarGeometryPlanesCollection *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarGeometryPolygonCollection>, hkcdPlanarGeometryPolygonCollection *>;
template struct EmitConversion<hkRefPtr<hkcdPlanarSolid>, hkcdPlanarSolid *>;
template hkcdPlanarSolid::ArrayMgr * hkRefPtr<hkcdPlanarSolid::ArrayMgr>::operator->() const;
template hkcdPlanarSolid::NodeStorage * hkRefPtr<hkcdPlanarSolid::NodeStorage>::operator->() const;
template hkcdConvexCellsCollection * hkRefPtr<hkcdConvexCellsCollection>::operator->() const;
template hkcdConvexCellsTree3D * hkRefPtr<hkcdConvexCellsTree3D>::operator->() const;
template hkcdPlanarGeometry * hkRefPtr<hkcdPlanarGeometry>::operator->() const;
template hkcdPlanarGeometryPolygonCollection * hkRefPtr<hkcdPlanarGeometryPolygonCollection>::operator->() const;
template hkcdPlanarSolid * hkRefPtr<hkcdPlanarSolid>::operator->() const;
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_append(hkMemoryAllocator &, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const *, int);
template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_append(hkMemoryAllocator &, hkcdPlanarCsgOperand::GeomSource const *, int);
template void hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkcdOperandImpl::SrcPoly>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::_clearAndDeallocate(hkMemoryAllocator &);
template hkRefPtr<hkcdPlanarSolid::ArrayMgr> & hkArrayBase<hkRefPtr<hkcdPlanarSolid::ArrayMgr>>::_expandOne(hkMemoryAllocator &);
template hkRefPtr<hkcdConvexCellsCollection> & hkArrayBase<hkRefPtr<hkcdConvexCellsCollection>>::_expandOne(hkMemoryAllocator &);
template hkRefPtr<hkcdPlanarGeometryPolygonCollection> & hkArrayBase<hkRefPtr<hkcdPlanarGeometryPolygonCollection>>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const &);
template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_pushBack(hkMemoryAllocator &, hkcdPlanarCsgOperand::GeomSource const &);
template hkResult hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkcdOperandImpl::SrcPoly>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkcdOperandImpl::SrcPoly>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::_setSize(hkMemoryAllocator &, int, hkRefPtr<hkcdPlanarSolid> const &);
template hkcdConvexCellsCollection * hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>::accessCells();
template hkcdPlanarGeometryPrimitives::Collection<28>::Block * hkcdPlanarGeometryPrimitives::Collection<28>::accessFreeBlock(unsigned int);
template hkcdPlanarGeometry * hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>::accessGeometry();
template struct Emit<hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> & (hkcdPlanarCsgOperand::*)(), &hkcdPlanarCsgOperand::accessGeometrySources>;
template void hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::append(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const *, int);
template void hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::append(hkcdPlanarCsgOperand::GeomSource const *, int);
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> * hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::begin();
template hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const * hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::begin() const;
template hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> * hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::begin();
template hkcdPlanarCsgOperand::GeomSource const * hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::begin() const;
template hkcdOperandImpl::SrcPoly * hkArrayBase<hkcdOperandImpl::SrcPoly>::begin();
template void hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::clear();
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::clear();
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::clear();
template void hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::clear();
template void hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::clear();
template void hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::clear();
template void hkArrayBase<hkcdOperandImpl::SrcPoly>::clear();
template void hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::clear();
template void hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::clear();
template void hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkcdOperandImpl::SrcPoly, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::clearAndDeallocate();
template hkRefPtr<hkcdPlanarSolid::ArrayMgr> & hkArray<hkRefPtr<hkcdPlanarSolid::ArrayMgr>, hkContainerHeapAllocator>::expandOne();
template hkRefPtr<hkcdConvexCellsCollection> & hkArray<hkRefPtr<hkcdConvexCellsCollection>, hkContainerHeapAllocator>::expandOne();
template hkRefPtr<hkcdPlanarGeometryPolygonCollection> & hkArray<hkRefPtr<hkcdPlanarGeometryPolygonCollection>, hkContainerHeapAllocator>::expandOne();
template struct Emit<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> (hkcdPlanarGeometryPolygonCollection::Polygon::*)(int) const, &hkcdPlanarGeometryPolygonCollection::Polygon::getBoundaryPlaneId>;
template int hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::getCapacity() const;
template int hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::getCapacity() const;
template int hkArrayBase<hkcdOperandImpl::SrcPoly>::getCapacity() const;
template int hkArrayBase<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkcdPlanarSolid::ArrayMgr>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkcdConvexCellsCollection>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkcdPlanarGeometryPolygonCollection>>::getCapacity() const;
template int hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::getCapacity() const;
template hkcdConvexCellsCollection const * hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>::getCells() const;
template hkcdPlanarGeometry const * hkcdConvexCellsTree<hkcdConvexCellsCollection::Cell, hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkcdConvexCellsCollection>::getGeometry() const;
template struct Emit<const hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator> & (hkcdPlanarCsgOperand::*)() const, &hkcdPlanarCsgOperand::getGeometrySources>;
template unsigned int hkDefaultFreeListArrayOperations<hkcdPlanarSolid::ArraySlot>::getNext(hkcdPlanarSolid::ArraySlot const &);
template struct Emit<const hkcdPlanarSolid::Node & (hkcdPlanarSolid::NodeStorage::*)(hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>) const, &hkcdPlanarSolid::NodeStorage::getNode>;
template struct Emit<const hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant> (hkcdPlanarSolid::*)() const, &hkcdPlanarSolid::getRootNodeId>;
template int hkArrayBase<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>>::getSize() const;
template int hkArrayBase<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkcdPlanarCsgOperand::GeomSource>::getSize() const;
template int hkArrayBase<hkcdPlanarGeometryPrimitives::Plane>::getSize() const;
template int hkArrayBase<hkcdOperandImpl::SrcPoly>::getSize() const;
template int hkArrayBase<hkRefPtr<hkcdPlanarSolid::ArrayMgr>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkcdConvexCellsCollection>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkcdPlanarGeometryPolygonCollection>>::getSize() const;
template int hkArrayBase<hkRefPtr<hkcdPlanarSolid>>::getSize() const;
template int hkBitFieldBase<hkBitFieldStorage<hkLocalArray<unsigned int>>>::getSize() const;
template int hkBitFieldStorage<hkLocalArray<unsigned int>>::getSize() const;
template struct Emit<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> (hkcdPlanarGeometryPolygonCollection::Polygon::*)() const, &hkcdPlanarGeometryPolygonCollection::Polygon::getSupportPlaneId>;
template bool hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::isValid() const;
template void hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> const &);
template void hkArray<hkcdPlanarCsgOperand::GeomSource, hkContainerHeapAllocator>::pushBack(hkcdPlanarCsgOperand::GeomSource const &);
template void hkcdPlanarGeometryPrimitives::Collection<28>::Block::setAllocated();
template void hkRefPtr<hkcdPlanarSolid::ArrayMgr>::setAndDontIncrementRefCount(hkcdPlanarSolid::ArrayMgr *);
template void hkRefPtr<hkcdConvexCellsCollection>::setAndDontIncrementRefCount(hkcdConvexCellsCollection *);
template void hkRefPtr<hkcdConvexCellsTree3D>::setAndDontIncrementRefCount(hkcdConvexCellsTree3D *);
template void hkRefPtr<hkcdPlanarCsgOperand>::setAndDontIncrementRefCount(hkcdPlanarCsgOperand *);
template void hkRefPtr<hkcdPlanarGeometry>::setAndDontIncrementRefCount(hkcdPlanarGeometry *);
template void hkRefPtr<hkcdPlanarGeometryPolygonCollection>::setAndDontIncrementRefCount(hkcdPlanarGeometryPolygonCollection *);
template void hkRefPtr<hkcdPlanarSolid>::setAndDontIncrementRefCount(hkcdPlanarSolid *);
template void hkcdPlanarGeometryPrimitives::Collection<28>::Block::setNextBlockAddress(unsigned int);
template void hkcdPlanarGeometryPrimitives::Collection<28>::Block::setPrevBlockAddress(unsigned int);
template void hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkcdOperandImpl::SrcPoly, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkArray<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkRefPtr<hkcdPlanarSolid>, hkContainerHeapAllocator>::setSize(int, hkRefPtr<hkcdPlanarSolid> const &);
template void hkcdPlanarGeometryPrimitives::Collection<28>::Block::setSize(int);
template hkcdPlanarGeometryPlanesCollection const * hkRefPtr<hkcdPlanarGeometryPlanesCollection const>::val() const;
template hkcdPlanarSolid::ArrayMgr * hkRefPtr<hkcdPlanarSolid::ArrayMgr>::val() const;
template hkcdPlanarSolid::NodeStorage * hkRefPtr<hkcdPlanarSolid::NodeStorage>::val() const;
template hkcdConvexCellsCollection * hkRefPtr<hkcdConvexCellsCollection>::val() const;
template hkcdConvexCellsTree3D * hkRefPtr<hkcdConvexCellsTree3D>::val() const;
template hkcdPlanarEntityDebugger * hkRefPtr<hkcdPlanarEntityDebugger>::val() const;
template hkcdPlanarGeometry * hkRefPtr<hkcdPlanarGeometry>::val() const;
template hkcdPlanarGeometryPlanesCollection * hkRefPtr<hkcdPlanarGeometryPlanesCollection>::val() const;
template hkcdPlanarGeometryPolygonCollection * hkRefPtr<hkcdPlanarGeometryPolygonCollection>::val() const;
template hkcdPlanarSolid * hkRefPtr<hkcdPlanarSolid>::val() const;
template unsigned int hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 4294967295, hkcdPlanarSolid::NodeIdDiscriminant>::value() const;
template unsigned int hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>::valueUnchecked() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) hkcdPlanarSolid::ArrayMgr(); }
#pragma inline_depth()
