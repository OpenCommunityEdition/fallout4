// The inline functions and templates of headers that the original's compiler wrote out for BSGFxShaderFXTarget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) UIShaderColors;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsshader/uishaderfxinfo.h"

template void BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ApplyColorUpdateEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ApplyColorUpdateEvent> *const &);
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<ApplyColorUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ApplyColorUpdateEvent> *, BSTEventSink<ApplyColorUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ApplyColorUpdateEvent> *>(BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ApplyColorUpdateEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ApplyColorUpdateEvent> *, BSTEventSink<ApplyColorUpdateEvent> *> const &);
template unsigned int Find<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ApplyColorUpdateEvent> *>(BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ApplyColorUpdateEvent> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<ApplyColorUpdateEvent> *, ArrayEqualFunctor<BSTEventSink<ApplyColorUpdateEvent> *, BSTEventSink<ApplyColorUpdateEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ApplyColorUpdateEvent> *>(BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ApplyColorUpdateEvent> *const &, ArrayEqualFunctor<BSTEventSink<ApplyColorUpdateEvent> *, BSTEventSink<ApplyColorUpdateEvent> *> const &);
template bool IsInArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator, BSTEventSink<ApplyColorUpdateEvent> *>(BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ApplyColorUpdateEvent> *const &);
template void BSTGlobalEvent::Notify<ApplyColorUpdateEvent>(ApplyColorUpdateEvent const &);
template void BSTGlobalEvent::RegisterSink<ApplyColorUpdateEvent>(BSTEventSink<ApplyColorUpdateEvent> *);
template void BSTGlobalEvent::UnregisterSink<ApplyColorUpdateEvent>(BSTEventSink<ApplyColorUpdateEvent> *);
template BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<ApplyColorUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<ApplyColorUpdateEvent> *const *);
template BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *>::BSTArrayIterator(BSTEventSink<ApplyColorUpdateEvent> **);
template BSTEventSource<ApplyColorUpdateEvent>::BSTEventSource<ApplyColorUpdateEvent>();
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>();
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSGFxShaderFXTarget::ShaderFXBounds *, BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<ApplyColorUpdateEvent> *>::~BSTArrayConstIterator<BSTEventSink<ApplyColorUpdateEvent> *>();
template BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *>::~BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *>();
template BSTEventSink<ApplyColorUpdateEvent>::~BSTEventSink<ApplyColorUpdateEvent>();
template BSTEventSource<ApplyColorUpdateEvent>::~BSTEventSource<ApplyColorUpdateEvent>();
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>();
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::~EventSource<ApplyColorUpdateEvent>();
template bool BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ApplyColorUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ApplyColorUpdateEvent> *> const &) const;
template bool BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<ApplyColorUpdateEvent> *const & BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ApplyColorUpdateEvent> *& BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *>::operator*() const;
template BSGFxShaderFXTarget::ShaderFXBounds & BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *> & BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *>::operator++();
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSTEventSink<ApplyColorUpdateEvent> *, BSTEventSink<ApplyColorUpdateEvent> *>::operator()(BSTEventSink<ApplyColorUpdateEvent> *const &, BSTEventSink<ApplyColorUpdateEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ApplyColorUpdateEvent> *const &);
template unsigned int BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>::Destroy(BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> *);
template void BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::End() const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<ApplyColorUpdateEvent>::Notify(ApplyColorUpdateEvent const &);
template char const * BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSGFxShaderFXTarget::ShaderFXBounds const * BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>::QBuffer();
template bool BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>>>>::QInstancePtr();
template unsigned int BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTEventSource<ApplyColorUpdateEvent>::RegisterSink(BSTEventSink<ApplyColorUpdateEvent> *);
template void BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTEventSource<ApplyColorUpdateEvent>::UnregisterSink(BSTEventSink<ApplyColorUpdateEvent> *);
template BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *> BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<ApplyColorUpdateEvent> *> BSTArray<BSTEventSink<ApplyColorUpdateEvent> *, BSTArrayHeapAllocator>::end();
template BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGFxShaderFXTarget::ShaderFXBounds, BSTObjectArenaScrapAlloc, 32>::end() const;
