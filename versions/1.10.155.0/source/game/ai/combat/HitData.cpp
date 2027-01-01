#include "bshavok/bhkcharactercontroller.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/combat/vats.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/world/tesobjectrefr.h"

HitData::HitData() : Weapon(0, 0), pDamageTypesA(0), EquipIndex(-1) {
    ClearData();
}

HitData::HitData(const HitData &arThat) : Weapon(0, 0), pDamageTypesA(0), EquipIndex(0xFFFFFFFF) {
    Copy(arThat);
}

void HitData::InitializeHitData(Actor *apAggressor, Actor *apTarget, float afDamage) {
    if (apAggressor) {
        SetAggressor(apAggressor->GetActorHandle());
        SetSourceRef(apAggressor->GetHandle());
    }
    if (apTarget)
        SetTarget(apTarget->GetActorHandle());
    fHealthDamage = afDamage;
    fTotalDamage = afDamage;
    ReduceDamage(false);
    DetermineOutcome();
}

void HitData::SetAllDamageToZero() {
    uiFlags &= 0xFFFFFE07;
    SetHealthDamage(0.0f);
    SetTotalDamage(0.0f);
    SetTargetedLimbDamage(0.0f);
    fResistedPhysicalDamage = 0.0f;
    fResistedTypedDamage = 0.0f;
    SetStagger(STAGGER_NONE);
}

void HitData::SetAttackData(const NiPointer<BGSAttackData> &arspAttackData) {
    spAttackData = arspAttackData;
}

void HitData::SetHitBody(bhkNPCollisionObject *apColObj) {
    ImpactData.spColObj = apColObj;
}
