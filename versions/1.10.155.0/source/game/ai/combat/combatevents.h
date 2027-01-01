#pragma once
#include "bsmain/bspointerhandle.h"
#include "bspathfinding/bspathingsolution.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatbehaviormovementrequest.h"
#include "game/ai/combat/combatevent.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/tesforms/world/tesobjectrefr.h"

class Actor;
class BSPathingSolution;
class CombatActorHitEvent;
class CombatActorKilledEvent;
class CombatAnimationEvent;
class CombatAreaChangedEvent;
class CombatGroup;
class CombatGroupMergedEvent;
class CombatHoldPositionAreaInvalidatedEvent;
class CombatMeleeAttackEvent;
class CombatMotionStateChangeEvent;
class CombatMovementEvent;
class CombatMovementRequest;
class CombatMovementRequestEvent;
class CombatNewThreatEvent;
class CombatNonSupportContactEvent;
class CombatPath;
class CombatPathStartedEvent;
class CombatPathStateChangeEvent;
class CombatPathTeleportEvent;
class CombatProjectileFiredEvent;
class CombatUnreachableTargetAddedEvent;
class Projectile;
class TESObjectREFR;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;

class CombatNewThreatEvent : public CombatEventT<CombatNewThreatEvent> {
};

class CombatActorHitEvent : public CombatEventT<CombatActorHitEvent> {
public:
    CombatActorHitEvent(Actor * apAttacker, Actor * apTarget) : pAttacker(apAttacker), pTarget(apTarget) {}
    Actor * QAttacker() const { return pAttacker; }
    Actor * QTarget() const { return pTarget; }
protected:
    Actor * pAttacker;  // 0x0
    Actor * pTarget;  // 0x8
};

class CombatNonSupportContactEvent : public CombatEventT<CombatNonSupportContactEvent> {
public:
    CombatNonSupportContactEvent(const NiPoint3 & arPoint, NiPointer<TESObjectREFR> aspObstacle) : ContactPoint(arPoint), spObstacle(aspObstacle) {}
    const NiPoint3 & QContactPoint() const { return ContactPoint; }
    const NiPointer<TESObjectREFR> & QObstacle() const { return spObstacle; }
protected:
    NiPoint3 ContactPoint;  // 0x0
    NiPointer<TESObjectREFR> spObstacle;  // 0x10
};

class CombatMeleeAttackEvent : public CombatEventT<CombatMeleeAttackEvent> {
public:
    CombatMeleeAttackEvent(Actor * apAttacker, Actor * apTarget) : pAttacker(apAttacker), pTarget(apTarget) {}
    Actor * QAttacker() const { return pAttacker; }
    Actor * QTarget() const { return pTarget; }
protected:
    Actor * pAttacker;  // 0x0
    Actor * pTarget;  // 0x8
};

class CombatProjectileFiredEvent : public CombatEventT<CombatProjectileFiredEvent> {
public:
    CombatProjectileFiredEvent(Actor * apAttacker, Projectile * apProjectile) : pAttacker(apAttacker), pProjectile(apProjectile) {}
    Actor * QAttacker() const { return pAttacker; }
    Projectile * QProjectile() const { return pProjectile; }
protected:
    Actor * pAttacker;  // 0x0
    Projectile * pProjectile;  // 0x8
};

class CombatPathStateChangeEvent : public CombatEventT<CombatPathStateChangeEvent> {
public:
    CombatPathStateChangeEvent(Actor * apAttacker, CombatPath * apPath, unsigned int auiOldState, unsigned int auiNewState) : pAttacker(apAttacker), pPath(apPath), uiOldState(auiOldState), uiNewState(auiNewState) {}
    Actor * QAttacker() const { return pAttacker; }
    CombatPath * QPath() const { return pPath; }
    unsigned int QOldState() const { return uiOldState; }
    unsigned int QNewState() const { return uiNewState; }
protected:
    Actor * pAttacker;  // 0x0
    CombatPath * pPath;  // 0x8
    unsigned int uiOldState;  // 0x10
    unsigned int uiNewState;  // 0x14
};

class CombatUnreachableTargetAddedEvent : public CombatEventT<CombatUnreachableTargetAddedEvent> {
public:
    CombatUnreachableTargetAddedEvent(Actor * apAttacker, Actor * apUnreachableTarget) : pAttacker(apAttacker), pUnreachableTarget(apUnreachableTarget) {}
    Actor * QAttacker() const { return pAttacker; }
    Actor * QUnreachableTarget() const { return pUnreachableTarget; }
protected:
    Actor * pAttacker;  // 0x0
    Actor * pUnreachableTarget;  // 0x8
};

class CombatPathStartedEvent : public CombatEventT<CombatPathStartedEvent> {
public:
    CombatPathStartedEvent(Actor * apActor, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & arspPath) : pActor(apActor), spPath(arspPath) {}
    Actor * QActor() const { return pActor; }
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & QPath() const { return spPath; }
protected:
    Actor * pActor;  // 0x0
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;  // 0x8
};

class CombatPathTeleportEvent : public CombatEventT<CombatPathTeleportEvent> {
public:
    CombatPathTeleportEvent(Actor * apActor) : pActor(apActor) {}
    Actor * QActor() const { return pActor; }
    static unsigned int GetClassType() {
        static unsigned int uiType = GenerateClassType("CombatPathTeleportEvent");
        return uiType;
    }
protected:
    Actor * pActor;  // 0x0
};

