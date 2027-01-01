#include "bsanimation/animationstancedata.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.inl"
#include "bscore/bscoretypes.h"
#include "bscore/bsrandom.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bshavok/bhkcharactercontroller.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/actor_combat.local.h"
#include "game/ai/actordef.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/cachedvalues.h"
#include "game/ai/combat/aimmodel.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatthreatmap.h"
#include "game/ai/combat/hitdata.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/powerarmor.h"
#include "game/gameenums.h"
#include "game/magic/magicutilities.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgssaveloadgame.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/bgsattackdata.h"
#include "shared/ai/package.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/enums.h"
#include "shared/misc/globalfunc.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { void CombatSpellApplySuccessCallback(MagicItem &arSpell, TESObjectREFR *apTarget, unsigned int __formal); }
namespace Bleedout { namespace { BSTEventSource<Event> &QEventSource(); } }
namespace ContractedDisease { namespace { BSTEventSource<Event> &QEventSource(); } }
extern BGSSaveLoadGame *pSaveLoadGame;
unsigned int SetFlag(unsigned int aFlag, unsigned int aSet, bool abTF);
extern TESObjectWEAP *pDefaultUnarmedWeapon;
#undef BS_FILE
#define BS_FILE "AI\\Actor_Combat.cpp"
namespace CachedUtils { float GetCachedDPS(const Actor &arOwner); }
namespace CachedUtils { void SetCachedDPS(const Actor &arOwner, float afDPS); }
namespace InteractionUtils { bool CollectCombatData(const TESRace &arRace, SEX aeSex, const IKeywordFormBase *apActor, const BSScrapArray<IKeywordFormBase const *> &arWeaponA, BSScrapArray<InteractionUtils::InteractionCombatData> &arCombatData); }
namespace InteractionUtils { bool CollectCombatData(const TESRace &arRace, SEX aeSex, const SubgraphIdentifier &arIdentifierC, BSScrapArray<InteractionUtils::InteractionCombatData> &arCombatData); }
namespace ActorUtils { void ApplyActorRotation(const NiPoint3 &arActorRotation, NiPoint3 &arVector); }

SettingT<INISettingCollection> bCombatDisableAmmoUsage("bCombatDisableAmmoUsage:Combat", false);

namespace CachedUtils {

void SetCachedDPS(const Actor &arOwner, float afDPS) {
    CachedValues *pCachedValues = arOwner.GetCurrentAIProcess() ? arOwner.GetCurrentAIProcess()->QCachedValues() : 0;
    if (pCachedValues) {
        pCachedValues->iFlags |= CachedValues::CVF_DPS;
        pCachedValues->fCachedDPS = afDPS;
    }
}

bool GetCachedOwnerIsInCombatantFaction(const Actor &arOwner) {
    AIProcess *pprocess = arOwner.GetCurrentAIProcess();
    CachedValues *pcachedValues = pprocess ? pprocess->QCachedValues() : nullptr;
    return pcachedValues && !pcachedValues->IsDirty(CachedValues::CVF_OWNER_IS_IN_COMBATANT_FACTION) ? pcachedValues->QBooleanValue(CachedValues::BCV_OWNER_IS_IN_COMBATANT_FACTION) :
                                                                                                       arOwner.CalculateCachedOwnerIsInCombatantFaction();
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

void Actor::HandleHealthDamage(Actor *apAttacker, float afDamage) {
    if (!IsDead(false)) {
        if (GetActorValue(ActorValue::QHEALTH()) <= 0.0f)
            Kill(apAttacker, afDamage, true, false);
    }
}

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
    return pCurrentProcess ? pCurrentProcess->GetBleedoutRate() : 0.0f;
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
    if (pCurrentProcess)
        pCurrentProcess->SetBleedoutAttacker(ahAttacker);
}

BSPointerHandle<Actor> Actor::GetBleedoutAttacker() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetBleedoutAttacker();
    return BSUntypedPointerHandle<>::hNull;
}

