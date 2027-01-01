// The inline functions and templates of headers that the original's compiler wrote out for TESObjectDOOR.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) AutoLoadDoorRolloverData;
struct __declspec(dllexport) AutoLoadDoorRolloverEvent;
class __declspec(dllexport) IFadeDoneCallback;
class __declspec(dllexport) ProcessLists;
class __declspec(dllexport) TESObjectDOOR;
class __declspec(dllexport) ActorValue;
class __declspec(dllexport) BGSEncounterZone;

#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "game/ai/processlists.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/uimessagedata.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/world/bgsencounterzone.h"

template void BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<AutoLoadDoorRolloverEvent> *const &>(unsigned int, unsigned int, BSTEventSink<AutoLoadDoorRolloverEvent> *const &);
template void BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<ClearQuickContainerEvent> *const &>(unsigned int, unsigned int, BSTEventSink<ClearQuickContainerEvent> *const &);
template void BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<DoorLockpick::Event> *const &>(unsigned int, unsigned int, BSTEventSink<DoorLockpick::Event> *const &);
template BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ClearQuickContainerEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<AutoLoadDoorRolloverEvent> *, ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTEventSink<AutoLoadDoorRolloverEvent> *>, BSTArrayHeapAllocator, BSTEventSink<AutoLoadDoorRolloverEvent> *>(BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AutoLoadDoorRolloverEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTEventSink<AutoLoadDoorRolloverEvent> *> const &);
template unsigned int Find<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator, BSTEventSink<AutoLoadDoorRolloverEvent> *>(BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AutoLoadDoorRolloverEvent> *const &);
template unsigned int Find<BSTEventSink<ClearQuickContainerEvent> *, ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent> *, BSTEventSink<ClearQuickContainerEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ClearQuickContainerEvent> *>(BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ClearQuickContainerEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent> *, BSTEventSink<ClearQuickContainerEvent> *> const &);
template unsigned int Find<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator, BSTEventSink<ClearQuickContainerEvent> *>(BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ClearQuickContainerEvent> *const &);
template unsigned int Find<BSTEventSink<DoorLockpick::Event> *, ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event> *, BSTEventSink<DoorLockpick::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DoorLockpick::Event> *>(BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DoorLockpick::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event> *, BSTEventSink<DoorLockpick::Event> *> const &);
template unsigned int Find<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator, BSTEventSink<DoorLockpick::Event> *>(BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DoorLockpick::Event> *const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTEventSink<AutoLoadDoorRolloverEvent> *>, BSTArrayHeapAllocator, BSTEventSink<AutoLoadDoorRolloverEvent> *>(BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AutoLoadDoorRolloverEvent> *const &, ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTEventSink<AutoLoadDoorRolloverEvent> *> const &);
template bool IsInArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator, BSTEventSink<AutoLoadDoorRolloverEvent> *>(BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<AutoLoadDoorRolloverEvent> *const &);
template bool IsInArray<BSTEventSink<ClearQuickContainerEvent> *, ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent> *, BSTEventSink<ClearQuickContainerEvent> *>, BSTArrayHeapAllocator, BSTEventSink<ClearQuickContainerEvent> *>(BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ClearQuickContainerEvent> *const &, ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent> *, BSTEventSink<ClearQuickContainerEvent> *> const &);
template bool IsInArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator, BSTEventSink<ClearQuickContainerEvent> *>(BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<ClearQuickContainerEvent> *const &);
template bool IsInArray<BSTEventSink<DoorLockpick::Event> *, ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event> *, BSTEventSink<DoorLockpick::Event> *>, BSTArrayHeapAllocator, BSTEventSink<DoorLockpick::Event> *>(BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DoorLockpick::Event> *const &, ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event> *, BSTEventSink<DoorLockpick::Event> *> const &);
template bool IsInArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator, BSTEventSink<DoorLockpick::Event> *>(BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<DoorLockpick::Event> *const &);
template void BSTGlobalEvent::Notify<AutoLoadDoorRolloverEvent>(AutoLoadDoorRolloverEvent const &);
template void BSTGlobalEvent::Notify<ClearQuickContainerEvent>(ClearQuickContainerEvent const &);
template BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>::BSTArrayConstIterator(BSTEventSink<AutoLoadDoorRolloverEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<ClearQuickContainerEvent> *>::BSTArrayConstIterator(BSTEventSink<ClearQuickContainerEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<DoorLockpick::Event> *>::BSTArrayConstIterator(BSTEventSink<DoorLockpick::Event> *const *);
template BSTArrayConstIterator<TESForm *>::BSTArrayConstIterator(BSTArrayConstIterator<TESForm *> const &);
template BSTArrayConstIterator<NiPointer<NiNode>>::BSTArrayConstIterator(NiPointer<NiNode> const *);
template BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>::BSTArrayIterator(BSTEventSink<AutoLoadDoorRolloverEvent> **);
template BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *>::BSTArrayIterator(BSTEventSink<ClearQuickContainerEvent> **);
template BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *>::BSTArrayIterator(BSTEventSink<DoorLockpick::Event> **);
template BSTArrayIterator<TESForm *>::BSTArrayIterator(BSTArrayIterator<TESForm *> const &);
template BSTArrayIterator<NiPointer<NiNode>>::BSTArrayIterator(NiPointer<NiNode> *);
template BSTEventSource<AutoLoadDoorRolloverEvent>::BSTEventSource<AutoLoadDoorRolloverEvent>();
template BSTEventSource<ClearQuickContainerEvent>::BSTEventSource<ClearQuickContainerEvent>();
template BSTEventSource<DoorLockpick::Event>::BSTEventSource<DoorLockpick::Event>();
template BSTOptional<AutoLoadDoorRolloverData>::BSTOptional(AutoLoadDoorRolloverData const &);
template BSTOptional<AutoLoadDoorRolloverData>::BSTOptional<AutoLoadDoorRolloverData>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>::BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>();
template BSTValueEvent<AutoLoadDoorRolloverData>::BSTValueEvent(AutoLoadDoorRolloverData const &);
template BSTValueEvent<AutoLoadDoorRolloverData>::BSTValueEvent<AutoLoadDoorRolloverData>();
template ConcreteFormFactory<TESObjectDOOR, 32>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::ConcreteObjectFormFactory(char const *);
template BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>();
template BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>::~BSTArrayConstIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>();
template BSTArrayConstIterator<BSTEventSink<ClearQuickContainerEvent> *>::~BSTArrayConstIterator<BSTEventSink<ClearQuickContainerEvent> *>();
template BSTArrayConstIterator<BSTEventSink<DoorLockpick::Event> *>::~BSTArrayConstIterator<BSTEventSink<DoorLockpick::Event> *>();
template BSTArrayConstIterator<NiPointer<NiNode>>::~BSTArrayConstIterator<NiPointer<NiNode>>();
template BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>::~BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>();
template BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *>::~BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *>();
template BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *>::~BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *>();
template BSTArrayIterator<NiPointer<NiNode>>::~BSTArrayIterator<NiPointer<NiNode>>();
template BSTEventSource<AutoLoadDoorRolloverEvent>::~BSTEventSource<AutoLoadDoorRolloverEvent>();
template BSTEventSource<ClearQuickContainerEvent>::~BSTEventSource<ClearQuickContainerEvent>();
template BSTOptional<AutoLoadDoorRolloverData>::~BSTOptional<AutoLoadDoorRolloverData>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>::~BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>();
template BSTValueEvent<AutoLoadDoorRolloverData>::~BSTValueEvent<AutoLoadDoorRolloverData>();
template ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory<TESObjectDOOR, 32>();
template ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::~ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>();
template BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::~EventSource<AutoLoadDoorRolloverEvent>();
template BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::~EventSource<ClearQuickContainerEvent>();
template BSTArrayIterator<TESForm *> const & BSTArrayIterator<TESForm *>::operator=(BSTArrayIterator<TESForm *> const &);
template bool BSTArrayConstIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<ClearQuickContainerEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ClearQuickContainerEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<DoorLockpick::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<DoorLockpick::Event> *> const &) const;
template bool BSTArrayConstIterator<NiPointer<NiNode>>::operator!=(BSTArrayConstIterator<NiPointer<NiNode>> const &) const;
template BSTEventSink<AutoLoadDoorRolloverEvent> *const & BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<ClearQuickContainerEvent> *const & BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<DoorLockpick::Event> *const & BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<AutoLoadDoorRolloverEvent> *& BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>::operator*() const;
template BSTEventSink<ClearQuickContainerEvent> *& BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *>::operator*() const;
template BSTEventSink<DoorLockpick::Event> *& BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *>::operator*() const;
template NiPointer<NiNode> & BSTArrayIterator<NiPointer<NiNode>>::operator*() const;
template BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *> & BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *> & BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *> & BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *>::operator++();
template BSTArrayIterator<NiPointer<NiNode>> & BSTArrayIterator<NiPointer<NiNode>>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTEventSink<AutoLoadDoorRolloverEvent> *>::operator()(BSTEventSink<AutoLoadDoorRolloverEvent> *const &, BSTEventSink<AutoLoadDoorRolloverEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent> *, BSTEventSink<ClearQuickContainerEvent> *>::operator()(BSTEventSink<ClearQuickContainerEvent> *const &, BSTEventSink<ClearQuickContainerEvent> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event> *, BSTEventSink<DoorLockpick::Event> *>::operator()(BSTEventSink<DoorLockpick::Event> *const &, BSTEventSink<DoorLockpick::Event> *const &) const;
template unsigned int BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<AutoLoadDoorRolloverEvent> *const &);
template unsigned int BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<ClearQuickContainerEvent> *const &);
template unsigned int BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::Add(BSTEventSink<DoorLockpick::Event> *const &);
template unsigned int BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<AutoLoadDoorRolloverData>::ClearValue();
template void BSTOptional<AutoLoadDoorRolloverData>::Create(AutoLoadDoorRolloverData const &);
template TESForm * ConcreteFormFactory<TESObjectDOOR, 32>::Create();
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>::Destroy(BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent> *);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>::Destroy(BSTGlobalEvent::EventSource<ClearQuickContainerEvent> *);
template void BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<AutoLoadDoorRolloverData>::DestructValue();
template ENUM_FORM_ID ConcreteFormFactory<TESObjectDOOR, 32>::GetFormID() const;
template char const * ConcreteFormFactory<TESObjectDOOR, 32>::GetFormName() const;
template unsigned int BSTArray<TESForm *, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<TESForm *>);
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<TESObjectDOOR, 32, 4, 3>::GetObjectType() const;
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<AutoLoadDoorRolloverEvent>::Notify(AutoLoadDoorRolloverEvent const &);
template void BSTEventSource<ClearQuickContainerEvent>::Notify(ClearQuickContainerEvent const &);
template void BSTEventSource<DoorLockpick::Event>::Notify(DoorLockpick::Event const &);
template void BSTOptional<AutoLoadDoorRolloverData>::OnCreated();
template void BSTOptional<AutoLoadDoorRolloverData>::OnDestructed();
template BSEventNotifyControl BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template BSEventNotifyControl BSTGlobalEvent::EventSource<ClearQuickContainerEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<AutoLoadDoorRolloverData>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>::QBuffer();
template bool BSTOptional<AutoLoadDoorRolloverData>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>::QInitialized();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<ClearQuickContainerEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<ClearQuickContainerEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>::QInstancePtr();
template BSTGlobalEvent::EventSource<ClearQuickContainerEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>::QInstancePtr();
template AutoLoadDoorRolloverData & BSTOptional<AutoLoadDoorRolloverData>::QValue();
template void BSTEventSource<DoorLockpick::Event>::RegisterSink(BSTEventSink<DoorLockpick::Event> *);
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<TESForm *>);
template void BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<TESForm *> BSTArray<TESForm *, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<TESForm *>);
template void BSTEventSource<DoorLockpick::Event>::UnregisterSink(BSTEventSink<DoorLockpick::Event> *);
template BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *> BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *> BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *> BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<NiNode>> BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<AutoLoadDoorRolloverEvent> *> BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<ClearQuickContainerEvent> *> BSTArray<BSTEventSink<ClearQuickContainerEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<DoorLockpick::Event> *> BSTArray<BSTEventSink<DoorLockpick::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<NiPointer<NiNode>> BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::end();
