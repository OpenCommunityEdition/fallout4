// The inline functions and templates of headers that the original's compiler wrote out for Interactions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationgraphchannel.h"
#include "bscore/bstarray.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/interactions.h"
#include "game/ai/refrinteraction.h"

template BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MountInteraction *);
template BSTSmartPointer<SyncQueueObj, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MountInteraction *);
template AutoRegisterCreator<MountInteraction, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::AutoRegisterCreator<MountInteraction, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>(RefrInteraction::INTERACT_METHOD const &);
template AutoRegisterFactory<BSTDerivedCreator<MountInteraction, RefrInteraction>, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::AutoRegisterFactory<BSTDerivedCreator<MountInteraction, RefrInteraction>, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>(RefrInteraction::INTERACT_METHOD const &);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTDerivedCreator<MountInteraction, RefrInteraction>::BSTDerivedCreator();
template AutoRegisterCreator<MountInteraction, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::~AutoRegisterCreator<MountInteraction, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>();
template AutoRegisterFactory<BSTDerivedCreator<MountInteraction, RefrInteraction>, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>::~AutoRegisterFactory<BSTDerivedCreator<MountInteraction, RefrInteraction>, BSTCreateFactoryManager<RefrInteraction::INTERACT_METHOD, RefrInteraction, 2>>();
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::~BSTArray();
template BSTDerivedCreator<MountInteraction, RefrInteraction>::~BSTDerivedCreator();
template MountInteraction * BSTSmartPointerIntrusiveRefCount<MountInteraction>::Acquire(MountInteraction *);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Clear(bool);
template RefrInteraction * BSTDerivedCreator<MountInteraction, RefrInteraction>::Create() const;
template void BSTDerivedCreator<MountInteraction, RefrInteraction>::Destroy(RefrInteraction const *) const;
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);

#ifdef BETAVERSION
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::QAllocSize() const;
#endif