bool Actor::WouldKill(float afDamage) {
    float fhealth = GetActorValue(ActorValue::QHEALTH());
    return fhealth - afDamage <= 0.0f;
}

bool Actor::CheckBleedout(Actor *apAttacker, float afCurrentHealth) {
    return false;
}

void Actor::UpdateBleedout(float afDelta) {
    if (GetLifeState() == ACTOR_LIFE_STATE_BLEEDOUT)
        SetLifeState(ACTOR_LIFE_STATE_ALIVE);
}

void Actor::HandleBleedoutHealthModification(float afOriginalHealth, float afDelta) {
    if (afDelta > 0.0f && afOriginalHealth + afDelta >= GetBleedoutMaxHealth() && !QNoBleedoutRecovery())
        SetEssentialDown(false);
}

bool Actor::HasBeenAttacked() {
    return pCurrentProcess->HasBeenAttacked();
}

void Actor::SetBeenAttacked(bool abFlag) {
    if (pCurrentProcess)
        pCurrentProcess->SetBeenAttacked(abFlag);
}

SweepAttackFunctor::SweepAttackFunctor(Actor *apAttacker, Actor *apPrimaryTarget, BGSAttackData *apAttackData, BGSEquipIndex aEquipIndex)
    : pAttacker(apAttacker), pPrimaryTarget(apPrimaryTarget), pAttackData(apAttackData), EquipIndex(aEquipIndex) {
    fAttackReach = pAttacker->GetAttackReach(apAttacker->GetCurrentWeapon(aEquipIndex));
}

void Actor::StartMeleeAttack(BGSEquipIndex aEquipIndex, const NiPointer<BGSAttackData> &arspAttackData) {
    SetAttackState(aEquipIndex, arspAttackData->QFlag(BGSAttackData::BASH_ATTACK) ? ATTACK_STATE_BASH : ATTACK_STATE_DRAW);
    CombatThreatMap::QInstance().AddThreat(this, GetCurrentWeapon(aEquipIndex), arspAttackData);
}

void Actor::AnticipateMeleeAttack(BGSEquipIndex aEquipIndex) {
    if (pCurrentProcess)
        pCurrentProcess->SaveWeaponLastPos(aEquipIndex, GetWeaponPosition(aEquipIndex));
    Actor *ptarget = FindMeleeTarget(GetCurrentWeapon(aEquipIndex));
    if (ptarget)
        ptarget->AnticipateHit(this);
}

void Actor::StartPowerAttackCoolDown() {}

bool Actor::IsPowerAttackCoolingDown() const {
    return false;
}

void Actor::MeleeAttack(BGSEquipIndex aEquipIndex, bool abInCombatAttack) {
    TaskQueueInterface::GetInstance()->QueueActorMeleeAttack(this, aEquipIndex, abInCombatAttack);
}

SettingT<INISettingCollection> bPlayerAlwaysStaggered("bPlayerAlwaysStaggered:Combat", true);

void Actor::HitMe(const HitData &arData) {
    TaskQueueInterface::GetInstance()->QueueActorHitMe(this, arData);
}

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

BSSpinLock StartCombatSpinLock;

bool Actor::IsInCombat() const {
    return pCombatController && !pCombatController->QInactive();
}

bool Actor::IsInActiveCombat() const {
    return IsInCombat() && !IsIgnoringCombat();
}

bool Actor::IsIgnoringCombat() const {
    return pCurrentProcess && pCurrentProcess->GetIgnoringCombat();
}

void Actor::HandleCombatProcessLevelChange(PROCESS_TYPE aeOldLevel, PROCESS_TYPE aeNewLevel) {
    if (!pSaveLoadGame->GetSaveGameLoading() || pSaveLoadGame->GetInitingForms()) {
        CombatController *pcombatController = QCombatController();
        if (pcombatController)
            pcombatController->ChangeProcessLevel(aeOldLevel, aeNewLevel);
    }
}

