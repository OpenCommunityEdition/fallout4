// The inline functions and templates of headers that the original's compiler wrote out for BGSActorBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/eventhandlers/bgsgamescriptpathingcallbackmgr.h"
#include "shared/tesforms/character/bgsequipslot.h"

template BSScrapArray<BGSEquipSlot const *>::BSScrapArray<BGSEquipSlot const *>();
template BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BGSEquipSlot const *>::BSTArrayConstIterator(BGSEquipSlot const *const *);
template BSTArrayIterator<BGSEquipSlot const *>::BSTArrayIterator(BGSEquipSlot const **);
template BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::~BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BGSEquipSlot const *>::~BSTArrayConstIterator<BGSEquipSlot const *>();
template BSTArrayIterator<BGSEquipSlot const *>::~BSTArrayIterator<BGSEquipSlot const *>();
template BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<GameScript::DelayFunctor, BSTSmartPointerIntrusiveRefCount> &&);
template bool BSTArrayConstIterator<BGSEquipSlot const *>::operator!=(BSTArrayConstIterator<BGSEquipSlot const *> const &) const;
template BGSEquipSlot const *& BSTArrayIterator<BGSEquipSlot const *>::operator*() const;
template BSTArrayIterator<BGSEquipSlot const *> & BSTArrayIterator<BGSEquipSlot const *>::operator++();
template void BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>::Destroy(GameScript::PathingCallbackMgr *);
template void BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<GameScript::PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<GameScript::PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer<GameScript::PathingCallbackMgr>>>::KillSDM();
template BSTArrayIterator<BGSEquipSlot const *> BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BGSEquipSlot const *> BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::end();
