#include "bsanimation/animationstancedata.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actor_combat.local.h"
#include "game/ai/actordef.h"
#include "game/ai/actorpackage.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/hitdata.h"
#include "game/gameenums.h"
#include "game/magic/magicutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/package.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/bgsattackdataform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/globalfunc.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { void CombatSpellApplySuccessCallback(MagicItem &arSpell, TESObjectREFR *apTarget, unsigned int __formal); }
namespace PowerArmor { TESCombatStyle *GetCombatStyle(); }
namespace ActorUtils { void ApplyActorRotation(const NiPoint3 &arActorRotation, NiPoint3 &arVector); }
namespace Bleedout { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ContractedDisease { namespace { BSTEventSource<Event> &QEventSource(); } }

SettingT<INISettingCollection> bCombatDisableAmmoUsage("bCombatDisableAmmoUsage:Combat", false);

namespace CachedUtils {

void SetCachedDPS(const Actor &arOwner, float afDPS) {
    CachedValues *pCachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pCachedValues) {
        pCachedValues->iFlags |= CachedValues::CVF_DPS;
        pCachedValues->fCachedDPS = afDPS;
    }
}

void SetCachedOwnerIsInCombatantFaction(const Actor &arOwner, bool abVal) {
    CachedValues *pCachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pCachedValues) {
        if (abVal)
            pCachedValues->uiBooleanValues |= CachedValues::CVF_DPS;
        else
            pCachedValues->uiBooleanValues &= ~CachedValues::CVF_DPS;
        pCachedValues->iFlags |= CachedValues::CVF_OWNER_IS_IN_COMBATANT_FACTION;
    }
}

}  // namespace CachedUtils

namespace Bleedout { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace Bleedout

namespace Bleedout {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfBleedout(Actor *apBleeder) {
    QEventSource().Notify(Event(apBleeder));
}

}  // namespace Bleedout

namespace ContractedDisease { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace ContractedDisease

namespace ContractedDisease {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfContractedDisease() {
    QEventSource().Notify(Event());
}

}  // namespace ContractedDisease

float Actor::GetBleedoutTimer() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetBleedoutTimer();
    return 0.0f;
}

void Actor::SetBleedoutTimer(float afBleedoutTimer) {
    if (pCurrentProcess)
        pCurrentProcess->SetBleedoutTimer(afBleedoutTimer);
}

float Actor::GetBleedoutRate() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetBleedoutRate();
    return 0.0f;
}

void Actor::SetBleedoutRate(float afBleedoutRate) {
    if (pCurrentProcess)
        pCurrentProcess->SetBleedoutRate(afBleedoutRate);
}

void Actor::SetBleedoutMaxHealth(float afValue) {
    if (pCurrentProcess)
        pCurrentProcess->SetBleedoutMaxHealth(afValue);
}

float Actor::GetBleedoutMaxHealth() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetBleedoutMaxHealth();
    return 0.0f;
}

void Actor::SetBleedoutAttacker(BSPointerHandle<Actor> ahAttacker) {
    AIProcess *pAIProcess = pCurrentProcess;
    if (!pAIProcess)
        return;
    BSPointerHandle<Actor> outputValue = ahAttacker;
    pAIProcess->SetBleedoutAttacker(*reinterpret_cast<BSPointerHandle<Actor> *>(&outputValue));
}

bool Actor::CheckBleedout(Actor *apAttacker, float afCurrentHealth) {
    return false;
}

void Actor::UpdateBleedout(float afDelta) {
    if (nLifeState == 8)
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
}

bool Actor::HasBeenAttacked() {
    return pCurrentProcess->HasBeenAttacked();
}

void Actor::SetBeenAttacked(bool abFlag) {
    if (pCurrentProcess)
        pCurrentProcess->SetBeenAttacked(abFlag);
}

void Actor::StartPowerAttackCoolDown() {
}

bool Actor::IsPowerAttackCoolingDown() const {
    return false;
}

SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);

void Actor::DoCombatSpellApply(MagicItem &arSpell, TESObjectREFR *apTarget) {
    bool bapply = arSpell.GetSpellType() == MagicSystem::DISEASE;
    bool bdisease = true;
    if (bapply)
        bdisease = MagicFormulas::CalcDiseaseTransferChance(100) > RandomFloat(0.0f, 100.0f);
    if (!bdisease)
        return;
    MagicUtilities::QuickReleaseParameters params(&arSpell, apTarget);
    if (bapply && apTarget) {
        if (apTarget->QIsPlayer())
            params.pSuccessCallback = CombatSpellApplySuccessCallback;
    }
    QuickRelease(params);
}

bool Actor::IsInCombat() const {
    CombatController *target = pCombatController;
    if (target) {
        if (!target->QInactive())
            return true;
    }
    return false;
}

