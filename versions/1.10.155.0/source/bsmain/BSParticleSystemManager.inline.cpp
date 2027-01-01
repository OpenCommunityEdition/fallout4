// The inline functions and templates of headers that the original's compiler wrote out for BSParticleSystemManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSParticleSystemManager;
class __declspec(dllexport) NiParticles;
class __declspec(dllexport) BSMasterParticleSystem;
class __declspec(dllexport) BSPSysMultiTargetEmitterCtlr;
class __declspec(dllexport) NiParticleSystem;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsparticlesystemmanager.h"
#include "bsmain/bspsysmultitargetemitterctlr.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsvaluenode.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "gamebryo/corelibs/nimain/niparticles.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"

template void ClearArray<BSParticleSystemManager::QueuedMPS, BSTArrayHeapAllocator>(BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::ConstructItems<BSParticleSystemManager::QueuedMPS *const &>(unsigned int, unsigned int, BSParticleSystemManager::QueuedMPS *const &);
template BSContainer::ForEachResult BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSParticleSystemManager::QueuedMPS>>(BSContainer::ArrayElementDeleter<BSParticleSystemManager::QueuedMPS> &);
template BSContainer::ArrayElementDeleter<BSParticleSystemManager::QueuedMPS>::ArrayElementDeleter();
template BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSParticleSystemManager::QueuedMPS *>::BSTArrayConstIterator(BSParticleSystemManager::QueuedMPS *const *);
template BSTArrayIterator<BSParticleSystemManager::QueuedMPS *>::BSTArrayIterator(BSParticleSystemManager::QueuedMPS **);
template NiPointer<BSParticleSystemManager>::NiPointer();
template NiPointer<BSValueNode>::NiPointer(BSValueNode *);
template BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSParticleSystemManager::QueuedMPS *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSParticleSystemManager::QueuedMPS *>::~BSTArrayIterator();
template NiPointer<BSParticleSystemManager>::~NiPointer();
template NiPointer<BSValueNode>::~NiPointer();
template bool BSTArrayConstIterator<BSParticleSystemManager::QueuedMPS *>::operator!=(BSTArrayConstIterator<BSParticleSystemManager::QueuedMPS *> const &) const;
template BSParticleSystemManager::QueuedMPS *& BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSValueNode * NiPointer<BSValueNode>::operator->() const;
template BSParticleSystemManager::QueuedMPS *& BSTArrayIterator<BSParticleSystemManager::QueuedMPS *>::operator*() const;
template BSTArrayIterator<BSParticleSystemManager::QueuedMPS *> & BSTArrayIterator<BSParticleSystemManager::QueuedMPS *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSParticleSystemManager::QueuedMPS>::operator()(BSParticleSystemManager::QueuedMPS *);
template BSValueNode * NiPointer<BSValueNode>::Acquire(BSValueNode *);
template unsigned int BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::Add(BSParticleSystemManager::QueuedMPS *const &);
template unsigned int BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiParticles *const & BSTArray<NiParticles *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template void BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void NiPointer<BSValueNode>::Release(BSValueNode *);
template void BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<BSParticleSystemManager::QueuedMPS *> BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSParticleSystemManager::QueuedMPS *> BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator>::end();
