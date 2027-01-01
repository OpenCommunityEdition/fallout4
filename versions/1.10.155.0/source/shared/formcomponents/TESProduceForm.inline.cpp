// The inline functions and templates of headers that the original's compiler wrote out for TESProduceForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace TESHarvestEvent { struct __declspec(dllexport) ItemHarvested; }
struct __declspec(dllexport) PickRefStateChangedEvent;
class __declspec(dllexport) NiSwitchNode;
class __declspec(dllexport) TESForm;
class __declspec(dllexport) TESProduceForm;
class __declspec(dllexport) NiAlphaProperty;
class __declspec(dllexport) BSGeometry;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/interface/hud/hudevents.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/niswitchnode.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/formcomponents/tesproduceform.local.h"
#include "shared/tesforms/objects/tesobject.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<TESHarvestEvent::ItemHarvested> *const &>(unsigned int, unsigned int, BSTEventSink<TESHarvestEvent::ItemHarvested> *const &);
template void BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PickRefStateChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PickRefStateChangedEvent> *const &);
template BSTGlobalEvent::EventSource<PickRefStateChangedEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template unsigned int Find<BSTEventSink<TESHarvestEvent::ItemHarvested> *, ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTEventSink<TESHarvestEvent::ItemHarvested> *>, BSTArrayHeapAllocator, BSTEventSink<TESHarvestEvent::ItemHarvested> *>(BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESHarvestEvent::ItemHarvested> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTEventSink<TESHarvestEvent::ItemHarvested> *> const &);
template unsigned int Find<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator, BSTEventSink<TESHarvestEvent::ItemHarvested> *>(BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESHarvestEvent::ItemHarvested> *const &);
template unsigned int Find<BSTEventSink<PickRefStateChangedEvent> *, ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent> *, BSTEventSink<PickRefStateChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PickRefStateChangedEvent> *>(BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefStateChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent> *, BSTEventSink<PickRefStateChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<PickRefStateChangedEvent> *>(BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefStateChangedEvent> *const &);
template TESProduceForm * TESForm::GetFormComponentT<TESProduceForm>();
template bool TESForm::InitItemT<TESBoundObject>(TESBoundObject *&, unsigned int &, TESForm *);
template bool TESForm::InitItemTT<TESBoundObject, TESForm::DefaultFormIDResolver<TESBoundObject>>(TESBoundObject *&, unsigned int &, TESForm *);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTEventSink<TESHarvestEvent::ItemHarvested> *>, BSTArrayHeapAllocator, BSTEventSink<TESHarvestEvent::ItemHarvested> *>(BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESHarvestEvent::ItemHarvested> *const &, ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTEventSink<TESHarvestEvent::ItemHarvested> *> const &);
template bool IsInArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator, BSTEventSink<TESHarvestEvent::ItemHarvested> *>(BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator> const &, BSTEventSink<TESHarvestEvent::ItemHarvested> *const &);
template bool IsInArray<BSTEventSink<PickRefStateChangedEvent> *, ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent> *, BSTEventSink<PickRefStateChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PickRefStateChangedEvent> *>(BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefStateChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent> *, BSTEventSink<PickRefStateChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<PickRefStateChangedEvent> *>(BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PickRefStateChangedEvent> *const &);
template void BSTGlobalEvent::Notify<PickRefStateChangedEvent>(PickRefStateChangedEvent const &);
template bool && std::move<bool &>(bool &);
template BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *>::BSTArrayConstIterator(BSTEventSink<TESHarvestEvent::ItemHarvested> *const *);
template BSTArrayConstIterator<BSTEventSink<PickRefStateChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<PickRefStateChangedEvent> *const *);
template BSTArrayIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *>::BSTArrayIterator(BSTEventSink<TESHarvestEvent::ItemHarvested> **);
template BSTArrayIterator<BSTEventSink<PickRefStateChangedEvent> *>::BSTArrayIterator(BSTEventSink<PickRefStateChangedEvent> **);
template BSTEventSource<TESHarvestEvent::ItemHarvested>::BSTEventSource();
template BSTEventSource<PickRefStateChangedEvent>::BSTEventSource();
template BSTOptional<bool>::BSTOptional(bool &&);
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<bool>::BSTValueEvent(bool &&);
template BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template NiPointer<NiAVObject>::NiPointer(NiPointer<NiAVObject> const &);
template BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PickRefStateChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PickRefStateChangedEvent> *>::~BSTArrayIterator();
template BSTEventSource<PickRefStateChangedEvent>::~BSTEventSource();
template BSTOptional<bool>::~BSTOptional();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTValueEvent<bool>::~BSTValueEvent();
template BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::~EventSource();
template bool BSTArrayConstIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *>::operator!=(BSTArrayConstIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PickRefStateChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PickRefStateChangedEvent> *> const &) const;
template BSTEventSink<TESHarvestEvent::ItemHarvested> *const & BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<PickRefStateChangedEvent> *const & BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<TESHarvestEvent::ItemHarvested> *& BSTArrayIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *>::operator*() const;
template BSTEventSink<PickRefStateChangedEvent> *& BSTArrayIterator<BSTEventSink<PickRefStateChangedEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *> & BSTArrayIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *>::operator++();
template BSTArrayIterator<BSTEventSink<PickRefStateChangedEvent> *> & BSTArrayIterator<BSTEventSink<PickRefStateChangedEvent> *>::operator++();
template bool ArrayEqualFunctor<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTEventSink<TESHarvestEvent::ItemHarvested> *>::operator()(BSTEventSink<TESHarvestEvent::ItemHarvested> *const &, BSTEventSink<TESHarvestEvent::ItemHarvested> *const &) const;
template bool ArrayEqualFunctor<BSTEventSink<PickRefStateChangedEvent> *, BSTEventSink<PickRefStateChangedEvent> *>::operator()(BSTEventSink<PickRefStateChangedEvent> *const &, BSTEventSink<PickRefStateChangedEvent> *const &) const;
template TESBoundObject * TESForm::DefaultFormIDResolver<TESBoundObject>::operator()(unsigned int &);
template unsigned int BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::Add(BSTEventSink<TESHarvestEvent::ItemHarvested> *const &);
template unsigned int BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PickRefStateChangedEvent> *const &);
template unsigned int BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<float (*)(float, float), &BSRoundToNearest>;
template void BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTOptional<bool>::ClearValue();
template void BSTOptional<bool>::Create(bool &&);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>::Destroy(BSTGlobalEvent::EventSource<PickRefStateChangedEvent> *);
template void BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTOptional<bool>::DestructValue();
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTEventSource<TESHarvestEvent::ItemHarvested>::Notify(TESHarvestEvent::ItemHarvested const &);
template void BSTEventSource<PickRefStateChangedEvent>::Notify(PickRefStateChangedEvent const &);
template void BSTOptional<bool>::OnCreated();
template void BSTOptional<bool>::OnDestructed();
template BSEventNotifyControl BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTOptional<bool>::QBuffer();
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>::QBuffer();
template bool BSTOptional<bool>::QHasValue() const;
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<PickRefStateChangedEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PickRefStateChangedEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<PickRefStateChangedEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PickRefStateChangedEvent>>>>::QInstancePtr();
template bool & BSTOptional<bool>::QValue();
template void BSTEventSource<TESHarvestEvent::ItemHarvested>::RegisterSink(BSTEventSink<TESHarvestEvent::ItemHarvested> *);
template void BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTEventSource<TESHarvestEvent::ItemHarvested>::UnregisterSink(BSTEventSink<TESHarvestEvent::ItemHarvested> *);
template BSTArrayIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *> BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PickRefStateChangedEvent> *> BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<TESHarvestEvent::ItemHarvested> *> BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PickRefStateChangedEvent> *> BSTArray<BSTEventSink<PickRefStateChangedEvent> *, BSTArrayHeapAllocator>::end();