namespace {

void ReviveEssentialActor(Actor &arActor) {
    if (arActor.GetEssential(true) && !arActor.IsDead(false))
        arActor.RestoreFullHealthAndConditions();
}

}  // namespace

void Actor::SetNoBleedoutRecovery(bool abVal) {
    bool bpreviousVal = QNoBleedoutRecovery();
    SetFlag(BOOL_NO_BLEEDOUT_RECOVERY, abVal);
    if (bpreviousVal && !abVal && !IsInCombat())
        ReviveEssentialActor(*this);
}

float Actor::GetBaseDamageResistance(const ActorValueOwner *apActor, const ActorValueInfo &) {
    Actor *pactor = const_cast<Actor *>(static_cast<const Actor *>(apActor));
    return pactor->CalcArmorRating();
}

float Actor::GetArmorRating() const {
    return GetActorValue(ActorValue::QDAMAGE_RESISTANCE());
}

const NiPointer<BGSAttackDataMap> &Actor::GetAttackDataMap() const {
    TESRace *prace = QExtra().GetPowerArmorRace();
    return prace ? prace->QAttackDataMap() : GetActorBase()->QAttackDataMap();
}

BGSObjectInstanceT<TESObjectWEAP> Actor::GetCurrentWeapon(BGSEquipIndex aEquipIndex) const {
    return GetCurrentItem<TESObjectWEAP, WEAP_ID>(aEquipIndex);
}

BGSObjectInstanceT<TESObjectWEAP> Actor::GetCurrentMeleeAttackWeapon() const {
    BGSObjectInstanceT<TESObjectWEAP> currentWeapon(nullptr, nullptr);
    if (pCurrentProcess && GetMeleeAttackState() != ATTACK_STATE_NONE) {
        pCurrentProcess->ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            if (arWeapon.QData()->QAttackState() != ATTACK_STATE_NONE) {
                currentWeapon = arWeapon.QWeapon();
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        });
    }
    return currentWeapon;
}

BGSObjectInstanceT<TESObjectWEAP> Actor::GetUnarmedWeapon() const {
    TESRace *prace = GetVisualsRace();
    return BGSObjectInstanceT<TESObjectWEAP>(prace->QUnarmedWeapon() ? prace->QUnarmedWeapon() : pDefaultUnarmedWeapon, nullptr);
}

BGSEquipIndex Actor::GetCurrentMeleeAttackEquipIndex() const {
    BGSEquipIndex equipIndex = BGSEquipIndex::INVALID;
    if (pCurrentProcess && GetMeleeAttackState() != ATTACK_STATE_NONE) {
        pCurrentProcess->ForEachEquippedWeapon([&](const EquippedWeapon &arWeapon) -> BSContainer::ForEachResult {
            if (arWeapon.QData()->QAttackState() != ATTACK_STATE_NONE) {
                equipIndex = arWeapon.QEquipIndex();
                return BSContainer::Stop;
            }
            return BSContainer::Continue;
        });
    }
    return equipIndex;
}

GetCurrentWeaponHealthPctFunctor::GetCurrentWeaponHealthPctFunctor(const BGSEquipSlot *apEquipSlot) : pCurrentObject(0),
                                                                   pEquipSlot(apEquipSlot), fHealth(0.0f), eResult(BSContainer::Continue) {}

BSContainer::ForEachResult GetCurrentWeaponHealthPctFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.IsEquipped()) {
        BGSInventoryEquipSlotIndex slotIndex =
            BGSEquipType::GetEquipSlotIndex(BGSObjectInstance(pCurrentObject, arStack.QExtra().GetInstanceData()), pEquipSlot);
        if (arStack.IsEquipped(slotIndex)) {
            fHealth = arStack.QExtra().HasExtra(EXTRA_HEALTH) ? BSMAX(0.0f, BSMIN(1.0f, arStack.QExtra().GetHealthPerc())) : 1.0f;
            eResult = BSContainer::Stop;
        }
    }
    return eResult;
}

BSContainer::ForEachResult GetCurrentWeaponHealthPctFunctor::operator()(const BGSInventoryItem &arEquippedItem) {
    if (arEquippedItem.QObject() && arEquippedItem.QObject()->GetFormType() == WEAP_ID)
        arEquippedItem.ForEachStack(*this);
    return eResult;
}

float GetCurrentWeaponHealthPctFunctor::QHealthPct() const {
    return fHealth;
}

float Actor::GetCurrentWeaponHealthPct(BGSEquipIndex aEquipIndex) const {
    GetCurrentWeaponHealthPctFunctor getCurrentWeaponHealthPct(GetEquipSlot(aEquipIndex));
    ForEachEquippedItem(getCurrentWeaponHealthPct);
    return getCurrentWeaponHealthPct.QHealthPct();
}

TESObjectLIGH *Actor::GetCurrentTorch(BGSEquipIndex aEquipIndex) const {
    return GetCurrentItem<TESObjectLIGH, LIGH_ID>(aEquipIndex).QObject();
}

BGSObjectInstanceT<TESObjectARMO> Actor::GetCurrentShield() const {
    BGSObjectInstanceT<TESObjectARMO> shield(nullptr, nullptr);
    const BSTSmartPointer<BipedAnim> &spbiped = GetBiped();
    if (spbiped) {
        BIPOBJECT *pobject = spbiped->GetShieldObject();
        if (pobject)
            shield = BGSObjectInstanceT<TESObjectARMO>(pobject->Parent);
    }
    return shield;
}

HitData *Actor::GetLastHitData() {
    return pCurrentProcess ? pCurrentProcess->GetLastHitData() : nullptr;
}

void Actor::SetLastHitData(const HitData &arData) {
    AutoMemContext tempMemContext(MC_AI_COMBAT, true, BS_FILE, 2493);
    if (pCurrentProcess)
        pCurrentProcess->SetLastHitData(arData);
}

void Actor::ClearLastHitData() {
    AutoMemContext tempMemContext(MC_AI_COMBAT, true, BS_FILE, 2501);
    if (pCurrentProcess)
        pCurrentProcess->ClearLastHitData();
}

TESCombatStyle *Actor::GetCombatStyle() const {
    TESCombatStyle *pcombatStyle = QExtra().GetCombatStyle();
    if (!pcombatStyle && PowerArmor::QActorInPowerArmor(*this))
        pcombatStyle = PowerArmor::GetCombatStyle();
    if (!pcombatStyle && pCurrentProcess && pCurrentProcess->GetCurrentPackage())
        pcombatStyle = pCurrentProcess->GetCurrentPackage()->GetCombatStyle();
    if (!pcombatStyle)
        pcombatStyle = GetActorBase()->GetCombatStyle();
    return pcombatStyle;
}

void Actor::SetCombatStyle(TESCombatStyle *apCombatStyle) {
    QExtra().SetCombatStyle(apCombatStyle);
    AddChange(0x80000000);
    CombatController *pcombatController = QCombatController();
    if (pcombatController)
        pcombatController->UpdateCurrentCombatStyle();
}

bool Actor::IsInCombatantFaction() const {
    return CachedUtils::GetCachedOwnerIsInCombatantFaction(*this);
}

Actor *Actor::IsInCombatWithGuard() {
    CombatGroup *pgroup = GetCombatGroup();
    return pgroup ? pgroup->IsInCombatWithGuard() : nullptr;
}

CombatGroup *Actor::GetCombatGroup() const {
    CombatController *pcombatController = QCombatController();
    return pcombatController ? pcombatController->GetCombatGroup() : nullptr;
}

void Actor::SetCombatGroup(CombatGroup *apGroup) {
    CombatController *pcombatController = QCombatController();
    if (pcombatController)
        pcombatController->SetCombatGroup(apGroup);
}