class CombatMovementEvent : public CombatEventT<CombatMovementEvent> {
public:
    CombatMovementEvent(Actor * apActor, const NiPoint3 & arLocation) : pActor(apActor), Location(arLocation) {}
    Actor * QActor() const { return pActor; }
    const NiPoint3 & QLocation() const { return Location; }
protected:
    Actor * pActor;  // 0x0
    NiPoint3 Location;  // 0x8
};

class CombatMotionStateChangeEvent : public CombatEventT<CombatMotionStateChangeEvent> {
public:
    enum MOTION_STATE {
        MOTION_DRIVEN,
        ANIMATION_DRIVEN,
        ALLOW_ROTATION,
    };
protected:
    CombatMotionStateChangeEvent(const CombatMotionStateChangeEvent &);
public:
    CombatMotionStateChangeEvent(Actor & arActor, CombatMotionStateChangeEvent::MOTION_STATE aePreviousState, CombatMotionStateChangeEvent::MOTION_STATE aeNewState) : rActor(arActor), ePreviousState(aePreviousState), eNewState(aeNewState) {}
    Actor & QActor() const { return rActor; }
    CombatMotionStateChangeEvent::MOTION_STATE QPreviousState() const { return ePreviousState; }
    CombatMotionStateChangeEvent::MOTION_STATE QNewState() const { return eNewState; }
protected:
    CombatMotionStateChangeEvent & operator=(const CombatMotionStateChangeEvent &);
    Actor & rActor;  // 0x0
    CombatMotionStateChangeEvent::MOTION_STATE ePreviousState;  // 0x8
    CombatMotionStateChangeEvent::MOTION_STATE eNewState;  // 0xc
};

class CombatAnimationEvent : public CombatEventT<CombatAnimationEvent> {
public:
    CombatAnimationEvent(Actor & arActor, const BSFixedString & arEvent, const BSFixedString & arPayload) : rActor(arActor), Event(arEvent), Payload(arPayload) {}
    Actor & QActor() const { return rActor; }
    const BSFixedString & QEvent() const { return Event; }
    const BSFixedString & QPayload() const { return Payload; }
protected:
    void operator=(const CombatAnimationEvent &);
    Actor & rActor;  // 0x0
    BSFixedString Event;  // 0x8
    BSFixedString Payload;  // 0x10
};

class CombatAreaChangedEvent : public CombatEventT<CombatAreaChangedEvent> {
protected:
    CombatAreaChangedEvent(const CombatAreaChangedEvent & arActor);
public:
    CombatAreaChangedEvent(Actor & arActor) : rActor(arActor) {}
    Actor & QActor() const { return rActor; }
protected:
    CombatAreaChangedEvent & operator=(const CombatAreaChangedEvent &);
    Actor & rActor;  // 0x0
};

class CombatHoldPositionAreaInvalidatedEvent : public CombatEventT<CombatHoldPositionAreaInvalidatedEvent> {
protected:
    CombatHoldPositionAreaInvalidatedEvent(const CombatHoldPositionAreaInvalidatedEvent &);
public:
    CombatHoldPositionAreaInvalidatedEvent(Actor & arActor, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahArea, int aiAreaType) : rActor(arActor), hArea(ahArea), iAreaType(aiAreaType) {}
    Actor & QActor() const { return rActor; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QArea() const { return hArea; }
    int QAreaType() const { return iAreaType; }
protected:
    CombatHoldPositionAreaInvalidatedEvent & operator=(const CombatHoldPositionAreaInvalidatedEvent &);
    Actor & rActor;  // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hArea;  // 0x8
    unsigned int iAreaType;  // 0xc
};

class CombatActorKilledEvent : public CombatEventT<CombatActorKilledEvent> {
protected:
    CombatActorKilledEvent(const CombatActorKilledEvent &);
public:
    CombatActorKilledEvent(Actor & arActor, Actor * apAttacker) : rActor(arActor), pAttacker(apAttacker) {}
    Actor & QActor() const { return rActor; }
    Actor * QAttacker() const { return pAttacker; }
protected:
    CombatActorKilledEvent & operator=(const CombatActorKilledEvent &);
    Actor & rActor;  // 0x0
    Actor * pAttacker;  // 0x8
};

class CombatGroupMergedEvent : public CombatEventT<CombatGroupMergedEvent> {
protected:
    CombatGroupMergedEvent(const CombatGroupMergedEvent &);
public:
    CombatGroupMergedEvent(CombatGroup & arNewGroup, CombatGroup & arMergingGroup) : rNewGroup(arNewGroup), rMergingGroup(arMergingGroup) {}
    CombatGroup & QNewGroup() const { return rNewGroup; }
    CombatGroup & QMergingGroup() const { return rMergingGroup; }
protected:
    CombatGroupMergedEvent & operator=(const CombatGroupMergedEvent &);
    CombatGroup & rNewGroup;  // 0x0
    CombatGroup & rMergingGroup;  // 0x8
};

class CombatMovementRequestEvent : public CombatEventT<CombatMovementRequestEvent> {
public:
    CombatMovementRequestEvent(CombatMovementRequest * apRequest) : spRequest(apRequest) {}
    const NiPointer<CombatMovementRequest> & QRequest() const { return spRequest; }
protected:
    NiPointer<CombatMovementRequest> spRequest;  // 0x0
};
