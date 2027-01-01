// The inline functions and templates of headers that the original's compiler wrote out for bhkRagdollPenetrationUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkaNpRagdollRaycastInterface;
class __declspec(dllexport) hkaNpRagdollPenetrationDetector;
class __declspec(dllexport) bhkRagdollPenetrationUtil;

#include <xmmintrin.h>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkragdollpenetrationutil.h"
#include "bsmain/bsnodevisitation.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/animation/physicsbridge/penetration/hkanpragdollpenetrationdetector.h"
#include "havok/source/common/base/container/array/hkarray.h"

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

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
template void BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::ConstructItems<bhkRagdollPenetrationUtil::ConstrainedSystem *const &>(unsigned int, unsigned int, bhkRagdollPenetrationUtil::ConstrainedSystem *const &);
template unsigned int Find<bhkRagdollPenetrationUtil::ConstrainedSystem *, ArrayEqualFunctor<bhkRagdollPenetrationUtil::ConstrainedSystem *, bhkRagdollPenetrationUtil::ConstrainedSystem *>, BSTObjectArenaScrapAlloc, bhkRagdollPenetrationUtil::ConstrainedSystem *, 32>(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32> const &, bhkRagdollPenetrationUtil::ConstrainedSystem *const &, ArrayEqualFunctor<bhkRagdollPenetrationUtil::ConstrainedSystem *, bhkRagdollPenetrationUtil::ConstrainedSystem *> const &);
template unsigned int Find<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, bhkRagdollPenetrationUtil::ConstrainedSystem *, 32>(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32> const &, bhkRagdollPenetrationUtil::ConstrainedSystem *const &);
template unsigned int Find<bhkRagdollSystem *, ArrayEqualFunctor<bhkRagdollSystem *, bhkPhysicsSystem *>, BSTObjectArenaScrapAlloc, bhkPhysicsSystem *, 32>(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32> const &, bhkPhysicsSystem *const &, ArrayEqualFunctor<bhkRagdollSystem *, bhkPhysicsSystem *> const &);
template unsigned int Find<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, bhkPhysicsSystem *, 32>(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32> const &, bhkPhysicsSystem *const &);
template void hkArrayUtil::destruct<hkaNpRagdollPenetrationDetector::BonePenetration>(hkaNpRagdollPenetrationDetector::BonePenetration *, int, hkTrait::TraitBool<0>);
template bhkRagdollSystem *&& std::move<bhkRagdollSystem *&>(bhkRagdollSystem *&);
template BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::BSTArray();
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template NiPointer<bhkRagdollSystem>::NiPointer();
template hkArray<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::hkArrayBase();
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(bhkRagdollPenetrationUtil::ConstrainedSystem **, BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(bhkRagdollSystem **, BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::~BSTArray();
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template NiPointer<bhkRagdollSystem>::~NiPointer();
template hkArray<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::~hkArrayBase();
template NiPointer<bhkRagdollSystem> & NiPointer<bhkRagdollSystem>::operator=(bhkRagdollSystem *);
template bool BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bhkRagdollPenetrationUtil::ConstrainedSystem *& BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::operator[](unsigned int);
template hkaNpRagdollPenetrationDetector::BonePenetration & hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::operator[](int);
template hkaNpRagdollPenetrationDetector::BonePenetrationStatus const & hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::operator[](int) const;
template struct EmitConversion<NiPointer<bhkRagdollSystem>, bhkRagdollSystem *>;
template bhkRagdollSystem * NiPointer<bhkRagdollSystem>::operator->() const;
template bhkRagdollPenetrationUtil::ConstrainedSystem *& BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template bhkRagdollSystem *& BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<bhkRagdollPenetrationUtil::ConstrainedSystem *, bhkRagdollPenetrationUtil::ConstrainedSystem *>::operator()(bhkRagdollPenetrationUtil::ConstrainedSystem *const &, bhkRagdollPenetrationUtil::ConstrainedSystem *const &) const;
template bool ArrayEqualFunctor<bhkRagdollSystem *, bhkPhysicsSystem *>::operator()(bhkRagdollSystem *const &, bhkPhysicsSystem *const &) const;
template bhkRagdollSystem * NiPointer<bhkRagdollSystem>::Acquire(bhkRagdollSystem *);
template unsigned int BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::Add(bhkRagdollPenetrationUtil::ConstrainedSystem *const &);
template unsigned int BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Add(bhkRagdollPenetrationUtil::ConstrainedSystem *const &);
template unsigned int BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Add(NiAVObject *&&);
template unsigned int BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Add(bhkRagdollSystem *&&);
template unsigned int BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::End() const;
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template char const * BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bhkRagdollPenetrationUtil::ConstrainedSystem *const * BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bhkRagdollSystem *const * BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template unsigned int BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void NiPointer<bhkRagdollSystem>::Release(bhkRagdollSystem *);
template void BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void * BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template bool BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::_clearAndDeallocate(hkMemoryAllocator &);
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::clear();
template void hkArray<hkaNpRagdollPenetrationDetector::BonePenetration, hkContainerHeapAllocator>::clearAndDeallocate();
template BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::end() const;
template struct Emit<const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator> & (hkaNpRagdollPenetrationDetector::*)(), &hkaNpRagdollPenetrationDetector::getBoneStatusArray>;
template int hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::getCapacity() const;
template int hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetration>::getSize() const;

#ifdef BETAVERSION
template bool BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTArrayHeapAllocator>(BSTArray<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTArrayHeapAllocator> &) const;
template void BSTObjectArena<bhkRagdollPenetrationUtil::ConstrainedSystem *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
template void BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