bool Actor::CheckValidTarget(TESObjectREFR &arRef) const {
    return IsInActiveCombat() ? pCombatController->CheckValidTarget(arRef) : true;
}

float Actor::GetDamagePerSecond(Actor *apTarget) {
    float fdamagePerSecond;
    if (apTarget) {
        ActorKnowledge *pactorKnowledge = CreateActorKnowledge(apTarget);
        fdamagePerSecond = pactorKnowledge ? pactorKnowledge->GetDamagePerSecond() : CalculateDamagePerSecond(apTarget);
    } else {
        fdamagePerSecond = CachedUtils::GetCachedDPS(*this);
    }
    return fdamagePerSecond;
}

float Actor::CalculateCachedDPS() const {
    float fdps = const_cast<Actor *>(this)->CalculateDamagePerSecond(nullptr);
    CachedUtils::SetCachedDPS(*this, fdps);
    return fdps;
}

float Actor::CalculateCombatStrength(Actor *apTarget) {
    float fdamagePerSecond = GetDamagePerSecond(apTarget);
    return GetActorValue(ActorValue::QHEALTH()) * fdamagePerSecond;
}

namespace {

hknpBSIgnorePoseBoundForActorsInFurnitureCollector::~hknpBSIgnorePoseBoundForActorsInFurnitureCollector() {}

}  // namespace

void Actor::CheckInCombat() {
    bhkCharacterController *pcon = GetCharController();
    if (pcon && !(pcon->GetFlag(0x10000000) ? true : false))
        pcon->SetFlag(0x4000, GetSpeedMult() == 0.0f || IsMovementAnimationDriven());
}

bool Actor::IsInCombatWithActor(Actor *apActor) const {
    CombatGroup *pcombatGroup = GetCombatGroup();
    return pcombatGroup ? pcombatGroup->IsTarget(apActor) : false;
}

bool Actor::IsAttackReady() const {
    bool battackReady = false;
    bool bdisableAttackReady = false;
    GetGraphVariable(26, battackReady);
    GetGraphVariable(27, bdisableAttackReady);
    return battackReady && !bdisableAttackReady;
}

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

bool Actor::IsAttacking(BGSEquipIndex aEquipIndex) const {
    bool bresult = aEquipIndex.QValid() ? GetAttackState(aEquipIndex) != ATTACK_STATE_NONE :
                                  ForEachAttackState([](ATTACK_STATE_ENUM, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex) -> BSContainer::ForEachResult {
                                      return BSContainer::Stop;
                                  }) == BSContainer::Stop;
    return bresult;
}

static bool IsAttackStateMidAttack(ATTACK_STATE_ENUM aeAttackState) {
    bool bresult = false;
    if (aeAttackState >= ATTACK_STATE_DRAW && aeAttackState <= ATTACK_STATE_HIT)
        bresult = true;
    else if (aeAttackState == ATTACK_STATE_BASH)
        bresult = true;
    else if (aeAttackState >= ATTACK_STATE_BOW_DRAW && aeAttackState <= ATTACK_STATE_BOW_RELEASED)
        bresult = true;
    else if (aeAttackState == ATTACK_STATE_FIRE || aeAttackState == ATTACK_STATE_FIRING)
        bresult = true;
    return bresult;
}

bool Actor::IsMidAttack(BGSEquipIndex aEquipIndex) const {
    bool bresult = aEquipIndex.QValid() ? IsAttackStateMidAttack(GetAttackState(aEquipIndex)) :
                                  ForEachAttackState([](ATTACK_STATE_ENUM aeAttackState, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex) -> BSContainer::ForEachResult {
                                      return IsAttackStateMidAttack(aeAttackState) ? BSContainer::Stop : BSContainer::Continue;
                                  }) == BSContainer::Stop;
    return bresult;
}