bool Actor::IsInActiveCombat() const {
    if (const_cast<Actor *>(this)->IsInCombat()) {
        AIProcess *pAIProcess = pCurrentProcess;
        if (pAIProcess) {
            if (pAIProcess->GetIgnoringCombat())
                return false;
        }
        return true;
    }
    return false;
}

bool Actor::IsIgnoringCombat() const {
    AIProcess *ptr = pCurrentProcess;
    if (ptr) {
        if (ptr->GetIgnoringCombat())
            return true;
    }
    return false;
}

namespace {

void ReviveEssentialActor(Actor &arActor) {
    if (arActor.GetEssential(true) && !arActor.IsDead(false))
        arActor.RestoreFullHealthAndConditions();
}

}  // namespace

void Actor::SetNoBleedoutRecovery(bool abVal) {
    unsigned int flags = uiFlags;
    unsigned char wasSet = flags >> 5 & 1;
    if (abVal)
        flags |= 0x20;
    else
        flags &= ~0x20;
    uiFlags = flags;
    if (wasSet && !abVal) {
        if (!IsInCombat()) {
            if (GetEssential(true)) {
                if (!IsDead(false))
                    RestoreFullHealthAndConditions();
            }
        }
    }
}

const NiPointer<BGSAttackDataMap> &Actor::GetAttackDataMap() const {
    TESRace *prace = spExtraList->GetPowerArmorRace();
    if (prace)
        return prace->QAttackDataMap();
    return GetActorBase()->QAttackDataMap();
}

BGSObjectInstanceT<TESObjectWEAP> Actor::GetCurrentWeapon(BGSEquipIndex aEquipIndex) const {
    return const_cast<Actor *>(this)->GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
}

GetCurrentWeaponHealthPctFunctor::GetCurrentWeaponHealthPctFunctor(const BGSEquipSlot *apEquipSlot) : pCurrentObject(0),
                                                                   pEquipSlot(apEquipSlot), fHealth(0.0f), eResult(BSContainer::Continue) {}

float GetCurrentWeaponHealthPctFunctor::QHealthPct() const {
    return fHealth;
}

HitData *Actor::GetLastHitData() {
    if (pCurrentProcess)
        return pCurrentProcess->GetLastHitData();
    return 0;
}

void Actor::SetLastHitData(const HitData &arData) {
    AutoMemContext tempMemContext(MC_AI_COMBAT, false, __FILE__, __LINE__);
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->SetLastHitData(arData);
}

void Actor::ClearLastHitData() {
    AutoMemContext tempMemContext(MC_AI_COMBAT, false, __FILE__, __LINE__);
    if (GetCurrentAIProcess())
        GetCurrentAIProcess()->ClearLastHitData();
}

TESCombatStyle *Actor::GetCombatStyle() const {
    TESCombatStyle *pcombatStyle = spExtraList->GetCombatStyle();
    if (pcombatStyle)
        return pcombatStyle;
    if (PowerArmor::QActorInPowerArmor(*this)) {
        pcombatStyle = PowerArmor::GetCombatStyle();
        if (pcombatStyle)
            return pcombatStyle;
    }
    if (pCurrentProcess && pCurrentProcess->GetActorPackage().GetTESPackage()) {
        pcombatStyle = pCurrentProcess->GetActorPackage().GetTESPackage()->GetCombatStyle();
        if (pcombatStyle)
            return pcombatStyle;
    }
    return GetActorBase()->GetCombatStyle();
}

void Actor::SetCombatStyle(TESCombatStyle *apCombatStyle) {
    ExtraDataList *pExtraDataList = spExtraList.GetPtr();
    pExtraDataList->SetCombatStyle(apCombatStyle);
    AddChange(-2147483648);
    CombatController *pcombatController = QCombatController();
    if (pcombatController)
        pcombatController->UpdateCurrentCombatStyle();
}

CombatGroup *Actor::GetCombatGroup() const {
    return QCombatController() ? QCombatController()->GetCombatGroup() : 0;
}

void Actor::SetCombatGroup(CombatGroup *apGroup) {
    if (QCombatController())
        QCombatController()->SetCombatGroup(apGroup);
}

bool Actor::CheckValidTarget(TESObjectREFR &arRef) const {
    if (const_cast<Actor *>(this)->IsInCombat()) {
        AIProcess *pAIProcess = pCurrentProcess;
        if (pAIProcess) {
            if (!pAIProcess->GetIgnoringCombat())
                return pCombatController->CheckValidTarget(arRef);
            return true;
        }
        return pCombatController->CheckValidTarget(arRef);
    }
    return true;
}

namespace {

hknpBSIgnorePoseBoundForActorsInFurnitureCollector::~hknpBSIgnorePoseBoundForActorsInFurnitureCollector() {}

}  // namespace

