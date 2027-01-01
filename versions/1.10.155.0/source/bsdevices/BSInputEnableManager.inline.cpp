// The inline functions and templates of headers that the original's compiler wrote out for BSInputEnableManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSInputEnableLayer;
class __declspec(dllexport) InputEnableLayerDestroyedEvent;
class __declspec(dllexport) OtherEventEnabledEvent;
class __declspec(dllexport) UserEventEnabledEvent;

#include <new>
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<InputEnableLayerDestroyedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<InputEnableLayerDestroyedEvent> *const &);
template void BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<OtherEventEnabledEvent> *const &>(unsigned int, unsigned int, BSTEventSink<OtherEventEnabledEvent> *const &);
template void BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<UserEventEnabledEvent> *const &>(unsigned int, unsigned int, BSTEventSink<UserEventEnabledEvent> *const &);
template unsigned int Find<BSTEventSink<InputEnableLayerDestroyedEvent> *, ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTEventSink<InputEnableLayerDestroyedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InputEnableLayerDestroyedEvent> *>(BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InputEnableLayerDestroyedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTEventSink<InputEnableLayerDestroyedEvent> *> const &);
template unsigned int Find<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InputEnableLayerDestroyedEvent> *>(BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InputEnableLayerDestroyedEvent> *const &);
template unsigned int Find<BSTEventSink<OtherEventEnabledEvent> *, ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent> *, BSTEventSink<OtherEventEnabledEvent> *>, BSTArrayHeapAllocator, BSTEventSink<OtherEventEnabledEvent> *>(BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<OtherEventEnabledEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent> *, BSTEventSink<OtherEventEnabledEvent> *> const &);
template unsigned int Find<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator, BSTEventSink<OtherEventEnabledEvent> *>(BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<OtherEventEnabledEvent> *const &);
template unsigned int Find<BSTEventSink<UserEventEnabledEvent> *, ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent> *, BSTEventSink<UserEventEnabledEvent> *>, BSTArrayHeapAllocator, BSTEventSink<UserEventEnabledEvent> *>(BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UserEventEnabledEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent> *, BSTEventSink<UserEventEnabledEvent> *> const &);
template unsigned int Find<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator, BSTEventSink<UserEventEnabledEvent> *>(BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UserEventEnabledEvent> *const &);
template bool IsInArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTEventSink<InputEnableLayerDestroyedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<InputEnableLayerDestroyedEvent> *>(BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InputEnableLayerDestroyedEvent> *const &, ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTEventSink<InputEnableLayerDestroyedEvent> *> const &);
template bool IsInArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator, BSTEventSink<InputEnableLayerDestroyedEvent> *>(BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<InputEnableLayerDestroyedEvent> *const &);
template bool IsInArray<BSTEventSink<OtherEventEnabledEvent> *, ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent> *, BSTEventSink<OtherEventEnabledEvent> *>, BSTArrayHeapAllocator, BSTEventSink<OtherEventEnabledEvent> *>(BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<OtherEventEnabledEvent> *const &, ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent> *, BSTEventSink<OtherEventEnabledEvent> *> const &);
template bool IsInArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator, BSTEventSink<OtherEventEnabledEvent> *>(BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<OtherEventEnabledEvent> *const &);
template bool IsInArray<BSTEventSink<UserEventEnabledEvent> *, ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent> *, BSTEventSink<UserEventEnabledEvent> *>, BSTArrayHeapAllocator, BSTEventSink<UserEventEnabledEvent> *>(BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UserEventEnabledEvent> *const &, ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent> *, BSTEventSink<UserEventEnabledEvent> *> const &);
template bool IsInArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator, BSTEventSink<UserEventEnabledEvent> *>(BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<UserEventEnabledEvent> *const &);
template BSInputEnableManager::ActiveDisableLayerInfo && std::move<BSInputEnableManager::ActiveDisableLayerInfo &>(BSInputEnableManager::ActiveDisableLayerInfo &);
template BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSFixedString, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *>::BSTArrayConstIterator(BSTEventSink<InputEnableLayerDestroyedEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<OtherEventEnabledEvent> *>::BSTArrayConstIterator(BSTEventSink<OtherEventEnabledEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<UserEventEnabledEvent> *>::BSTArrayConstIterator(BSTEventSink<UserEventEnabledEvent> *const *);
template BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *>::BSTArrayIterator(BSTEventSink<InputEnableLayerDestroyedEvent> **);
template BSTArrayIterator<BSTEventSink<OtherEventEnabledEvent> *>::BSTArrayIterator(BSTEventSink<OtherEventEnabledEvent> **);
template BSTArrayIterator<BSTEventSink<UserEventEnabledEvent> *>::BSTArrayIterator(BSTEventSink<UserEventEnabledEvent> **);
template BSTArrayIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTEventSource<InputEnableLayerDestroyedEvent>::BSTEventSource();
template BSTEventSource<OtherEventEnabledEvent>::BSTEventSource();
template BSTEventSource<UserEventEnabledEvent>::BSTEventSource();
template BSTSingletonSDM<BSInputEnableManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSInputEnableManager, BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSInputEnableManager>::BSTSingletonSDMOpStaticBuffer();
template BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArrayConstIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<OtherEventEnabledEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<UserEventEnabledEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<OtherEventEnabledEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<UserEventEnabledEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<OtherEventEnabledEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<OtherEventEnabledEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<UserEventEnabledEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<UserEventEnabledEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTEventSink<InputEnableLayerDestroyedEvent> *const & BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<OtherEventEnabledEvent> *const & BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<UserEventEnabledEvent> *const & BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSInputEnableManager::EnableLayer & BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSInputEnableManager::EnableLayer const & BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTEventSink<InputEnableLayerDestroyedEvent> *& BSTArrayIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *>::operator*() const;
template BSTEventSink<OtherEventEnabledEvent> *& BSTArrayIterator<BSTEventSink<OtherEventEnabledEvent> *>::operator*() const;
template BSTEventSink<UserEventEnabledEvent> *& BSTArrayIterator<BSTEventSink<UserEventEnabledEvent> *>::operator*() const;
template BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *> & BSTArrayIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<OtherEventEnabledEvent> *> & BSTArrayIterator<BSTEventSink<OtherEventEnabledEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<UserEventEnabledEvent> *> & BSTArrayIterator<BSTEventSink<UserEventEnabledEvent> *>::operator++();
template BSTArrayIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTEventSink<InputEnableLayerDestroyedEvent> *>::operator()(BSTEventSink<InputEnableLayerDestroyedEvent> *const &, BSTEventSink<InputEnableLayerDestroyedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<OtherEventEnabledEvent> *, BSTEventSink<OtherEventEnabledEvent> *>::operator()(BSTEventSink<OtherEventEnabledEvent> *const &, BSTEventSink<OtherEventEnabledEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<UserEventEnabledEvent> *, BSTEventSink<UserEventEnabledEvent> *>::operator()(BSTEventSink<UserEventEnabledEvent> *const &, BSTEventSink<UserEventEnabledEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<InputEnableLayerDestroyedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<OtherEventEnabledEvent> *const &);
template unsigned int BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<UserEventEnabledEvent> *const &);
template unsigned int BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>::Add(BSInputEnableManager::ActiveDisableLayerInfo &&);
template unsigned int BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template bool BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSFixedString, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template struct Emit<void (BSInputEnableManager::EnableLayer::*)(unsigned int &, unsigned int &) const, &BSInputEnableManager::EnableLayer::MergeWithFlags>;
template void BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<InputEnableLayerDestroyedEvent>::Notify(InputEnableLayerDestroyedEvent const &);
template void BSTEventSource<OtherEventEnabledEvent>::Notify(OtherEventEnabledEvent const &);
template void BSTEventSource<UserEventEnabledEvent>::Notify(UserEventEnabledEvent const &);
template struct Emit<bool (BSInputEnableManager::EnableLayer::*)(unsigned int) const, &BSInputEnableManager::EnableLayer::OtherFlagsSet>;
template struct Emit<unsigned int (BSInputEnableManager::EnableLayer::*)() const, &BSInputEnableManager::EnableLayer::QInputUserEventFlags>;
template struct Emit<unsigned int (BSInputEnableManager::EnableLayer::*)() const, &BSInputEnableManager::EnableLayer::QOtherInputEventFlags>;
template void BSTEventSource<InputEnableLayerDestroyedEvent>::RegisterSink(BSTEventSink<InputEnableLayerDestroyedEvent> *);
template void BSTEventSource<OtherEventEnabledEvent>::RegisterSink(BSTEventSink<OtherEventEnabledEvent> *);
template void BSTEventSource<UserEventEnabledEvent>::RegisterSink(BSTEventSink<UserEventEnabledEvent> *);
template void BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void * BSTObjectArena<BSInputEnableManager::ActiveDisableLayerInfo, BSTObjectArenaScrapAlloc, 32>::Reserve();
template struct Emit<void (BSInputEnableManager::EnableLayer::*)(), &BSInputEnableManager::EnableLayer::Reset>;
template struct Emit<void (BSInputEnableManager::EnableLayer::*)(unsigned int, bool), &BSInputEnableManager::EnableLayer::SetOtherFlag>;
template bool BSTArray<BSInputEnableManager::EnableLayer, BSTArrayHeapAllocator>::SetSize(unsigned int);
template struct Emit<void (BSInputEnableManager::EnableLayer::*)(unsigned int, bool), &BSInputEnableManager::EnableLayer::SetUserFlag>;
template void BSTEventSource<InputEnableLayerDestroyedEvent>::UnregisterSink(BSTEventSink<InputEnableLayerDestroyedEvent> *);
template void BSTEventSource<OtherEventEnabledEvent>::UnregisterSink(BSTEventSink<OtherEventEnabledEvent> *);
template void BSTEventSource<UserEventEnabledEvent>::UnregisterSink(BSTEventSink<UserEventEnabledEvent> *);
template struct Emit<bool (BSInputEnableManager::EnableLayer::*)(unsigned int) const, &BSInputEnableManager::EnableLayer::UserFlagsSet>;
template BSTArrayIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *> BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<OtherEventEnabledEvent> *> BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<UserEventEnabledEvent> *> BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTEventSink<InputEnableLayerDestroyedEvent> *> BSTArray<BSTEventSink<InputEnableLayerDestroyedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<OtherEventEnabledEvent> *> BSTArray<BSTEventSink<OtherEventEnabledEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<UserEventEnabledEvent> *> BSTArray<BSTEventSink<UserEventEnabledEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSInputEnableLayer, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BSInputEnableManager::EnableLayer(); }
#pragma inline_depth()