static bool IsAttackStateStartingAttack(ATTACK_STATE_ENUM aeAttackState) {
    bool bresult = false;
    if (aeAttackState >= ATTACK_STATE_DRAW && aeAttackState <= ATTACK_STATE_SWING)
        bresult = true;
    else if (aeAttackState == ATTACK_STATE_BASH)
        bresult = true;
    else if (aeAttackState >= ATTACK_STATE_BOW_DRAW && aeAttackState < ATTACK_STATE_BOW_RELEASED)
        bresult = true;
    else if (aeAttackState == ATTACK_STATE_FIRE)
        bresult = true;
    return bresult;
}

bool Actor::IsStartingAttack(BGSEquipIndex aEquipIndex) const {
    bool bresult = aEquipIndex.QValid() ? IsAttackStateStartingAttack(GetAttackState(aEquipIndex)) :
                                  ForEachAttackState([](ATTACK_STATE_ENUM aeAttackState, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex) -> BSContainer::ForEachResult {
                                      return IsAttackStateStartingAttack(aeAttackState) ? BSContainer::Stop : BSContainer::Continue;
                                  }) == BSContainer::Stop;
    return bresult;
}

bool Actor::IsMeleeAttacking() const {
    return GetMeleeAttackState() != ATTACK_STATE_NONE;
}

bool Actor::IsStartingMeleeAttack() const {
    ATTACK_STATE_ENUM eattackState = GetMeleeAttackState();
    return eattackState == ATTACK_STATE_DRAW || eattackState == ATTACK_STATE_SWING;
}

bool Actor::IsMidMeleeAttack() const {
    ATTACK_STATE_ENUM eattackState = GetMeleeAttackState();
    return eattackState == ATTACK_STATE_DRAW || eattackState == ATTACK_STATE_SWING || eattackState == ATTACK_STATE_HIT;
}

static bool IsAttackStateRangedAttack(ATTACK_STATE_ENUM aeAttackState) {
    return aeAttackState >= ATTACK_STATE_BOW_DRAW && aeAttackState <= ATTACK_STATE_FIRED;
}

bool Actor::IsRangedAttacking(BGSEquipIndex aEquipIndex) const {
    bool bresult = aEquipIndex.QValid() ? IsAttackStateRangedAttack(GetAttackState(aEquipIndex)) :
                                  ForEachAttackState([](ATTACK_STATE_ENUM aeAttackState, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex) -> BSContainer::ForEachResult {
                                      return IsAttackStateRangedAttack(aeAttackState) ? BSContainer::Stop : BSContainer::Continue;
                                  }) == BSContainer::Stop;
    return bresult;
}

static bool IsAttackStateMidRangedAttack(ATTACK_STATE_ENUM aeAttackState) {
    bool bresult = false;
    if (aeAttackState >= ATTACK_STATE_BOW_DRAW && aeAttackState <= ATTACK_STATE_BOW_RELEASED)
        bresult = true;
    else if (aeAttackState == ATTACK_STATE_FIRE || aeAttackState == ATTACK_STATE_FIRING)
        bresult = true;
    return bresult;
}

bool Actor::IsMidRangedAttack(BGSEquipIndex aEquipIndex) const {
    bool bresult = aEquipIndex.QValid() ? IsAttackStateMidRangedAttack(GetAttackState(aEquipIndex)) :
                                  ForEachAttackState([](ATTACK_STATE_ENUM aeAttackState, const BGSObjectInstanceT<TESObjectWEAP> &, BGSEquipIndex) -> BSContainer::ForEachResult {
                                      return IsAttackStateMidRangedAttack(aeAttackState) ? BSContainer::Stop : BSContainer::Continue;
                                  }) == BSContainer::Stop;
    return bresult;
}

bool Actor::IsBashing() const {
    return GetMeleeAttackState() == ATTACK_STATE_BASH;
}

bool Actor::IsBlindFiring() const {
    return IsInCover() && IsAttacking(BGSEquipIndex::INVALID) && !GetInIronSights();
}

