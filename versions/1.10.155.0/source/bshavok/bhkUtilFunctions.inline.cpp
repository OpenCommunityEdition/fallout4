// The inline functions and templates of headers that the original's compiler wrote out for bhkUtilFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpCompressedMeshShapeCinfo;
class __declspec(dllexport) hknpCompressedMeshShape;
class __declspec(dllexport) hknpMaskedShape;
class __declspec(dllexport) hknpStaticCompoundShape;
class __declspec(dllexport) hknpBSMaterial;
class __declspec(dllexport) hknpDefaultCompressedMeshShapeCinfo;
struct __declspec(dllexport) hkcdRayCastResult;
#ifdef BETAVERSION
class __declspec(dllexport) hkVersionPatchManager;
#endif

#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkutilfunctions.h"
#include "bshavok/bhkutilfunctions.local.h"
#include "bsmain/bsnodevisitation.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/geometry/hkgeometry.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/geometry/internal/types/hkcdray.h"
#include "havok/source/physics/custom/collide/shape/material/hknpbsmaterial.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/static/hknpstaticcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshape.h"
#include "havok/source/physics/physics/collide/shape/composite/mesh/compressed/hknpcompressedmeshshapecinfo.h"
#include "havok/source/physics/physics/collide/shape/decorator/masked/hknpmaskedshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#ifdef BETAVERSION
#include "havok/common/serialize/version/hkversionpatchmanager.h"
#include "havok/source/common/serialize/version/hkversionpatchmanager.h"
#endif

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template unsigned int AddUnique<bhkPhysicsSystem *, BSScrapArrayAllocator>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> &, bhkPhysicsSystem *const &);
template unsigned int BSCRC32::CRC<MaterialData>(MaterialData const &, unsigned int);
template unsigned int BSCRC32::CRC<MaterialData>(MaterialData const &, unsigned int, BSIntToType<8>);
template void BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::ConstructItems<bhkPhysicsSystem *const &>(unsigned int, unsigned int, bhkPhysicsSystem *const &);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::ConstructItems<AVLevel const &>(unsigned int, unsigned int, AVLevel const &);
template unsigned int Find<bhkPhysicsSystem *, ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *>, BSScrapArrayAllocator, bhkPhysicsSystem *>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> const &, bhkPhysicsSystem *const &, unsigned int, ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *> const &);
template unsigned int Find<bhkPhysicsSystem *, BSScrapArrayAllocator, bhkPhysicsSystem *>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> const &, bhkPhysicsSystem *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (MaterialData const &, unsigned short const &)>(void (&)(MaterialData const &, unsigned short const &), bool);
template hknpShapeInstance const * hkAddByteOffsetConst<hknpShapeInstance>(hknpShapeInstance const *, __int64);
template hknpBody const *&& std::move<hknpBody const *&>(hknpBody const *&);
template BSScrapArray<bhkPhysicsSystem *>::BSScrapArray(unsigned int);
template BSScrapArray<AVLevel>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<AVLevel, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<bhkPhysicsSystem *>::BSTArrayConstIterator(bhkPhysicsSystem *const *);
template BSTArrayIterator<bhkPhysicsSystem *>::BSTArrayIterator(bhkPhysicsSystem **);
template BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTDefaultScrapScatterTable<MaterialData, unsigned short>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<MaterialData, unsigned short, BSTDefaultScrapScatterTable<MaterialData, unsigned short>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<MaterialData>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<MaterialData, unsigned short>::BSTScatterTableDefaultKVStorage(MaterialData const &, unsigned short const &);
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, MaterialData const &, unsigned short const &);
template BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<MaterialData, unsigned short>::BSTScrapHashMap();
template BSTScrapSet<hknpBodyId>::BSTScrapSet();
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> const *);
#endif
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<AVLevel, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<bhkPhysicsSystem *>::~BSTArrayConstIterator();
template BSTArrayIterator<bhkPhysicsSystem *>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<MaterialData, unsigned short>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<MaterialData, unsigned short, BSTDefaultScrapScatterTable<MaterialData, unsigned short>>>::~BSTHashMapBase();
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<MaterialData>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<MaterialData, unsigned short>::~BSTScrapHashMap();
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template void BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(unsigned short const &);
template bool BSTArrayConstIterator<bhkPhysicsSystem *>::operator!=(BSTArrayConstIterator<bhkPhysicsSystem *> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template bhkPhysicsSystem *const & BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template hknpBSMaterial & hkArrayBase<hknpBSMaterial>::operator[](int);
template bhkPhysicsSystem *& BSTArrayIterator<bhkPhysicsSystem *>::operator*() const;
template BSTArrayIterator<bhkPhysicsSystem *> & BSTArrayIterator<bhkPhysicsSystem *>::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template bool ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *>::operator()(bhkPhysicsSystem *const &, bhkPhysicsSystem *const &) const;
template unsigned int BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::Add(bhkPhysicsSystem *const &);
template unsigned int BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Add(hknpBody const *&&);
template unsigned int BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, MaterialData const &, unsigned short const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template AVLevel & BSTArray<AVLevel, BSScrapArrayAllocator>::GetLast();
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<MaterialData>::Hash(MaterialData const &) const;
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::Insert(unsigned int, AVLevel const &);
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(MaterialData const &, unsigned short const &);
template MaterialData const & BSTScatterTableDefaultKVStorage<MaterialData, unsigned short>::QKey() const;
template MaterialData const & BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, unsigned int, BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QSize() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<MaterialData, unsigned short, BSTDefaultScrapScatterTable<MaterialData, unsigned short>>>::QSize() const;
template unsigned int BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTScrapSet<unsigned int>::QSize() const;
template unsigned int BSTBTreePolicy<unsigned int, unsigned int, BSTScrapSet<unsigned int>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QSizeImpl() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template unsigned short const & BSTScatterTableDefaultKVStorage<MaterialData, unsigned short>::QValue() const;
template unsigned short const & BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<AVLevel, BSScrapArrayAllocator>::RemoveLast();
template void * BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<MaterialData, unsigned short>::SetValue(unsigned short const &);
template void BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>::SetValue(unsigned short const &);
template void hkArrayBase<hknpShapeInstance>::_pushBack(hkMemoryAllocator &, hknpShapeInstance const &);
template hkResult hkArrayBase<hknpBSMaterial>::_reserve(hkMemoryAllocator &, int);
template BSTArrayIterator<bhkPhysicsSystem *> BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::begin();
template hknpBodyCinfo const * hkArrayBase<hknpBodyCinfo>::begin() const;
template BSTArrayIterator<bhkPhysicsSystem *> BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::end();
template hknpBodyCinfo const * hkArrayBase<hknpBodyCinfo>::end() const;
template int hkArrayBase<hknpBSMaterial>::getSize() const;
template hkBool hkArrayBase<hkGeometry::Triangle>::isEmpty() const;
template void hkArray<hknpShapeInstance, hkContainerHeapAllocator>::pushBack(hknpShapeInstance const &);

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<MaterialData, unsigned short, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif
