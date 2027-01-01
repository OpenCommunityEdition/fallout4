#pragma once
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/uidebug.h"
#include "game/ai/playercharacter.h"
#include "game/interface/countdowntimer.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/menus/hudtypes.h"

class Actor;
class HUDEnemyHealthDisplayEvent;
class PlayerActivatePickRefEvent;
class PlayerAutoAimActorEvent;
class TESObjectREFR;
class VATSCommandTargetEvent;
class VATSForcedEnemyHealthPercentEvent;
template <class T, class U> class BSPointerHandle;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;

class HUDTargetHealthModel : public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDTargetHealthModel() : eCurrentTargetType(EnemyHealthTargetType::NO_TARGET) {}
    void UpdateHUDModel();
private:
    float GetAngleDeltaToPlayer(const NiPointer<Actor> &arspActor) const;
    BSTValueEventSink<VATSCommandTargetEvent> VatsTargetEvent;
    BSTValueEventSink<PlayerAutoAimActorEvent> PlayerAutoAimActor;
    BSTValueEventSink<PlayerActivatePickRefEvent> PlayerActivatePickRef;
    BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> ForcedEnemyHealthPercent;
    CountdownTimer HealthDisplayTimer;
    BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > hCurrentHealthTarget;
    EnemyHealthTargetType eCurrentTargetType;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;
};