bool Actor::IsMidAction() {
    bool bresult = false;
    if (IsAttacking(BGSEquipIndex::INVALID) || QReloading() || IsCasting(nullptr) || IsStaggered())
        return true;
    GetGraphVariable(21, bresult);
    return bresult;
}

bool Actor::CanMeleeAttack() const {
    bool bresult = false;
    if (!GetFlag(BOOL_ATTACKING_DISABLED) && (!IsKnockedDown() || GetRace()->QCanMeleeWhenKnockedDown())) {
        ATTACK_STATE_ENUM eattackState = GetMeleeAttackState();
        if ((eattackState == ATTACK_STATE_NONE || eattackState == ATTACK_STATE_NEXT_ATTACK) && !IsStartingAttack(BGSEquipIndex::INVALID))
            bresult = IsAttackReady();
    }
    return bresult;
}

bool Actor::CanRangedAttack(BGSEquipIndex aEquipIndex) const {
    bool bresult = false;
    if (!GetFlag(BOOL_ATTACKING_DISABLED)) {
        switch (GetAttackState(aEquipIndex)) {
            case ATTACK_STATE_NONE:
            case ATTACK_STATE_BOW_NEXT_ATTACK:
            case ATTACK_STATE_FIRED:
                bresult = IsAttackReady();
                break;
        }
    }
    return bresult;
}

bool Actor::CanThrow(BGSEquipIndex aEquipIndex) const {
    bool bresult = false;
    if (!GetFlag(BOOL_ATTACKING_DISABLED) && !QReloading() && !IsStartingAttack(aEquipIndex))
        bresult = IsAttackReady();
    return bresult;
}

bool Actor::CanBash() const {
    bool bresult = false;
    if (GetMeleeAttackState() == ATTACK_STATE_NONE && IsAttackReady() && !GetFlag(BOOL_ATTACKING_DISABLED))
        bresult = true;
    return bresult;
}

bool Actor::CanParry() const {
    bool bresult = false;
    if ((!IsMeleeAttacking() || !IsStartingMeleeAttack()) && !IsStaggered())
        bresult = true;
    return bresult;
}

bool Actor::CanCast(MagicSystem::CastingSource aeSource) const {
    bool bresult = false;
    if (!GetFlag(BOOL_CASTING_DISABLED)) {
        switch (aeSource) {
            case MagicSystem::LEFT_HAND:
                bresult = IsLeftCastReady();
                break;
            case MagicSystem::RIGHT_HAND:
                bresult = IsRightCastReady();
                break;
            case MagicSystem::INSTANT:
                bresult = true;
                break;
        }
    }
    return bresult;
}

bool Actor::CanEquip() const {
    return IsEquipReady();
}

void Actor::StartKillMove(Actor *apAttacker) {
    if (GetProcessLevel() == PROCESS_TYPE_HIGH || GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH) {
        pCurrentProcess->StartKillMoveTimer();
        StartDeferredKill(false);
        SetFlag(BOOL_IN_KILL_MOVE, true);
        SetMyKiller(apAttacker ? BSPointerHandle<Actor>(apAttacker->GetHandle()) : BSPointerHandle<Actor>(BSUntypedPointerHandle<>::hNull));
    } else {
        BSWARNING(WARN_ANIMATION, "Start Kill Move called on an actor not in High or Middle High!");
    }
}

bool Actor::InKillMove() const {
    return GetFlag(BOOL_IN_KILL_MOVE);
}

void Actor::StartDeferredKill(bool abFromScript) {
    if (pCurrentProcess)
        pCurrentProcess->StartDeferredKill(abFromScript);
}

void Actor::AddDeferredKill() {
    if (pCurrentProcess)
        pCurrentProcess->AddDeferredKill(*this);
}

void Actor::EndDeferredKill(bool abFromScript) {
    if (pCurrentProcess)
        pCurrentProcess->EndDeferredKill(abFromScript, *this);
}

