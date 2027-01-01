// The inline functions and templates of headers that the original's compiler wrote out for bhkCharProxyController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) bhkCharacterProxy;
class __declspec(dllexport) bhkNonSupportContactEvent;
class __declspec(dllexport) hknpCharacterProxyListener;
class __declspec(dllexport) bhkCharProxyController;
class __declspec(dllexport) bhkICharOrientationController;
class __declspec(dllexport) bhkCharacterController;
class __declspec(dllexport) bhkCharacterControllerCinfo;
class __declspec(dllexport) bhkCharProxyControllerCinfo;
class __declspec(dllexport) hknpBSCharacterProxy;
class __declspec(dllexport) hkContactPoint;
class __declspec(dllexport) hknpCharacterContext;
class __declspec(dllexport) hknpCharacterProxy;
class __declspec(dllexport) hkSimdFloat32;
class __declspec(dllexport) bhkCharacterPointCollector;

#include <new>
#include <xmmintrin.h>
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bshavok/bhkcharactercollisionhandler.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhkcharacterpointcollector.h"
#include "bshavok/bhkcharacterproxy.h"
#include "bshavok/bhkcharproxycontroller.h"
#include "bshavok/bhkcharproxymanager.h"
#include "bshavok/bhkconvert.h"
#include "bshavok/bhkicharorientationcontroller.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/physics/contactpoint/hkcontactpoint.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxylistener.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharactercontext.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template void AllocateSufficient<hknpBody const *, BSScrapArrayAllocator>(BSTArray<hknpBody const *, BSScrapArrayAllocator> &, unsigned int);
template void BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<bhkNonSupportContactEvent> *const &>(unsigned int, unsigned int, BSTEventSink<bhkNonSupportContactEvent> *const &);
template void BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::ConstructItems<bhkCharProxyController *const &>(unsigned int, unsigned int, bhkCharProxyController *const &);
template void BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharProxyManager::AddDynamicBodyContactCmd const &>(unsigned int, unsigned int, bhkCharProxyManager::AddDynamicBodyContactCmd const &);
template void BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharProxyManager::DeferredHkObjectInteractionsCmd const &>(unsigned int, unsigned int, bhkCharProxyManager::DeferredHkObjectInteractionsCmd const &);
template void BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharProxyManager::HandleBumpedCharacterCmd const &>(unsigned int, unsigned int, bhkCharProxyManager::HandleBumpedCharacterCmd const &);
template void BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<bhkCharProxyManager::TriggerVolumeEventCmd const &>(unsigned int, unsigned int, bhkCharProxyManager::TriggerVolumeEventCmd const &);
template unsigned int Find<BSTEventSink<bhkNonSupportContactEvent> *, ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent> *, BSTEventSink<bhkNonSupportContactEvent> *>, BSTArrayHeapAllocator, BSTEventSink<bhkNonSupportContactEvent> *>(BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<bhkNonSupportContactEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent> *, BSTEventSink<bhkNonSupportContactEvent> *> const &);
template unsigned int Find<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator, BSTEventSink<bhkNonSupportContactEvent> *>(BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<bhkNonSupportContactEvent> *const &);
template unsigned int Find<bhkCharProxyController *, ArrayEqualFunctor<bhkCharProxyController *, bhkCharProxyController *>, BSTSmallArrayHeapAllocator<160>, bhkCharProxyController *>(BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>> const &, bhkCharProxyController *const &, unsigned int, ArrayEqualFunctor<bhkCharProxyController *, bhkCharProxyController *> const &);
template bool IsInArray<BSTEventSink<bhkNonSupportContactEvent> *, ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent> *, BSTEventSink<bhkNonSupportContactEvent> *>, BSTArrayHeapAllocator, BSTEventSink<bhkNonSupportContactEvent> *>(BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<bhkNonSupportContactEvent> *const &, ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent> *, BSTEventSink<bhkNonSupportContactEvent> *> const &);
template bool IsInArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator, BSTEventSink<bhkNonSupportContactEvent> *>(BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<bhkNonSupportContactEvent> *const &);
template bool RemoveFirstEqualFast<bhkCharProxyController *, ArrayEqualFunctor<bhkCharProxyController *, bhkCharProxyController *>, BSTSmallArrayHeapAllocator<160>, bhkCharProxyController *>(BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>> &, bhkCharProxyController *const &, ArrayEqualFunctor<bhkCharProxyController *, bhkCharProxyController *> const &);
template bool RemoveFirstEqualFast<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>, bhkCharProxyController *>(BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>> &, bhkCharProxyController *const &);
template hkVector4f const & hkVector4f::getConstant<43>();
template BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<160> *);
template BSTArrayConstIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *>::BSTArrayConstIterator(BSTEventSink<bhkCharacterMoveFinishEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<bhkNonSupportContactEvent> *>::BSTArrayConstIterator(BSTEventSink<bhkNonSupportContactEvent> *const *);
template BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd>::BSTArrayConstIterator(bhkCharProxyManager::AddDynamicBodyContactCmd const *);
template BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd>::BSTArrayConstIterator(bhkCharProxyManager::DeferredHkObjectInteractionsCmd const *);
template BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd>::BSTArrayConstIterator(bhkCharProxyManager::HandleBumpedCharacterCmd const *);
template BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds>::BSTArrayConstIterator(bhkCharProxyManager::ThreadLocalCharRBDeferredCmds const *);
template BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd>::BSTArrayConstIterator(bhkCharProxyManager::TriggerVolumeEventCmd const *);
template BSTArrayIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *>::BSTArrayIterator(BSTEventSink<bhkCharacterMoveFinishEvent> **);
template BSTArrayIterator<BSTEventSink<bhkNonSupportContactEvent> *>::BSTArrayIterator(BSTEventSink<bhkNonSupportContactEvent> **);
template BSTSmallArray<bhkCharProxyController *, 20>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<160>::BSTSmallArrayHeapAllocator();
template NiPointer<bhkCharProxyController>::NiPointer();
template hkArray<hknpCharacterProxy::ObjectInteraction, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hknpCharacterProxy::ObjectInteraction>::hkArrayBase();
template BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<bhkNonSupportContactEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds>::~BSTArrayConstIterator();
template BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<bhkNonSupportContactEvent> *>::~BSTArrayIterator();
template NiPointer<bhkCharProxyController> & NiPointer<bhkCharProxyController>::operator=(bhkCharProxyController *);
template bool BSTArrayConstIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<bhkNonSupportContactEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<bhkNonSupportContactEvent> *> const &) const;
template bool BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd>::operator!=(BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd> const &) const;
template bool BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd>::operator!=(BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd> const &) const;
template bool BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd>::operator!=(BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd> const &) const;
template bool BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds>::operator!=(BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds> const &) const;
template bool BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd>::operator!=(BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd> const &) const;
template BSTEventSink<bhkNonSupportContactEvent> *const & BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bhkCharProxyController *& BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::operator[](unsigned int);
template bhkCharProxyController *const & BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::operator[](unsigned int) const;
template bhkCharProxyManager::DeferredHkObjectInteractionsCmd & BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::operator[](unsigned int);
template NiPointer<bhkCharProxyController> & BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::operator[](unsigned int);
template bhkCharProxyManager::AddDynamicBodyContactCmd const & BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd>::operator*() const;
template bhkCharProxyManager::DeferredHkObjectInteractionsCmd const & BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd>::operator*() const;
template bhkCharProxyManager::HandleBumpedCharacterCmd const & BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd>::operator*() const;
template bhkCharProxyManager::ThreadLocalCharRBDeferredCmds const & BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds>::operator*() const;
template bhkCharProxyManager::TriggerVolumeEventCmd const & BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd>::operator*() const;
template BSTEventSink<bhkCharacterMoveFinishEvent> *& BSTArrayIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *>::operator*() const;
template BSTEventSink<bhkNonSupportContactEvent> *& BSTArrayIterator<BSTEventSink<bhkNonSupportContactEvent> *>::operator*() const;
template BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd> & BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd>::operator++();
template BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd> & BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd>::operator++();
template BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd> & BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd>::operator++();
template BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds> & BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds>::operator++();
template BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd> & BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd>::operator++();
template BSTArrayIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *> & BSTArrayIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<bhkNonSupportContactEvent> *> & BSTArrayIterator<BSTEventSink<bhkNonSupportContactEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<bhkNonSupportContactEvent> *, BSTEventSink<bhkNonSupportContactEvent> *>::operator()(BSTEventSink<bhkNonSupportContactEvent> *const &, BSTEventSink<bhkNonSupportContactEvent> *const &) const;
template bool ArrayEqualFunctor<bhkCharProxyController *, bhkCharProxyController *>::operator()(bhkCharProxyController *const &, bhkCharProxyController *const &) const;
template unsigned int BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<bhkNonSupportContactEvent> *const &);
template unsigned int BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::Add(bhkCharProxyController *const &);
template unsigned int BSTArray<hknpBody const *, BSScrapArrayAllocator>::Add(hknpBody const *&&);
template unsigned int BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharProxyManager::AddDynamicBodyContactCmd const &);
template unsigned int BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharProxyManager::DeferredHkObjectInteractionsCmd const &);
template unsigned int BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharProxyManager::HandleBumpedCharacterCmd const &);
template unsigned int BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(bhkCharProxyManager::TriggerVolumeEventCmd const &);
template unsigned int BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::AddUninitialized();
template unsigned int BSTArray<hknpBody const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template unsigned int BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<160>::Allocate(unsigned int, unsigned int);
template void BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::Clear(bool);
template void BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<160>::Deallocate();
template void BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<bhkCharacterMoveFinishEvent>::Notify(bhkCharacterMoveFinishEvent const &);
template void BSTEventSource<bhkNonSupportContactEvent>::Notify(bhkNonSupportContactEvent const &);
template unsigned int BSTArray<hknpBody const *, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<160>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<160>::QBuffer();
template void const * BSTSmallArrayHeapAllocator<160>::QBuffer() const;
template bool BSTSingletonExplicit<bhkCharacterCollisionHandler>::QInitialized();
template bhkCharacterCollisionHandler & BSTSingletonExplicit<bhkCharacterCollisionHandler>::QInstance();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<160>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTEventSource<bhkNonSupportContactEvent>::RegisterSink(BSTEventSink<bhkNonSupportContactEvent> *);
template void BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<160>>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<hknpBody const *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<NiPointer<bhkCharProxyController>, BSScrapArrayAllocator>::SetSize(unsigned int);
template void BSTEventSource<bhkNonSupportContactEvent>::UnregisterSink(BSTEventSink<bhkNonSupportContactEvent> *);
template BSTArrayIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *> BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<bhkNonSupportContactEvent> *> BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd> BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd> BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd> BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds> BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd> BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::begin() const;
template BSTArrayIterator<BSTEventSink<bhkCharacterMoveFinishEvent> *> BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<bhkNonSupportContactEvent> *> BSTArray<BSTEventSink<bhkNonSupportContactEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<bhkCharProxyManager::AddDynamicBodyContactCmd> BSTArray<bhkCharProxyManager::AddDynamicBodyContactCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template BSTArrayConstIterator<bhkCharProxyManager::DeferredHkObjectInteractionsCmd> BSTArray<bhkCharProxyManager::DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template BSTArrayConstIterator<bhkCharProxyManager::HandleBumpedCharacterCmd> BSTArray<bhkCharProxyManager::HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template BSTArrayConstIterator<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds> BSTArray<bhkCharProxyManager::ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template BSTArrayConstIterator<bhkCharProxyManager::TriggerVolumeEventCmd> BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::end() const;
template struct Emit<const hkArray<hknpCharacterProxy::Contact, hkContainerHeapAllocator> & (hknpCharacterProxy::*)() const, &hknpCharacterProxy::getManifold>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) bhkCharProxyManager::DeferredHkObjectInteractionsCmd(); }
#pragma inline_depth()
