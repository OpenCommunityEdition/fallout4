#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"

class Actor;
class HitData;
struct BGSActorCellEvent;
struct BGSActorDeathEvent;
struct BGSActorEvent;
struct BGSCombatImpactEvent;
template <class T, class U> class BSPointerHandle;
template <int T, int U> class BSUntypedPointerHandle;

struct BGSActorEvent {
    BGSActorEvent(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > & arActor) : hActor(arActor) {}
private:
    const BGSActorEvent & operator=(const BGSActorEvent &);
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;  // 0x0
};

struct BGSActorDeathEvent : public BGSActorEvent {
    BGSActorDeathEvent(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &arVictim, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &arAttacker, const float afDamage)
        : BGSActorEvent(arVictim), hAttacker(arAttacker), fDamage(afDamage) {}
private:
    const BGSActorDeathEvent & operator=(const BGSActorDeathEvent &);
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAttacker;  // 0x4
    float fDamage;  // 0x8
};

struct BGSActorCellEvent : public BGSActorEvent {
    enum CELL_EVENT_TYPE {
        ENTERING_CELL,
        EXITING_CELL,
    };
    BGSActorCellEvent(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &arActor, unsigned int auiCellID, BGSActorCellEvent::CELL_EVENT_TYPE aeType)
        : BGSActorEvent(arActor), uiCellID(auiCellID), eType(aeType) {}
private:
    const BGSActorCellEvent & operator=(const BGSActorCellEvent &);
public:
    unsigned int uiCellID;  // 0x4
    BGSActorCellEvent::CELL_EVENT_TYPE eType;  // 0x8
};

struct BGSFootstepEvent : public BGSActorEvent {
    BGSFootstepEvent(const BSFixedString &arTag, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &arActor)
        : BGSActorEvent(arActor), Tag(arTag) {}
    BSFixedString Tag;  // 0x8
};

struct BGSCombatImpactEvent {
    BGSCombatImpactEvent(const HitData & arHitDescription) : rHitDescription(arHitDescription) {}
private:
    const BGSCombatImpactEvent & operator=(const BGSCombatImpactEvent &);
public:
    const HitData & rHitDescription;  // 0x0
};
