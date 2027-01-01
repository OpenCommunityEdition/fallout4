// The inline functions and templates of headers that the original's compiler wrote out for HUDTargetHealthModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) HUDEnemyHealthDisplayData;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bstcachedcalculation.h"
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/actor.h"
#include "game/ai/playercharacter.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#include "bsmenu/uidebug.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BGSScene *&& std::move<BGSScene *&>(BGSScene *&);
template BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData && std::move<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData &>(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData &);
template BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData && std::move<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData &>(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData &);
template BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData && std::move<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData &>(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData &);
template BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData && std::move<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData &>(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData &);
template EnemyHealthTargetType && std::move<EnemyHealthTargetType &>(EnemyHealthTargetType &);
template BSTOptional<BGSScene *>::BSTOptional();
template BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::BSTOptional(BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> const &);
template BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::BSTOptional(BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::BSTOptional();
template BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::BSTOptional();
template BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::BSTOptional();
template BSTOptional<EnemyHealthTargetType>::BSTOptional();
template BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData const &);
template BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData const &);
template BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData::BSTEventValueData(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData const &);
template BSTOptional<BGSScene *>::~BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::~BSTOptional();
template BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::~BSTOptional();
template BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::~BSTOptional();
template BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::~BSTOptional();
template BSTOptional<EnemyHealthTargetType>::~BSTOptional();
template BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData & BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData::operator=(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData const &);
template BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData & BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData::operator=(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData const &);
template BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData & BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData::operator=(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData const &);
template BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData & BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData::operator=(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData const &);
template void BSTOptional<BGSScene *>::ClearValue();
template void BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::ClearValue();
template void BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::ClearValue();
template void BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::ClearValue();
template void BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::ClearValue();
template void BSTOptional<EnemyHealthTargetType>::ClearValue();
template void BSTValueEventSource<HUDEnemyHealthDisplayEvent>::ClearValueIfHasValue();
template BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData BSTValueEventSink<PlayerActivatePickRefEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData BSTValueEventSink<PlayerAutoAimActorEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData BSTValueEventSink<VATSCommandTargetEvent>::CopyEventData(CopyEventDataAction);
template BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::CopyEventData() const;
template void BSTOptional<BGSScene *>::Create(BGSScene *&&);
template void BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::Create(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::Create(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::Create(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::Create(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData &&);
template void BSTOptional<EnemyHealthTargetType>::Create(EnemyHealthTargetType &&);
template void BSTOptional<BGSScene *>::DestructValue();
template void BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::DestructValue();
template void BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::DestructValue();
template void BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::DestructValue();
template void BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::DestructValue();
template void BSTOptional<EnemyHealthTargetType>::DestructValue();
template struct Emit<int (*)(float), &FloatToIntCeil>;
template bool BSTOptional<HUDEnemyHealthDisplayData>::IsEqualValue(HUDEnemyHealthDisplayData const &) const;
template void BSTOptional<BGSScene *>::OnCreated();
template void BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::OnCreated();
template void BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::OnCreated();
template void BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::OnCreated();
template void BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::OnCreated();
template void BSTOptional<EnemyHealthTargetType>::OnCreated();
template void BSTOptional<BGSScene *>::OnDestructed();
template void BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::OnDestructed();
template void BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::OnDestructed();
template void BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::OnDestructed();
template void BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::OnDestructed();
template void BSTOptional<EnemyHealthTargetType>::OnDestructed();
template void * BSTOptional<BGSScene *>::QBuffer();
template void * BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::QBuffer();
template void * BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::QBuffer();
template void * BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::QBuffer();
template void * BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::QBuffer();
template void * BSTOptional<EnemyHealthTargetType>::QBuffer();
template bool BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData::QEventReceived() const;
template bool BSTOptional<BGSScene *>::QHasValue() const;
template bool BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::QHasValue() const;
template bool BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::QHasValue() const;
template bool BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::QHasValue() const;
template bool BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::QHasValue() const;
template bool BSTOptional<EnemyHealthTargetType>::QHasValue() const;
template bool BSTValueEventSource<HUDEnemyHealthDisplayEvent>::QHasValue() const;
template bool BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData::QHasValue() const;
template bool BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData::QHasValue() const;
template BGSScene *& BSTOptional<BGSScene *>::QValue();
template BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData & BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::QValue();
template BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData & BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::QValue();
template BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData & BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::QValue();
template BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData & BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::QValue();
template EnemyHealthTargetType & BSTOptional<EnemyHealthTargetType>::QValue();
template HUDEnemyHealthDisplayData const & BSTValueEventSource<HUDEnemyHealthDisplayEvent>::QValue() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData::QValue() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const & BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData::QValue() const;
template BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const & BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData::QValue() const;
template float const & BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData::QValue() const;
template void BSTOptional<BGSScene *>::SetValue(BGSScene *&&);
template void BSTOptional<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::SetValue(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::SetValue(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::SetValue(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData &&);
template void BSTOptional<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::SetValue(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData &&);
template void BSTOptional<EnemyHealthTargetType>::SetValue(EnemyHealthTargetType &&);
template bool BSTOptional<HUDEnemyHealthDisplayData>::SetValueIfDifferent(HUDEnemyHealthDisplayData const &);
template bool BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::SetValueIfDifferent(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> &&);
template bool BSTValueEventSource<HUDEnemyHealthDisplayEvent>::SetValueIfDifferent(HUDEnemyHealthDisplayData const &);

#ifdef BETAVERSION
template nsUIDebug::DebugStringMaker<BGSScene *> nsUIDebug::ConstructDebugStringMaker<BGSScene *>(BGSScene *const &);
template nsUIDebug::DebugStringMaker<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>> nsUIDebug::ConstructDebugStringMaker<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData> nsUIDebug::ConstructDebugStringMaker<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData> nsUIDebug::ConstructDebugStringMaker<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData> nsUIDebug::ConstructDebugStringMaker<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData> nsUIDebug::ConstructDebugStringMaker<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<EnemyHealthTargetType> nsUIDebug::ConstructDebugStringMaker<EnemyHealthTargetType>(EnemyHealthTargetType const &);
template Actor & mustDerefHelper::mustDerefT<Actor>(Actor *, char const *);
template nsUIDebug::DebugStringMaker<BGSScene *>::DebugStringMaker(BGSScene *const &);
template nsUIDebug::DebugStringMaker<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::DebugStringMaker(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::DebugStringMaker(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::DebugStringMaker(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::DebugStringMaker(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::DebugStringMaker(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData const &);
template nsUIDebug::DebugStringMaker<EnemyHealthTargetType>::DebugStringMaker(EnemyHealthTargetType const &);
template nsUIDebug::DebugStringMaker<BGSScene *>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::~DebugStringMaker();
template nsUIDebug::DebugStringMaker<EnemyHealthTargetType>::~DebugStringMaker();
#ifndef BETAVERSION
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDEnemyHealthOverlay>>::ClearLogStrings();
#endif
#ifndef BETAVERSION
template void nsUIDebug::UIDebugLoggerT<nsUIDebug::OverlayEventT<HUDEnemyHealthOverlay>>::SendDebugLogEvent();
#endif
template void nsUIDebug::DebugStringMaker<BGSScene *>::ValueToString(BGSScene *const &);
template void nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData>::ValueToString(BSTValueEventSink<PlayerActivatePickRefEvent>::BSTEventValueData const &);
template void nsUIDebug::DebugStringMaker<BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData>::ValueToString(BSTValueEventSink<PlayerAutoAimActorEvent>::BSTEventValueData const &);
template void nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData>::ValueToString(BSTValueEventSink<VATSCommandTargetEvent>::BSTEventValueData const &);
template void nsUIDebug::DebugStringMaker<BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData>::ValueToString(BSTValueEventSink<VATSForcedEnemyHealthPercentEvent>::BSTEventValueData const &);
#endif