bool Actor::IsDeferredKill() {
    return pCurrentProcess ? pCurrentProcess->IsDeferredKill() : false;
}

ACTOR_COMBAT_STATE Actor::GetCombatState() const {
    ACTOR_COMBAT_STATE estate = ACTOR_COMBAT_STATE_NONE;
    if (IsInCombat()) {
        CombatGroup *pcombatGroup = GetCombatGroup();
        estate = pcombatGroup && pcombatGroup->IsSearching() ? ACTOR_COMBAT_STATE_SEARCHING : ACTOR_COMBAT_STATE_COMBAT;
    }
    return estate;
}

const NiPointer<BGSAttackData> &Actor::GetCurrentAttackData() const {
    return pCurrentProcess ? pCurrentProcess->GetAttackData() : BGSAttackData::QNull();
}

SubgraphIdentifier Actor::GetCurrentEquipmentSet() const {
    return pCurrentProcess ? pCurrentProcess->GetWeaponSubgraphID() : SubgraphIdentifier();
}

bool Actor::GetCurrentEquipmentArray(BSScrapArray<const IKeywordFormBase *> &arEquipmentArray) const {
    if (pCurrentProcess)
        pCurrentProcess->GetCurrentEquipmentArray(this, arEquipmentArray);
    return arEquipmentArray.QSize() > 0;
}

bool Actor::GetAttackArray(BSScrapArray<InteractionUtils::InteractionCombatData> &arAttackAnimationArray) const {
    return InteractionUtils::CollectCombatData(*GetVisualsRace(), GetAnimationSex(), GetCurrentEquipmentSet(), arAttackAnimationArray);
}

AimModel *Actor::GetAimModel(BGSEquipIndex aEquipIndex) const {
    return pCurrentProcess ? pCurrentProcess->GetAimModel(aEquipIndex) : nullptr;
}

bool Actor::CanUseCover() const {
    const TESCombatStyle *pcombatStyle = GetCombatStyle();
    return pcombatStyle->QCoverSearchDistanceMult() > 0.0f && (CanEnterCover() || CanSneak());
}

bool Actor::CanEnterCover() const {
    return pCurrentProcess && pCurrentProcess->GetStanceHeight(ActorStance(STANCE_COVER_HIGH, STANCE_MODIFIER_NONE, false)) > 0.0f;
}

bool Actor::GetStanceLocation(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance &arStance, const NiPoint3 &arActorLocation, const NiPoint3 &arActorRotation,
                              NiPoint3 &arStanceLocation) const {
    bool bresult = false;
    NiPoint3 stanceLocationOffset = NiPoint3::ZERO;
    if (GetStanceLocationOffset(aeStanceLocation, arStance, stanceLocationOffset)) {
        ActorUtils::ApplyActorRotation(arActorRotation, stanceLocationOffset);
        arStanceLocation = arActorLocation + stanceLocationOffset;
        bresult = true;
    }
    return bresult;
}

float Actor::GetStanceLocationHeight(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance &arStance) const {
    if (pCurrentProcess) {
        const AnimationStanceNodeLocationData<NiPoint3> *pnodeLocationData = pCurrentProcess->GetNodeLocationData(arStance.QStanceKey());
        if (pnodeLocationData)
            return pnodeLocationData->QStanceLocation(aeStanceLocation).z;
    }
    return 0.0f;
}

void Actor::SetGunState(GUN_STATE aeState, bool abVal) {
    GUN_STATE epreviousState = QGunState();
    ActorState::SetGunState(aeState, abVal);
    if (pCurrentProcess && epreviousState != QGunState())
        pCurrentProcess->NotifyGunStateChanged();
}

bool Actor::PerformAction(unsigned int auiAction, TESObjectREFR *apTarget) {
    return PerformAction(static_cast<BGSAction *>(BGSDefaultObjectManager::GetDefaultObject(static_cast<DEFAULT_OBJECT>(auiAction))), apTarget);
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
