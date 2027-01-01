#pragma once
#include "bscore/bstoptional.h"
#include "bscore/bstvalueevent.h"
#include "bsmenu/uidebug.h"
#include "game/interface/countdowntimer.h"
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
    HUDTargetHealthModel();
    void UpdateHUDModel();
private:
    float GetAngleDeltaToPlayer(const NiPointer<Actor> & arspActor) const;
    BSTValueEventSink<VATSCommandTargetEvent> VatsTargetEvent;  // 0x0
    BSTValueEventSink<PlayerAutoAimActorEvent> PlayerAutoAimActor;  // 0x20
    BSTValueEventSink<PlayerActivatePickRefEvent> PlayerActivatePickRef;  // 0x40
    BSTValueEventSink<VATSForcedEnemyHealthPercentEvent> ForcedEnemyHealthPercent;  // 0x60
    CountdownTimer HealthDisplayTimer;  // 0x80
    BSTOptional<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > hCurrentHealthTarget;  // 0x98
    EnemyHealthTargetType eCurrentTargetType;  // 0xa0
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> CurrentEnemyHealthData;  // 0xa8
};
