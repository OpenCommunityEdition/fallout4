// The inline functions and templates of headers that the original's compiler wrote out for PipboyPlayerInfoData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscompanion/bsbinaryserializer.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/playercharacter.h"
#include "game/interface/pipboyarray.h"
#include "game/interface/pipboyobject.h"
#include "game/interface/pipboyprimitivevalue.h"
#include "game/interface/pipboyvalue.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::Add<int, float>(int, float);
template void BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<PerkPointIncreaseEvent> *const &>(unsigned int, unsigned int, BSTEventSink<PerkPointIncreaseEvent> *const &);
template void BSTArray<BSTTuple<unsigned int, float>, BSScrapArrayAllocator>::ConstructItems<int, float>(unsigned int, unsigned int, int, float);
template BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>::Create<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template PipboyArray & PipboyArray::CreateElement<PipboyArray>();
template PipboyPrimitiveValue<char> & PipboyObject::CreateMember<char>(BSFixedString const &, char const &);
template unsigned int Find<BSTEventSink<PerkPointIncreaseEvent> *, ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent> *, BSTEventSink<PerkPointIncreaseEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PerkPointIncreaseEvent> *>(BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkPointIncreaseEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent> *, BSTEventSink<PerkPointIncreaseEvent> *> const &);
template unsigned int Find<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator, BSTEventSink<PerkPointIncreaseEvent> *>(BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkPointIncreaseEvent> *const &);
template PipboyPrimitiveValue<char> * PipboyObject::GetMember<PipboyPrimitiveValue<char>>(BSFixedString const &);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, ::BSTSingletonSDMOpStaticBuffer>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>::InitSDM<BSTGlobalEvent::KillSDMEventSource *>(BSTGlobalEvent::KillSDMEventSource *);
template bool IsInArray<BSTEventSink<PerkPointIncreaseEvent> *, ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent> *, BSTEventSink<PerkPointIncreaseEvent> *>, BSTArrayHeapAllocator, BSTEventSink<PerkPointIncreaseEvent> *>(BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkPointIncreaseEvent> *const &, ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent> *, BSTEventSink<PerkPointIncreaseEvent> *> const &);
template bool IsInArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator, BSTEventSink<PerkPointIncreaseEvent> *>(BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<PerkPointIncreaseEvent> *const &);
template void BSTGlobalEvent::RegisterSink<PerkPointIncreaseEvent>(BSTEventSink<PerkPointIncreaseEvent> *);
template unsigned __int64 BSBinarySerializer::Serialize<char>(char const &);
template void BSTGlobalEvent::UnregisterSink<PerkPointIncreaseEvent>(BSTEventSink<PerkPointIncreaseEvent> *);
template BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTEventSource<PerkPointIncreaseEvent>::BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>::BSTSingletonSDMOpStaticBuffer();
template BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::EventSource(BSTGlobalEvent::KillSDMEventSource *);
template PipboyPrimitiveValue<char>::PipboyPrimitiveValue(char, PipboyValue *);
template BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTEventSource<PerkPointIncreaseEvent>::~BSTEventSource();
template BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>::~BSTSingletonSDMOpStaticBuffer();
template BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::~EventSource();
template PipboyPrimitiveValue<char>::~PipboyPrimitiveValue();
template PipboyPrimitiveValue<char> & PipboyPrimitiveValue<char>::operator=(char);
template BSTEventSink<PerkPointIncreaseEvent> *const & BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent> *, BSTEventSink<PerkPointIncreaseEvent> *>::operator()(BSTEventSink<PerkPointIncreaseEvent> *const &, BSTEventSink<PerkPointIncreaseEvent> *const &) const;
template unsigned int BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<PerkPointIncreaseEvent> *const &);
template unsigned int BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>::Destroy(BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> *);
template void BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>::KillSDM();
template void BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void PipboyPrimitiveValue<char>::OnValueChanged();
template BSEventNotifyControl BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>::ProcessEvent(BSTGlobalEvent::KillSDMEvent const &, BSTEventSource<BSTGlobalEvent::KillSDMEvent> *);
template void * BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>::QBuffer();
template bool BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>::QInitialized();
template BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> & BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> & BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>::QInstance();
template BSTGlobalEvent::EventSource<PerkPointIncreaseEvent> *& BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>, BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>::QInstancePtr();
template void BSTEventSource<PerkPointIncreaseEvent>::RegisterSink(BSTEventSink<PerkPointIncreaseEvent> *);
template void BSTArray<BSTEventSink<PerkPointIncreaseEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void PipboyPrimitiveValue<char>::Serialize(BSBinarySerializer &) const;
template void PipboyPrimitiveValue<char>::Serialize(Json::Value &) const;
template void PipboyPrimitiveValue<char>::SerializeChanges(BSBinarySerializer &, bool);
template void BSTEventSource<PerkPointIncreaseEvent>::UnregisterSink(BSTEventSink<PerkPointIncreaseEvent> *);
