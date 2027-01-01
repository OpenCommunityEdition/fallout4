// The inline functions and templates of headers that the original's compiler wrote out for HUDAmmoCountModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) HUDExplosiveAmmoCounterData;
class __declspec(dllexport) PlayerAmmoCountEvent;
struct __declspec(dllexport) PlayerAmmoCounts;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "game/interface/hud/hudevents.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "game/ai/playercharacter.h"
#endif

template bool ConditionalClearValue<BSTValueEventSource<PlayerAmmoCountEvent>>(BSTValueEventSource<PlayerAmmoCountEvent> &, ClearValueCondition);
template bool ConditionalSetValue<BSTValueEventSource<PlayerAmmoCountEvent>>(BSTValueEventSource<PlayerAmmoCountEvent> &, PlayerAmmoCounts const &, SetValueCondition);
template void BSTGlobalEvent::Notify<HUDExplosiveAmmoCounterData>(HUDExplosiveAmmoCounterData const &);
template void BSTGlobalEvent::Notify<PlayerAmmoCountEvent>(PlayerAmmoCountEvent const &);
template BSTArrayConstIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *>::BSTArrayConstIterator(BSTEventSink<HUDExplosiveAmmoCounterData> *const *);
template BSTArrayConstIterator<BSTEventSink<PlayerAmmoCountEvent> *>::BSTArrayConstIterator(BSTEventSink<PlayerAmmoCountEvent> *const *);
template BSTArrayIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *>::BSTArrayIterator(BSTEventSink<HUDExplosiveAmmoCounterData> **);
template BSTArrayIterator<BSTEventSink<PlayerAmmoCountEvent> *>::BSTArrayIterator(BSTEventSink<PlayerAmmoCountEvent> **);
template BSTOptional<PlayerAmmoCounts>::BSTOptional(PlayerAmmoCounts const &);
template BSTValueEvent<PlayerAmmoCounts>::BSTValueEvent(PlayerAmmoCounts const &);
template BSTValueEvent<PlayerAmmoCounts>::BSTValueEvent();
template BSTArrayConstIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<PlayerAmmoCountEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<PlayerAmmoCountEvent> *>::~BSTArrayIterator();
template BSTValueEvent<PlayerAmmoCounts>::~BSTValueEvent();
template bool BSTArrayConstIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *>::operator!=(BSTArrayConstIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<PlayerAmmoCountEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<PlayerAmmoCountEvent> *> const &) const;
template BSTEventSink<HUDExplosiveAmmoCounterData> *& BSTArrayIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *>::operator*() const;
template BSTEventSink<PlayerAmmoCountEvent> *& BSTArrayIterator<BSTEventSink<PlayerAmmoCountEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *> & BSTArrayIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *>::operator++();
template BSTArrayIterator<BSTEventSink<PlayerAmmoCountEvent> *> & BSTArrayIterator<BSTEventSink<PlayerAmmoCountEvent> *>::operator++();
template void BSTValueEventSource<PlayerAmmoCountEvent>::BroadcastEvent();
template void BSTValueEventSource<PlayerAmmoCountEvent>::ClearValue();
template bool BSTOptional<PlayerAmmoCounts>::IsEqualValue(PlayerAmmoCounts const &) const;
template void BSTEventSource<HUDExplosiveAmmoCounterData>::Notify(HUDExplosiveAmmoCounterData const &);
template void BSTEventSource<PlayerAmmoCountEvent>::Notify(PlayerAmmoCountEvent const &);
template bool BSTValueEventSource<PlayerAmmoCountEvent>::QHasValue() const;
template void BSTValueEventSource<PlayerAmmoCountEvent>::SetValue(PlayerAmmoCounts const &);
template bool BSTOptional<PlayerAmmoCounts>::SetValueIfDifferent(PlayerAmmoCounts const &);
template bool BSTValueEventSource<PlayerAmmoCountEvent>::SetValueIfDifferent(PlayerAmmoCounts const &);
template BSTArrayIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *> BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<PlayerAmmoCountEvent> *> BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<HUDExplosiveAmmoCounterData> *> BSTArray<BSTEventSink<HUDExplosiveAmmoCounterData> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<PlayerAmmoCountEvent> *> BSTArray<BSTEventSink<PlayerAmmoCountEvent> *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template PlayerCharacter & mustDerefHelper::mustDerefT<PlayerCharacter>(PlayerCharacter *, char const *);
#endif
