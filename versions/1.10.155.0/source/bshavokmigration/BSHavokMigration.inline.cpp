// The inline functions and templates of headers that the original's compiler wrote out for BSHavokMigration.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) CMigrationFilter;
class __declspec(dllexport) hknpCompressedMeshShapeCinfo;
class __declspec(dllexport) hknpCompressedMeshShape;
class __declspec(dllexport) hknpConstraintCinfo;
class __declspec(dllexport) hknpRagdollData;
class __declspec(dllexport) hkpPositionConstraintMotor;
class __declspec(dllexport) hknpBSMaterial;
class __declspec(dllexport) hknpDefaultCompressedMeshShapeCinfo;
class __declspec(dllexport) bhkRigidBody;
class __declspec(dllexport) bhkRigidBodyT;
class __declspec(dllexport) NiGeometryData;
class __declspec(dllexport) NiTriBasedGeomData;
class __declspec(dllexport) bhkNiCollisionObject;
class __declspec(dllexport) bhkShape;
class __declspec(dllexport) bhkConstraint;
class __declspec(dllexport) bhkWorldObject;
class __declspec(dllexport) bhkRefObject;
class __declspec(dllexport) hkpSingleShapeContainer;
class __declspec(dllexport) hkpConvexTransformShape;
class __declspec(dllexport) hkpTransformShape;
class __declspec(dllexport) hkpCollidable;
class __declspec(dllexport) hkpTypedBroadPhaseHandle;
class __declspec(dllexport) hkNiTriStripsShape;
struct __declspec(dllexport) hkSimplePropertyValue;
class __declspec(dllexport) hkpShape;
class __declspec(dllexport) hkpListShape;
class __declspec(dllexport) hkpEntity;
struct __declspec(dllexport) hknpShapeInstance;
class __declspec(dllexport) hkTransformf;
#endif

#ifdef BETAVERSION
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/nigeometrydata.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "gamebryo/corelibs/nimain/nitribasedgeomdata.h"
#include "gamebryo/corelibs/nimain/nitristripsdata.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/physicsbridge/ragdoll/hknpragdoll.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#include "havok/source/physics/constraint/motor/position/hkppositionconstraintmotor.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapecinfo.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraintcinfo.h"
#endif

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