bool Actor::IsLeftCastReady() const {
    bool bcastReady = false;
    GetGraphVariable(FixedStrings::strIsLeftCastReady, bcastReady);
    return bcastReady;
}

bool Actor::IsRightCastReady() const {
    bool bcastReady = false;
    GetGraphVariable(FixedStrings::strIsRightCastReady, bcastReady);
    return bcastReady;
}

bool Actor::IsEquipReady() const {
    bool bequipReady = true;
    GetGraphVariable(20, bequipReady);
    return bequipReady;
}

bool Actor::IsMeleeAttacking() const {
    return nMeleeAttackState != 0;
}

bool Actor::IsMidMeleeAttack() const {
    unsigned int v = nMeleeAttackState;
    return v == 1 || v == 2 || v == 3;
}

bool Actor::IsBashing() const {
    return nMeleeAttackState == 6;
}

bool Actor::CanEquip() const {
    bool bequipReady = true;
    GetGraphVariable(20, bequipReady);
    return bequipReady;
}

bool Actor::InKillMove() const {
    return uiFlags & 0x4000 ? true : false;
}

void Actor::StartDeferredKill(bool abFromScript) {
    if (pCurrentProcess)
        pCurrentProcess->StartDeferredKill(abFromScript);
}

void Actor::AddDeferredKill() {
    AIProcess *target = pCurrentProcess;
    if (target)
        target->AddDeferredKill(*this);
}

void Actor::EndDeferredKill(bool abFromScript) {
    if (pCurrentProcess)
        pCurrentProcess->EndDeferredKill(abFromScript, *this);
}

bool Actor::IsDeferredKill() {
    if (pCurrentProcess)
        return pCurrentProcess->IsDeferredKill();
    return false;
}

ACTOR_COMBAT_STATE Actor::GetCombatState() const {
    if (const_cast<Actor *>(this)->IsInCombat()) {
        CombatGroup *pcombatGroup = const_cast<Actor *>(this)->GetCombatGroup();
        if (pcombatGroup) {
            if (pcombatGroup->IsSearching())
                return ACTOR_COMBAT_STATE_SEARCHING;
        }
        return ACTOR_COMBAT_STATE_COMBAT;
    }
    return ACTOR_COMBAT_STATE_NONE;
}

const NiPointer<BGSAttackData> &Actor::GetCurrentAttackData() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetAttackData();
    return BGSAttackData::QNull();
}

bool Actor::GetCurrentEquipmentArray(BSScrapArray<const IKeywordFormBase *> &arEquipmentArray) const {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess)
        pAIProcess->GetCurrentEquipmentArray(this, arEquipmentArray);
    return arEquipmentArray.QSize() > 0;
}

bool Actor::GetStanceLocation(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance &arStance, const NiPoint3 &arActorLocation,
    const NiPoint3 &arActorRotation, NiPoint3 &arStanceLocation) const {
    NiPoint3 stanceLocationOffset = NiPoint3::ZERO;
    if (const_cast<Actor *>(this)->GetStanceLocationOffset(aeStanceLocation, arStance, stanceLocationOffset)) {
        ActorUtils::ApplyActorRotation(arActorRotation, stanceLocationOffset);
        stanceLocationOffset.x += arActorLocation.x;
        stanceLocationOffset.y += arActorLocation.y;
        stanceLocationOffset.z += arActorLocation.z;
        arStanceLocation = stanceLocationOffset;
        return true;
    }
    return false;
}

float Actor::GetStanceLocationHeight(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance &arStance) const {
    if (pCurrentProcess) {
        const AnimationStanceNodeLocationData<NiPoint3> *pnodeLocationData = pCurrentProcess->GetNodeLocationData(arStance.QStanceKey());
        if (pnodeLocationData)
            return pnodeLocationData->QStanceLocation(aeStanceLocation).z;
    }
    return 0.0f;
}

bool Actor::CanUseGunState(GUN_STATE aeGunState) const {
    bool bResult = false;
    switch (aeGunState) {
    case GUN_STATE_RELAXED:
        bResult = TESIdleManager::QInstance().HasAction(this,
            static_cast<const BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_GUN_RELAXED)));
        break;
    case GUN_STATE_DOWN:
        bResult = TESIdleManager::QInstance().HasAction(this,
            static_cast<const BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_GUN_DOWN)));
        break;
    case GUN_STATE_ALERT:
        bResult = TESIdleManager::QInstance().HasAction(this,
            static_cast<const BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_GUN_ALERT)));
        break;
    case GUN_STATE_READY:
        bResult = TESIdleManager::QInstance().HasAction(this,
            static_cast<const BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_GUN_READY)));
        break;
    case GUN_STATE_SIGHTED:
        bResult = TESIdleManager::QInstance().HasAction(this,
            static_cast<const BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_SIGHTED)));
        break;
    }
    return bResult;
}
