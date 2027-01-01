// The inline functions and templates of headers that the original's compiler wrote out for bhkMigrationUtilFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) bhkShapeCollection;
class __declspec(dllexport) bhkRigidBody;
class __declspec(dllexport) NiAVObject;
class __declspec(dllexport) hkpCdBody;
#endif

#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "bshavokmigration/bhkmigrationutilfunctions.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#endif

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

#ifdef BETAVERSION
template void BSTArray<AVLevel, BSScrapArrayAllocator>::ConstructItems<AVLevel const &>(unsigned int, unsigned int, AVLevel const &);
template void hkArrayUtil::constructWithCopy<hkpRigidBody *>(hkpRigidBody **, int, hkpRigidBody *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkpRigidBody const *>(hkpRigidBody const **, int, hkpRigidBody const *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkpShapeShrinker::ShapePair>(hkpShapeShrinker::ShapePair *, int, hkTrait::TraitBool<0>);
#ifndef BETAVERSION
template hkpConstraintRuntime * hkAddByteOffset<hkpConstraintRuntime>(hkpConstraintRuntime *, __int64);
#endif
template BSScrapArray<AVLevel>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<AVLevel, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template NiPointer<bhkRigidBody>::NiPointer(bhkRigidBody *);
template NiPointer<bhkShape>::NiPointer(bhkShape *);
template NiPointer<bhkShape>::NiPointer();
template hkArray<hkpShapeShrinker::ShapePair, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkpShapeShrinker::ShapePair>::hkArrayBase();
template hkRefPtr<hkpShape>::hkRefPtr(hkpShape *);
template hkRefPtr<hkpShape>::hkRefPtr();
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(ShapeShrinkInfo *, BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<AVLevel, BSScrapArrayAllocator>::~BSTArray();
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template NiPointer<bhkRigidBody>::~NiPointer();
template NiPointer<bhkShape>::~NiPointer();
template hkArray<hkpShapeShrinker::ShapePair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkpShapeShrinker::ShapePair>::~hkArrayBase();
template hkRefPtr<hkpShape>::~hkRefPtr();
template NiPointer<bhkShape> & NiPointer<bhkShape>::operator=(NiPointer<bhkShape> const &);
template NiPointer<bhkShape> & NiPointer<bhkShape>::operator=(bhkShape *);
template void hkRefPtr<hkpShape>::operator=(hkRefPtr<hkpShape> const &);
template void hkRefPtr<hkpShape>::operator=(hkpShape *);
template bool NiPointer<bhkShape>::operator==(bhkShape *) const;
template bool BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template struct EmitConversion<hkRefPtr<hkpShape>, hkpShape *>;
template bhkShape * NiPointer<bhkShape>::operator->() const;
template ShapeShrinkInfo & BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bhkRigidBody * NiPointer<bhkRigidBody>::Acquire(bhkRigidBody *);
template bhkShape * NiPointer<bhkShape>::Acquire(bhkShape *);
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<AVLevel, BSScrapArrayAllocator>::Clear(bool);
template void BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::End() const;
template AVLevel & BSTArray<AVLevel, BSScrapArrayAllocator>::GetLast();
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::Insert(unsigned int, AVLevel const &);
template bool BSTArray<AVLevel, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template char const * BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Page const *);
template ShapeShrinkInfo const * BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void NiPointer<bhkRigidBody>::Release(bhkRigidBody *);
template void NiPointer<bhkShape>::Release(bhkShape *);
template void BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::RemoveLast();
template void * BSTObjectArena<ShapeShrinkInfo, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void hkArrayBase<hkpShapeShrinker::ShapePair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkpRigidBody *>::_pushBack(hkMemoryAllocator &, hkpRigidBody *const &);
template void hkArrayBase<hkpRigidBody const *>::_pushBack(hkMemoryAllocator &, hkpRigidBody const *const &);
template hkpShapeShrinker::ShapePair * hkArrayBase<hkpShapeShrinker::ShapePair>::begin();
template void hkArrayBase<hkpShapeShrinker::ShapePair>::clear();
template void hkArray<hkpShapeShrinker::ShapePair, hkContainerHeapAllocator>::clearAndDeallocate();
template hkpShapeShrinker::ShapePair * hkArrayBase<hkpShapeShrinker::ShapePair>::end();
template int hkArrayBase<hkpRigidBody const *>::getCapacity() const;
template int hkArrayBase<hkpShapeShrinker::ShapePair>::getCapacity() const;
template hkBool hkArrayBase<hkpShapeShrinker::ShapePair>::isEmpty() const;
template void hkArray<hkpRigidBody *, hkContainerHeapAllocator>::pushBack(hkpRigidBody *const &);
template void hkArray<hkpRigidBody const *, hkContainerHeapAllocator>::pushBack(hkpRigidBody const *const &);
template hkpShape * hkRefPtr<hkpShape>::val() const;
#endif
