// The inline functions and templates of headers that the original's compiler wrote out for bhkRagdollPenetrationUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bshavok/bhkphysicssystem.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template unsigned int Find<bhkRagdollSystem *, ArrayEqualFunctor<bhkRagdollSystem *, bhkPhysicsSystem *>, BSTObjectArenaScrapAlloc, bhkPhysicsSystem *, 32>(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32> const &, bhkPhysicsSystem *const &, ArrayEqualFunctor<bhkRagdollSystem *, bhkPhysicsSystem *> const &);
template unsigned int Find<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, bhkPhysicsSystem *, 32>(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32> const &, bhkPhysicsSystem *const &);
template bhkRagdollSystem *&& std::move<bhkRagdollSystem *&>(bhkRagdollSystem *&);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>();
template NiPointer<bhkRagdollSystem>::NiPointer<bhkRagdollSystem>();
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(bhkRagdollSystem **, BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>();
template NiPointer<bhkRagdollSystem>::~NiPointer<bhkRagdollSystem>();
template NiPointer<bhkRagdollSystem> & NiPointer<bhkRagdollSystem>::operator=(bhkRagdollSystem *);
template bool BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bhkRagdollSystem * NiPointer<bhkRagdollSystem>::operator->() const;
template bhkRagdollSystem *& BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<bhkRagdollSystem *, bhkPhysicsSystem *>::operator()(bhkRagdollSystem *const &, bhkPhysicsSystem *const &) const;
template bhkRagdollSystem * NiPointer<bhkRagdollSystem>::Acquire(bhkRagdollSystem *);
template unsigned int BSTObjectArena<NiAVObject *, BSTObjectArenaScrapAlloc, 32>::Add(NiAVObject *&&);
template unsigned int BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Add(bhkRagdollSystem *&&);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::End() const;
template char const * BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bhkRagdollSystem *const * BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void NiPointer<bhkRagdollSystem>::Release(bhkRagdollSystem *);
template void BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<bhkRagdollSystem *, BSTObjectArenaScrapAlloc, 32>::end() const;
