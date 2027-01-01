// The inline functions and templates of headers that the original's compiler wrote out for BGSAIWorldLocationPrimitive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgsaiworldlocation.h"
#include "shared/ai/bgsaiworldlocationprimitive.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/extradata/extradatalist.h"
#include "shared/pathfinding/pathing/pathfind.h"

template BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy>::BSAutoLock(BSReadWriteLock &);
template BSAutoLockWriteLockPolicy<BSReadWriteLock>::BSAutoLockWriteLockPolicy<BSReadWriteLock>();
template BSUntypedPointerHandle<21, 5>::BSUntypedPointerHandle<21, 5>();
template BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy>::~BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy>();
template BSAutoLockWriteLockPolicy<BSReadWriteLock>::~BSAutoLockWriteLockPolicy<BSReadWriteLock>();
template bool BSUntypedPointerHandle<21, 5>::operator==(BSUntypedPointerHandle<21, 5> const &) const;
template ExtraDataList * BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IncrementAge();
template bool BSUntypedPointerHandle<21, 5>::IsBitwiseNull() const;
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IsInUse() const;
template bool BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::IsValid(unsigned int) const;
template void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Lock(BSReadWriteLock &);
template unsigned int BSUntypedPointerHandle<21, 5>::QAge() const;
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::QAge() const;
template unsigned int BSUntypedPointerHandle<21, 5>::QIndex() const;
template Pathing & BSTSingletonSDM<Pathing, BSTSingletonSDMOpStaticBuffer>::QInstance();
template Pathing & BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::QInstance();
template Pathing *& BSTSingletonSDMBase<BSTSDMTraits<Pathing, BSTSingletonSDMOpStaticBuffer<Pathing>>>::QInstancePtr();
template unsigned int BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::QNextFreeEntry() const;
template BSFixedString const & BGSTypedItem<BGSAIWorldLocationPrimitive, BGSAIWorldLocation>::QType() const;
template void BSUntypedPointerHandle<21, 5>::Set(unsigned int, unsigned int);
template void BSUntypedPointerHandle<21, 5>::SetBitwiseNull();
template void BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry::SetInUse();
template void BSAutoLockWriteLockPolicy<BSReadWriteLock>::Unlock(BSReadWriteLock &);
