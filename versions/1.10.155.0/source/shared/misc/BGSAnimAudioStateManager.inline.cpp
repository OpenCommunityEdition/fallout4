// The inline functions and templates of headers that the original's compiler wrote out for BGSAnimAudioStateManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSAutoLock<BSSpinLock, ::BSAutoLockDefaultPolicy>::BSAutoLock(BSSpinLock *);
template BSTArrayConstIterator<EquippedItem>::BSTArrayConstIterator(EquippedItem const *);
template BSTArrayConstIterator<EquippedItem>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<EquippedItem>::operator!=(BSTArrayConstIterator<EquippedItem> const &) const;
template TESObjectWEAP * BGSObjectInstanceT<TESObjectWEAP>::operator->() const;
template EquippedItem const & BSTArrayConstIterator<EquippedItem>::operator*() const;
template BSTArrayConstIterator<EquippedItem> & BSTArrayConstIterator<EquippedItem>::operator++();
template TESObjectWEAP * BGSObjectInstanceT<TESObjectWEAP>::QObject() const;
template struct Emit<const BGSObjectInstanceT<TESObjectWEAP> & (EquippedWeapon::*)() const, &EquippedWeapon::QWeapon>;
template BSTArrayConstIterator<EquippedItem> BSTArray<EquippedItem, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<EquippedItem> BSTArray<EquippedItem, BSTArrayHeapAllocator>::end() const;