#ifdef BETAVERSION
template unsigned int BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::Add<bhkWorldObject *>(bhkWorldObject *);
template unsigned int BSCRC32::CRC<bhkConstraint *>(bhkConstraint *const &, unsigned int);
template unsigned int BSCRC32::CRC<bhkConstraint *>(bhkConstraint *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<hkpShape const *>(hkpShape const *const &, unsigned int);
template unsigned int BSCRC32::CRC<hkpShape const *>(hkpShape const *const &, unsigned int, BSIntToType<8>);
#ifndef BETAVERSION
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
#endif
#ifndef BETAVERSION
template void BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::ConstructItems<bhkWorldObject *>(unsigned int, unsigned int, bhkWorldObject *);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<hknpShape *>(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, hkpShape const *const &, hknpShape *&) const;
#endif
#ifndef BETAVERSION
template bool BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, hkpWorldObject *const &, hkpWorldObject *const &, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
#endif
#ifndef BETAVERSION
template bool BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkpWorldObject *const &, hkpWorldObject *const &, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (bhkConstraint *const &, hknpConstraintCinfo *const &)>(void (&)(bhkConstraint *const &, hknpConstraintCinfo *const &), bool);
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (hkpShape const *const &, hknpShape *const &)>(void (&)(hkpShape const *const &, hknpShape *const &), bool);
#endif
#ifndef BETAVERSION
template bool BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, hkpWorldObject *const &, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkpWorldObject *const &, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, bhkConstraint *const &, hknpConstraintCinfo *const &, BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, hkpShape const *const &, hknpShape *const &, BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(hkpWorldObject *const &, hkpWorldObject *const &, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(bhkConstraint *const &, hknpConstraintCinfo *const &, BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(hkpShape const *const &, hknpShape *const &, BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::construct<hkGeometry>(hkGeometry *, int, hkTrait::TraitBool<0>);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::constructWithCopy<hkpWorldObject *>(hkpWorldObject **, int, hkpWorldObject *const &, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::destruct<hkpRigidBody *>(hkpRigidBody **, int, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::destruct<hkpWorldObject *>(hkpWorldObject **, int, hkTrait::TraitBool<1>);
#endif
#ifndef BETAVERSION
template void hkArrayUtil::destruct<hkGeometry>(hkGeometry *, int, hkTrait::TraitBool<0>);
#endif
#ifndef BETAVERSION
template hkpWorldObject ** hkAllocateStack<hkpWorldObject *>(int, char const *);
#endif
template hkGeometry * hkAllocateStack<hkGeometry>(int, char const *);
template hknpBSMaterial * hkAllocateStack<hknpBSMaterial>(int, char const *);
#ifndef BETAVERSION
template void hkDeallocateStack<hkpWorldObject *>(hkpWorldObject **, int);
#endif
template void hkDeallocateStack<hkGeometry>(hkGeometry *, int);
template void hkDeallocateStack<hknpBSMaterial>(hknpBSMaterial *, int);
template BSScrapArray<NiPointer<bhkWorldObject>>::BSScrapArray(unsigned int);
template BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<NiPointer<bhkWorldObject>>::BSTArrayConstIterator(NiPointer<bhkWorldObject> const *);
template BSTArrayIterator<NiPointer<bhkWorldObject>>::BSTArrayIterator(NiPointer<bhkWorldObject> *);
#ifndef BETAVERSION
template BSTBTree<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
#endif
template BSTDefaultScrapScatterTable<bhkConstraint *, hknpConstraintCinfo *>::BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<hkpShape const *, hknpShape *>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<bhkConstraint *, hknpConstraintCinfo *, BSTDefaultScrapScatterTable<bhkConstraint *, hknpConstraintCinfo *>>>::BSTHashMapBase();
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<hkpWorldObject *, hkpWorldObject *, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
#endif
template BSTHashMapBase<BSTHashMapTraits<hkpShape const *, hknpShape *, BSTDefaultScrapScatterTable<hkpShape const *, hknpShape *>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<bhkConstraint *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<hkpShape const *>::BSTScatterTableDefaultHashPolicy();
#ifndef BETAVERSION
template BSTScatterTableDefaultKVStorage<bhkConstraint *, hknpConstraintCinfo *>::BSTScatterTableDefaultKVStorage(bhkConstraint *const &, hknpConstraintCinfo *const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableDefaultKVStorage<hkpShape const *, hknpShape *>::BSTScatterTableDefaultKVStorage(hkpShape const *const &, hknpShape *const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, bhkConstraint *const &, hknpConstraintCinfo *const &);
#endif
#ifndef BETAVERSION
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *, hkpShape const *const &, hknpShape *const &);
#endif
template BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<bhkConstraint *, hknpConstraintCinfo *>::BSTScrapHashMap();
template BSTScrapHashMap<hkpShape const *, hknpShape *>::BSTScrapHashMap();
#ifndef BETAVERSION
template BSTScrapSet<hkpWorldObject *>::BSTScrapSet(unsigned int);
#endif
template NiPointer<bhkWorldObject>::NiPointer(bhkWorldObject *);
#ifndef BETAVERSION
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
#endif
template NiGeometryData::TConstPtrAccessor<NiPoint3>::TConstPtrAccessor(NiGeometryData::TConstPtrAllocation<NiPoint3> const &);
#ifndef BETAVERSION
template hkArray<hkpRigidBody *, hkContainerHeapAllocator>::hkArray(hkpRigidBody **, int, int);
#endif
#ifndef BETAVERSION
template hkArray<hkpWorldObject *, hkContainerHeapAllocator>::hkArray();
#endif
template hkArray<hkGeometry, hkContainerHeapAllocator>::hkArray();
#ifndef BETAVERSION
template hkArray<hkVector4f, hkContainerHeapAllocator>::hkArray(hkVector4f *, int, int);
#endif
#ifndef BETAVERSION
template hkArrayBase<hkpRigidBody *>::hkArrayBase(hkpRigidBody **, int, int);
#endif
#ifndef BETAVERSION
template hkArrayBase<hkpWorldObject *>::hkArrayBase();
#endif
template hkArrayBase<hkGeometry>::hkArrayBase();
#ifndef BETAVERSION
template hkArrayBase<hkVector4f>::hkArrayBase(hkVector4f *, int, int);
#endif
template hkRefPtr<hkpPositionConstraintMotor>::hkRefPtr(hkRefPtr<hkpPositionConstraintMotor> const &);
template hkRefPtr<hkpPositionConstraintMotor>::hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#ifndef BETAVERSION
template BSTScrapSet<hkpWorldObject *>::Entry::Entry(BSTScrapSet<hkpWorldObject *>::Entry const &);
#endif
#ifndef BETAVERSION
template BSTScrapSet<hkpWorldObject *>::Entry::Entry();
#endif
#ifndef BETAVERSION
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
#endif
template BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<bhkWorldObject>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<bhkWorldObject>>::~BSTArrayIterator();
#ifndef BETAVERSION
template BSTBTree<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
#endif
#ifndef BETAVERSION
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
#endif
template BSTDefaultScrapScatterTable<bhkConstraint *, hknpConstraintCinfo *>::~BSTDefaultScrapScatterTable();
template BSTDefaultScrapScatterTable<hkpShape const *, hknpShape *>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<bhkConstraint *, hknpConstraintCinfo *, BSTDefaultScrapScatterTable<bhkConstraint *, hknpConstraintCinfo *>>>::~BSTHashMapBase();
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<hkpWorldObject *, hkpWorldObject *, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::~BSTHashMapBase();
#endif
template BSTHashMapBase<BSTHashMapTraits<hkpShape const *, hknpShape *, BSTDefaultScrapScatterTable<hkpShape const *, hknpShape *>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableBase<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<bhkConstraint *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultHashPolicy<hkpShape const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<bhkConstraint *, hknpConstraintCinfo *>::~BSTScrapHashMap();
template BSTScrapHashMap<hkpShape const *, hknpShape *>::~BSTScrapHashMap();
#ifndef BETAVERSION
template BSTScrapSet<hkpWorldObject *>::~BSTScrapSet();
#endif
template NiPointer<bhkWorldObject>::~NiPointer();
#ifndef BETAVERSION
template hkArray<hkpRigidBody *, hkContainerHeapAllocator>::~hkArray();
#endif
#ifndef BETAVERSION
template hkArray<hkpWorldObject *, hkContainerHeapAllocator>::~hkArray();
#endif
template hkArray<hkGeometry, hkContainerHeapAllocator>::~hkArray();
#ifndef BETAVERSION
template hkArrayBase<hkpRigidBody *>::~hkArrayBase();
#endif
#ifndef BETAVERSION
template hkArrayBase<hkpWorldObject *>::~hkArrayBase();
#endif
template hkArrayBase<hkGeometry>::~hkArrayBase();
#ifndef BETAVERSION
template hkLocalArray<hkpWorldObject *>::~hkLocalArray();
#endif
template hkLocalArray<hkGeometry>::~hkLocalArray();
template hkLocalArray<hknpBSMaterial>::~hkLocalArray();
template hkRefPtr<hkpPositionConstraintMotor>::~hkRefPtr();
template BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
#ifndef BETAVERSION
template BSTScrapSet<hkpWorldObject *>::Entry::~Entry();
#endif
#ifndef BETAVERSION
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
#endif
#ifndef BETAVERSION
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(hkpWorldObject *const &);
#endif
#ifndef BETAVERSION
template BSTScrapSet<hkpWorldObject *>::Entry const & BSTScrapSet<hkpWorldObject *>::Entry::operator=(BSTScrapSet<hkpWorldObject *>::Entry const &);
#endif
#ifndef BETAVERSION
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(hkpWorldObject *const &);
#endif
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(hknpConstraintCinfo *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(hknpShape *const &);
#ifndef BETAVERSION
template hkBool hkEnum<hkpMotion::MotionType, unsigned char>::operator==(hkpMotion::MotionType) const;
#endif
template bool BSTArrayConstIterator<NiPointer<bhkWorldObject>>::operator!=(BSTArrayConstIterator<NiPointer<bhkWorldObject>> const &) const;
template bool NiPointer<bhkWorldObject>::operator!=(bhkWorldObject *) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template NiPointer<bhkRefObject> const & BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
#ifndef BETAVERSION
template hkpWorldObject *& hkArrayBase<hkpWorldObject *>::operator[](int);
#endif
#ifndef BETAVERSION
template hkpCompressedMeshShape::BigTriangle const & hkArrayBase<hkpCompressedMeshShape::BigTriangle>::operator[](int) const;
#endif
template hkGeometry & hkArrayBase<hkGeometry>::operator[](int);
#ifndef BETAVERSION
template hkpCompressedMeshShape::Chunk const & hkArrayBase<hkpCompressedMeshShape::Chunk>::operator[](int) const;
#endif
template hknpBSMaterial & hkArrayBase<hknpBSMaterial>::operator[](int);
template struct EmitConversion<NiPointer<bhkRefObject>, bhkRefObject *>;
template struct EmitConversion<NiPointer<bhkWorldObject>, bhkWorldObject *>;
template struct EmitConversion<NiGeometryData::TConstPtrAccessor<NiPoint3>, NiPoint3 const *>;
#ifndef BETAVERSION
template struct EmitConversion<hkEnum<hkpMotion::MotionType, unsigned char>, hkpMotion::MotionType>;
#endif
template struct EmitConversion<hkRefPtr<hkpPositionConstraintMotor>, hkpPositionConstraintMotor *>;
template NiTriStripsData * NiPointer<NiTriStripsData>::operator->() const;
template bhkWorldObject * NiPointer<bhkWorldObject>::operator->() const;
template hkpPositionConstraintMotor * hkRefPtr<hkpPositionConstraintMotor>::operator->() const;
template NiPointer<bhkWorldObject> & BSTArrayIterator<NiPointer<bhkWorldObject>>::operator*() const;
template bhkPhysicsSystem & NiPointer<bhkPhysicsSystem>::operator*() const;
template BSTArrayIterator<NiPointer<bhkWorldObject>> & BSTArrayIterator<NiPointer<bhkWorldObject>>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
#ifndef BETAVERSION
template BSContainer::ForEachResult BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hkpWorldObject *const &, hkpWorldObject *const &);
#endif
#ifndef BETAVERSION
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(hkpWorldObject *const &);
#endif
template bhkWorldObject * NiPointer<bhkWorldObject>::Acquire(bhkWorldObject *);
#ifndef BETAVERSION
template bool BSTScrapSet<hkpWorldObject *>::AddElement(hkpWorldObject *const &);
#endif
template unsigned int BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::AddUninitialized();
#ifndef BETAVERSION
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
#endif
template BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::Clear(bool);
#ifndef BETAVERSION
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, bhkConstraint *const &, hknpConstraintCinfo *const &);
#endif
#ifndef BETAVERSION
template void BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *, hkpShape const *const &, hknpShape *const &);
#endif
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *) const;
#ifndef BETAVERSION
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
#endif
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template struct Emit<const BSTArray<NiPointer<bhkRefObject>, BSTArrayHeapAllocator> & (bhkRigidBody::*)() const, &bhkRigidBody::GetActConArray>;
template bool BSTHashMapBase<BSTHashMapTraits<hkpShape const *, hknpShape *, BSTDefaultScrapScatterTable<hkpShape const *, hknpShape *>>>::GetAt(hkpShape const *const &, hknpShape *&) const;
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, hkpShape const *const &) const;
template hkNiTriStripsData const & NiTLargeArray<hkNiTriStripsData, NiTMallocInterface<hkNiTriStripsData>>::GetAt(unsigned int) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(hkpShape const *const &, hknpShape *&) const;
template bool BSTScrapSet<hkpWorldObject *>::GetIsElement(hkpWorldObject *const &) const;
template BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int NiTLargeArray<hkNiTriStripsData, NiTMallocInterface<hkNiTriStripsData>>::GetSize() const;
template struct Emit<const NiGeometryData::TPtrAllocation<NiPoint3> & (NiGeometryData::*)(), &NiGeometryData::GetVertices>;
template unsigned int BSTScatterTableDefaultHashPolicy<bhkConstraint *>::Hash(bhkConstraint *const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<hkpShape const *>::Hash(hkpShape const *const &) const;
template BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(bhkConstraint *const &, hknpConstraintCinfo *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(hkpShape const *const &, hknpShape *const &);
template bool BSTHashMapBase<BSTHashMapTraits<hkpWorldObject *, hkpWorldObject *, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(hkpWorldObject *const &) const;
template bool BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(hkpWorldObject *const &) const;
template bhkConstraint *const & BSTScatterTableDefaultKVStorage<bhkConstraint *, hknpConstraintCinfo *>::QKey() const;
template hkpShape const *const & BSTScatterTableDefaultKVStorage<hkpShape const *, hknpShape *>::QKey() const;
template bhkConstraint *const & BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template hkpShape const *const & BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template hkpWorldObject *const & BSTScrapSet<hkpWorldObject *>::Entry::QKey() const;
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template hknpConstraintCinfo *const & BSTScatterTableDefaultKVStorage<bhkConstraint *, hknpConstraintCinfo *>::QValue() const;
template hknpShape *const & BSTScatterTableDefaultKVStorage<hkpShape const *, hknpShape *>::QValue() const;
template hknpConstraintCinfo *const & BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template hknpShape *const & BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template hkpWorldObject *const & BSTScrapSet<hkpWorldObject *>::Entry::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<bhkWorldObject>::Release(bhkWorldObject *);
template void BSTScrapSet<hkpWorldObject *>::Entry::Set(hkpWorldObject *const &, hkpWorldObject *const &);
template bool BSTHashMapBase<BSTHashMapTraits<bhkConstraint *, hknpConstraintCinfo *, BSTDefaultScrapScatterTable<bhkConstraint *, hknpConstraintCinfo *>>>::SetAt(bhkConstraint *const &, hknpConstraintCinfo *const &);
template bool BSTHashMapBase<BSTHashMapTraits<hkpWorldObject *, hkpWorldObject *, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::SetAt(hkpWorldObject *const &, hkpWorldObject *const &);
template bool BSTHashMapBase<BSTHashMapTraits<hkpShape const *, hknpShape *, BSTDefaultScrapScatterTable<hkpShape const *, hknpShape *>>>::SetAt(hkpShape const *const &, hknpShape *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(bhkConstraint *const &, hknpConstraintCinfo *const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(hkpShape const *const &, hknpShape *const &);
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScatterTableKernel<BSTScatterTableTraits<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<bhkConstraint *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<hkpShape const *>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<bhkConstraint *, hknpConstraintCinfo *>::SetValue(hknpConstraintCinfo *const &);
template void BSTScatterTableDefaultKVStorage<hkpShape const *, hknpShape *>::SetValue(hknpShape *const &);
template void BSTScatterTableEntry<bhkConstraint *, hknpConstraintCinfo *, ::BSTScatterTableDefaultKVStorage>::SetValue(hknpConstraintCinfo *const &);
template void BSTScatterTableEntry<hkpShape const *, hknpShape *, ::BSTScatterTableDefaultKVStorage>::SetValue(hknpShape *const &);
template void BSTScrapSet<hkpWorldObject *>::Entry::SetValue(hkpWorldObject *const &);
template void BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<hkpWorldObject *, hkpWorldObject *, BSTScrapSet<hkpWorldObject *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void hkArrayBase<hkpRigidBody *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpWorldObject *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkGeometry>::_clearAndDeallocate(hkMemoryAllocator &);
template hkGeometry & hkArrayBase<hkGeometry>::_expandOne(hkMemoryAllocator &);
template void hkArrayBase<hkpWorldObject *>::_pushBack(hkMemoryAllocator &, hkpWorldObject *const &);
template hkResult hkArrayBase<hknpBSMaterial>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkGeometry::Triangle>::_setSize(hkMemoryAllocator &, int);
template BSTArrayIterator<NiPointer<bhkWorldObject>> BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::begin();
template hkpWorldObject ** hkArrayBase<hkpWorldObject *>::begin();
template hknpBSMaterial * hkArrayBase<hknpBSMaterial>::begin();
template void hkArrayBase<hkpRigidBody *>::clear();
template void hkArrayBase<hkpWorldObject *>::clear();
template void hkArrayBase<hkGeometry>::clear();
template void hkArray<hkpRigidBody *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkpWorldObject *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkGeometry, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArrayBase<hknpBSMaterial>::copy(hknpBSMaterial *, hknpBSMaterial const *, int);
template BSTArrayIterator<NiPointer<bhkWorldObject>> BSTArray<NiPointer<bhkWorldObject>, BSScrapArrayAllocator>::end();
template hkGeometry & hkArray<hkGeometry, hkContainerHeapAllocator>::expandOne();
template int hkArrayBase<hkpRigidBody *>::getCapacity() const;
template int hkArrayBase<hkpWorldObject *>::getCapacity() const;
template int hkArrayBase<hkGeometry>::getCapacity() const;
template bhkWorldObject * NiPointer<bhkWorldObject>::getPtr() const;
template int hkArrayBase<hkpWorldObject *>::getSize() const;
template int hkArrayBase<hkpCompressedMeshShape::BigTriangle>::getSize() const;
template int hkArrayBase<hkpCompressedMeshShape::ConvexPiece>::getSize() const;
template int hkArrayBase<hkGeometry>::getSize() const;
template int hkArrayBase<hkpCompressedMeshShape::Chunk>::getSize() const;
template int hkArrayBase<hknpBSMaterial>::getSize() const;
template hkBool hkArrayBase<hkpWorldObject *>::isEmpty() const;
template hkBool hkArrayBase<hkpCompressedMeshShape::BigTriangle>::isEmpty() const;
template void hkArray<hkpWorldObject *, hkContainerHeapAllocator>::pushBack(hkpWorldObject *const &);
template void hkRefPtr<hkpPositionConstraintMotor>::setAndDontIncrementRefCount(hkpPositionConstraintMotor *);
template void hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::setSize(int);
template hkpPositionConstraintMotor * hkRefPtr<hkpPositionConstraintMotor>::val() const;
template hkBool hkLocalArray<hkpWorldObject *>::wasReallocated() const;
template hkBool hkLocalArray<hkGeometry>::wasReallocated() const;
template hkBool hkLocalArray<hknpBSMaterial>::wasReallocated() const;
#endif
