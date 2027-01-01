#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bscoretypes.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsshader/bslight.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actor_magic.local.h"
#include "game/ai/aiprocess.h"
#include "game/ai/camera/playercamera.h"
#include "game/gameenums.h"
#include "game/magic/activeeffect.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedefs.h"
#include "shared/animation/simpleanimationgraphmanagerholder.local.h"
#include "shared/events/bgsmiscevents.h"
#include "shared/events/bgsstoryeventmanager.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formulas/combatformulas.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/handlemanager.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tessoulgem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace MagicUtilities { const ActorValueInfo *GetSpellResistance(const MagicItem &arSpell); }
namespace MagicUtilities { const ActorValueInfo *GetAssociatedResource(const MagicItem *apSpell, MagicSystem::CastingSource aeSource); }
#undef BS_FILE
#define BS_FILE "AI\\Actor_Magic.cpp"
namespace MagicSystem { MagicSystem::FlareType CheckEffectFlares(const EffectSetting *); }
namespace MagicUtilities { float GetCooldownTimer(const MagicItem *apSpell); }
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorPtr;

namespace SoulsTrapped { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace SoulsTrapped

namespace SoulsTrapped {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfSoulTrapped(const Actor *apCaster, const Actor *apVictim) {
    if (apCaster && apVictim)
        QEventSource().Notify(Event(apCaster, apVictim));
}

}  // namespace SoulsTrapped

namespace SpellsLearned { namespace {

BSTEventSource<Event> &QEventSource() {
    static BSTEventSource<Event> evtSource;
    return evtSource;
}

}}  // namespace SpellsLearned

namespace SpellsLearned {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

void NotifyOfSpellLearned() {
    QEventSource().Notify(Event());
}

}  // namespace SpellsLearned

CastPowerItem::CastPowerItem() : pPower(0), fTimeRemaining(0.0f), pNext(0) {}

unsigned int CastPowerItem::GetCount() const {
    unsigned int icnt = 1;
    for (CastPowerItem *pcurrent = pNext; pcurrent; pcurrent = pcurrent->pNext)
        ++icnt;
    return icnt;
}

void CastPowerItem::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    const CastPowerItem *pcurrent = this;
    while (pcurrent) {
        apSaveGameBuffer->SaveFormID(pPower, 0);
        apSaveGameBuffer->SaveData(&fTimeRemaining, sizeof(fTimeRemaining), 0);
        pcurrent = pcurrent->pNext;
    }
}

MagicCaster *Actor::GetMagicCaster(MagicSystem::CastingSource aeSource) {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, false, __FILE__, __LINE__);
    ActorMagicCaster *presult;
    if (aeSource != MagicSystem::CASTING_SOURCE_COUNT) {
        presult = pMagicCastersA[aeSource];
        if (!presult) {
            presult = new ActorMagicCaster(this, aeSource);
            pMagicCastersA[aeSource] = presult;
        }
    } else {
        presult = pMagicCastersA[0];
    }
    return presult;
}

MagicCaster *Actor::GetMagicCaster(MagicItem *apSpell) {
    MagicCaster *presult = nullptr;
    for (unsigned int i = 0; i < MagicSystem::CASTING_SOURCE_COUNT && !presult; ++i) {
        if (pMagicCastersA[i] && pSelectedSpell[i] == apSpell)
            presult = pMagicCastersA[i];
    }
    return presult;
}

MagicSystem::CastingSource Actor::GetMagicCastingSource(const BGSEquipSlot *) const {
    return MagicSystem::RIGHT_HAND;
}

MagicSystem::CastingSource Actor::GetMagicCastingSource(BGSEquipIndex) const {
    return MagicSystem::RIGHT_HAND;
}

const BGSEquipSlot *Actor::GetMagicEquipSlot(MagicSystem::CastingSource) const {
    return GetEquipSlot(BGSEquipIndex::DEFAULT);
}

void Actor::ClearMagicCasters() {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, true, BS_FILE, 272);
    for (unsigned int i = 0; i < MagicSystem::CASTING_SOURCE_COUNT; ++i) {
        if (pMagicCastersA[i]) {
            delete pMagicCastersA[i];
            pMagicCastersA[i] = nullptr;
        }
    }
}

MagicCaster *Actor::GetMagicCasterAt(MagicSystem::CastingSource aeSource) {
    return aeSource != MagicSystem::CASTING_SOURCE_COUNT ? pMagicCastersA[aeSource] : nullptr;
}

InterruptCastMagicCasterVisitor::InterruptCastMagicCasterVisitor(bool abRefund) : bRefund(abRefund) {}

bool InterruptCastMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster)
        apCaster->InterruptCast(bRefund);
    return true;
}

void Actor::InterruptCast(bool abRefund) {
    InterruptCastMagicCasterVisitor visitor(abRefund);
    ForEachMagicCaster(visitor);
}

CheckCastMagicCasterVisitor::CheckCastMagicCasterVisitor(MagicItem *apSpell, bool abDualCast, MagicSystem::CannotCastReason *apReason) :
                                                         pSpell(apSpell), bCastOK(false), bDualCast(abDualCast), pReason(apReason) {}

bool CheckCastMagicCasterVisitor::QCastOK() const {
    return bCastOK;
}

bool CheckCastMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster)
        bCastOK = apCaster->CheckCast(pSpell, bDualCast, nullptr, pReason, false);
    return !bCastOK;
}

bool Actor::CheckCast(MagicItem *apSpell, bool abDualCast, MagicSystem::CannotCastReason *apReason) {
    CheckCastMagicCasterVisitor visitor(apSpell, abDualCast, apReason);
    ForEachMagicCaster(visitor);
    return visitor.QCastOK();
}

namespace {

CanCastWornEnchantmentVisitor::CanCastWornEnchantmentVisitor(EffectItem *apEffectToEquip) : pToEquip(apEffectToEquip), bCanCast(true) {}

}  // namespace

bool Actor::CanCastAllWornEnchantments(TESBoundObject *apObject, const ExtraDataList *apExtra) {
    bool bretval = true;
    const TBO_InstanceData *pinstdata = apExtra ? apExtra->GetInstanceData() : nullptr;
    TESEnchantableForm::ForEachEnchantingOnForm(apObject, apExtra, pinstdata, [&bretval, this](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
        if (apEnch && apEnch->IsValidEnchantmentForWorn())
            bretval = CanCastWornEnchantment(apEnch);
        return bretval ? BSContainer::Continue : BSContainer::Stop;
    });
    return bretval;
}

namespace {

MagicItem *GetEnchantmentFromInventoryItem(const BGSObjectInstance &arItem, const BGSInventoryItem::Stack &arStack) {
    return TESEnchantableForm::GetFormEnchanting(arItem.QObject(), &arStack.QExtra());
}

MagicItem *GetPoisonFromInventoryItem(const BGSObjectInstance &, const BGSInventoryItem::Stack &arStack) {
    return arStack.QExtra().GetPoison();
}

FindEquippedWeaponMagicItemFunctor::FindEquippedWeaponMagicItemFunctor(const BGSObjectInstance &arObject, BGSInventoryEquipSlotIndex aSlotIndex,
                                                                       MagicItem *(*apCheckFn)(const BGSObjectInstance &, const BGSInventoryItem::Stack &))
    : Object(arObject), SlotIndex(aSlotIndex), pFoundMagic(nullptr), CheckFn(apCheckFn) {}

BSContainer::ForEachResult FindEquippedWeaponMagicItemFunctor::operator()(const BGSInventoryItem &arEquippedItem) {
    if (arEquippedItem.QObject() == Object.QObject())
        arEquippedItem.ForEachStack(*this);
    return pFoundMagic ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindEquippedWeaponMagicItemFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.QExtra().GetInstanceData() == Object.QInstanceData() && arStack.IsEquipped(SlotIndex))
        pFoundMagic = CheckFn(Object, arStack);
    return pFoundMagic ? BSContainer::Stop : BSContainer::Continue;
}

MagicItem *FindEquippedWeaponMagicItemFunctor::QMagicFound() const {
    return pFoundMagic;
}

}  // namespace

void Actor::SetCurrentWeaponEnchantment(EnchantmentItem *apEnchantment, BGSEquipIndex aEquipIndex) {
    if (pInventoryList)
        pInventoryList->EnchantObject(GetCurrentWeapon(aEquipIndex).QObject(), apEnchantment);
}

void Actor::RemoveCastScroll(TESBoundObject *, MagicSystem::CastingSource) {}

void Actor::CheckEquipWornEnchantment(const BGSObjectInstance &arObject, const ExtraDataList *apExtra) {
    switch (arObject.QObject()->GetFormType()) {
        case ARMO_ID:
        case WEAP_ID:
            TESEnchantableForm::ForEachEnchantingOnForm(arObject.QObject(), apExtra, arObject.QInstanceData(),
                                                        [this, &arObject](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
                                                            if (apEnch) {
                                                                MagicCaster *pcaster = GetMagicCaster(MagicSystem::INSTANT);
                                                                pcaster->CastWornEnchantment(apEnch, arObject, false);
                                                            }
                                                            return BSContainer::Continue;
                                                        });
            break;
    }
}

FindEquippedExtraFunctor::FindEquippedExtraFunctor(const BGSObjectInstance &arObject, BGSInventoryEquipSlotIndex aSlotIndex)
    : Object(arObject), SlotIndex(aSlotIndex), pExtra(nullptr) {}

BSContainer::ForEachResult FindEquippedExtraFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.QExtra().GetInstanceData() == Object.QInstanceData() && arStack.IsEquipped(SlotIndex))
        pExtra = &arStack.QExtra();
    return pExtra ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindEquippedExtraFunctor::operator()(const BGSInventoryItem &arEquippedItem) {
    if (arEquippedItem.QObject() == Object.QObject()) {
        arEquippedItem.ForEachStack(*this);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

const ExtraDataList *FindEquippedExtraFunctor::QExtra() const {
    return pExtra;
}

bool Actor::RefreshItemCharge(TESBoundObject *) {
    return false;
}

namespace {

CastAliasSpellVisitor::CastAliasSpellVisitor(CastPermanentMagicFunctor &arSpellFunc) : SpellFunc(arSpellFunc) {}

BSContainer::ForEachResult CastAliasSpellVisitor::operator()(const BGSRefAlias &arRefAlias) {
    if (arRefAlias.QAliasSpellArray())
        arRefAlias.QAliasSpellArray()->ForEach(SpellFunc);
    return BSContainer::Continue;
}

DispelAliasSpellVisitor::DispelAliasSpellVisitor(Actor *apActor) : pActor(apActor) {}

DispelWornItemEnchantsVisitor::DispelWornItemEnchantsVisitor(MagicTarget &arDispeller, bool abNow) : rDispeller(arDispeller), bNow(abNow) {}

BSContainer::ForEachResult DispelWornItemEnchantsVisitor::operator()(const BGSInventoryItem &arItem) {
    bool bhaswornenchantment = false;
    const TBO_InstanceData *pinstdata = arItem.QTopStack().QExtra().GetInstanceData();
    TESEnchantableForm::ForEachEnchantingOnForm(arItem.QObject(), &arItem.QTopStack().QExtra(), pinstdata,
                                                [&bhaswornenchantment](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
                                                    if (apEnch && apEnch->IsValidEnchantmentForWorn())
                                                        bhaswornenchantment = true;
                                                    return bhaswornenchantment ? BSContainer::Stop : BSContainer::Continue;
                                                });
    if (bhaswornenchantment)
        rDispeller.Dispel(arItem.QObject(), bNow);
    return BSContainer::Continue;
}

PreloadWornItemEnchantsVisitor::PreloadWornItemEnchantsVisitor() {}

BSContainer::ForEachResult PreloadWornItemEnchantsVisitor::operator()(const BGSInventoryItem &arItem) {
    const TBO_InstanceData *pinstdata = arItem.QTopStack().QExtra().GetInstanceData();
    TESEnchantableForm::ForEachEnchantingOnForm(arItem.QObject(), &arItem.QTopStack().QExtra(), pinstdata,
                                                [](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
                                                    if (apEnch && apEnch->IsValidEnchantmentForWorn())
                                                        apEnch->Preload();
                                                    return BSContainer::Continue;
                                                });
    return BSContainer::Continue;
}

UnloadWornItemEnchantsVisitor::UnloadWornItemEnchantsVisitor() {}

BSContainer::ForEachResult UnloadWornItemEnchantsVisitor::operator()(const BGSInventoryItem &arItem) {
    const TBO_InstanceData *pinstdata = arItem.QTopStack().QExtra().GetInstanceData();
    TESEnchantableForm::ForEachEnchantingOnForm(arItem.QObject(), &arItem.QTopStack().QExtra(), pinstdata,
                                                [](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
                                                    if (apEnch && apEnch->IsValidEnchantmentForWorn())
                                                        apEnch->Unload(true);
                                                    return BSContainer::Continue;
                                                });
    return BSContainer::Continue;
}

}  // namespace

HasSpellVisitor::HasSpellVisitor(SpellItem *apSearch) : pSearch(apSearch), bFound(false) {}

bool HasSpellVisitor::QFound() const {
    return bFound;
}

BSContainer::ForEachResult HasSpellVisitor::operator()(SpellItem &arSpell) {
    bFound = &arSpell == pSearch;
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

bool Actor::HasSpell(SpellItem *apSpell) {
    HasSpellVisitor visitor(apSpell);
    ForEachSpell(visitor);
    return visitor.QFound();
}

namespace {

void AddSpellPermanentMagicSuccessCallback(MagicItem &arSpell, TESObjectREFR *apTarget, unsigned int) {
    if (arSpell.GetSpellType() == MagicSystem::DISEASE) {
        BGSInfectionEvent infectionEvent(apTarget, &arSpell);
        BGSStoryEventManager::QInstance().AddEvent(infectionEvent);
    }
}

}  // namespace

UpdateMagicCasterVisitor::UpdateMagicCasterVisitor(float afDelta) : fDelta(afDelta) {}

bool UpdateMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster)
        apCaster->Update(fDelta);
    return true;
}

ActiveEffectList *Actor::GetActiveEffectList() {
    return pCurrentProcess ? pCurrentProcess->GetActiveEffectList() : nullptr;
}

void Actor::SetAlpha(float afNewAlpha) {
    if (GetProcessLevel() == PROCESS_TYPE_HIGH) {
        pCurrentProcess->SetMaxAlpha(afNewAlpha);
        NiAVObject *pav = nullptr;
        if (QIsPlayer()) {
            pav = Get3D(false);
            if (pav)
                pav->SetFadeAmount(afNewAlpha);
            pav = Get3D(true);
        } else {
            pav = Get3D();
        }
        if (pav)
            pav->SetFadeAmount(afNewAlpha);
    }
}

float Actor::GetAlpha() {
    if (GetProcessLevel() == PROCESS_TYPE_HIGH)
        return pCurrentProcess->QMaxAlpha();
    return 1.0f;
}

float Actor::GetAlphaMult() {
    return pCurrentProcess ? pCurrentProcess->GetAlphaMult() : 1.0f;
}

void Actor::SetAlphaMult(float afAlpha) {
    if (pCurrentProcess)
        pCurrentProcess->SetAlphaMult(afAlpha);
}

MagicSystem::WardState Actor::GetWardState() const {
    return pCurrentProcess ? pCurrentProcess->GetWardState() : MagicSystem::WS_NONE;
}

void Actor::SetWardState(MagicSystem::WardState aeState) {
    if (pCurrentProcess)
        pCurrentProcess->SetWardState(aeState);
}

float Actor::GetMaxWardPower() const {
    return pCurrentProcess ? pCurrentProcess->GetMaxWardPower() : -1.0f;
}

void Actor::SetMaxWardPower(float afVal) {
    if (pCurrentProcess)
        pCurrentProcess->SetMaxWardPower(afVal);
}

MagicTarget *Actor::GetMagicTarget() {
    return this;
}

bool Actor::CanAddActiveEffect() const {
    return GetProcessLevel() == PROCESS_TYPE_HIGH || GetProcessLevel() == PROCESS_TYPE_MIDDLE_HIGH;
}

namespace {

bool AddTarget_IfGhostIgnoreSpell(Actor &arActor, MagicItem &arSpell) {
    if (arActor.GetGhost()) {
        if ((arSpell.GetSpellType() != MagicSystem::ENCHANTMENT || arSpell.GetCastingType() != MagicSystem::CONSTANT_EFFECT) &&
            (arActor.QIsPlayer() ? !arSpell.IsPermanent() : arSpell.GetSpellType() != MagicSystem::ABILITY))
            return true;
    }
    return false;
}

}  // namespace

void Actor::EffectRemoved(ActiveEffect *apEffect) {
    if (apEffect && pCurrentProcess) {
        MagicSystem::FlareType etype = MagicSystem::CheckEffectFlares(apEffect->QEffectSetting());
        if (etype != MagicSystem::FLARE_NONE)
            pCurrentProcess->SetRefreshFlareFlags();
    }
}

float Actor::CheckResistance(const MagicItem *apSpell, EffectItem *apEffect, TESBoundObject *apSource) const {
    if (apSpell && apEffect) {
        if (const_cast<MagicItem *>(apSpell)->GetSpellType() == MagicSystem::ENCHANTMENT) {
            EffectSetting *es = apEffect->QEffectSetting();
            if (es && !es->QCastingType() && !es->QDelivery() && apSource && const_cast<Actor *>(this)->WearingObject(apSource, 0))
                return 1.0f;
        }
        if (const_cast<MagicItem *>(apSpell)->GetSpellType() != MagicSystem::WORTCRAFT || !const_cast<MagicItem *>(apSpell)->IsFood()) {
            const ActorValueInfo *pinfo = MagicUtilities::GetSpellResistance(*apSpell);
            float feffectResistance = 1.0f;
            float fspellResistance;
            if (pinfo) {
                float cur = GetActorValue(*pinfo);
                fspellResistance = CombatFormulas::CalcResistedPercentage(*pinfo, apEffect->GetMagnitude(), cur);
            } else {
                fspellResistance = feffectResistance;
            }
            float b = feffectResistance;
            const ActorValueInfo *av = apEffect->QEffectSetting()->GetResistanceVariable();
            if (av) {
                float fValue = GetActorValue(*av);
                b = CombatFormulas::CalcResistedPercentage(*av, apEffect->GetMagnitude(), fValue);
            }
            return b * fspellResistance;
        }
    }
    return 1.0f;
}

void Actor::AddCastPower(SpellItem *apPower) {
    if (apPower && (apPower->GetSpellType() == MagicSystem::POWER || QIsPlayer()))
        AddCastPower(apPower, MagicUtilities::GetCooldownTimer(apPower));
}

void Actor::UpdateCastPowers(float afElapsedTime) {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, false, __FILE__, __LINE__);
    void *prev = 0;
    CastPowerItem *pcurr = pCastPowerItems;
    while (pcurr) {
        float time = pcurr->fTimeRemaining;
        if (time < 0.0f) {
            void *removed = pcurr;
            pcurr = pcurr->pNext;
            if (prev)
                static_cast<CastPowerItem *>(prev)->pNext = pcurr;
            else
                pCastPowerItems = pcurr;
            delete removed;
        } else {
            pcurr->fTimeRemaining = time - afElapsedTime;
            prev = pcurr;
            pcurr = pcurr->pNext;
        }
    }
}

bool Actor::IsInCastPowerList(SpellItem *apPower) const {
    bool binlist = false;
    for (CastPowerItem *pcurr = pCastPowerItems; pcurr && !binlist; pcurr = pcurr->pNext)
        binlist = pcurr->pPower == apPower;
    return binlist;
}

void Actor::DeleteCastPowers() {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, false, __FILE__, __LINE__);
    while (pCastPowerItems) {
        CastPowerItem *pcurr = pCastPowerItems;
        pCastPowerItems = pcurr->pNext;
        MemoryManager::Instance().Deallocate(pcurr);
    }
}

namespace {

bool SpellAddable(SpellItem *apItem, PACKAGE_OBJECT_TYPE aeSpellType) {
    return aeSpellType == POTYPE_SPELL || (aeSpellType == POTYPE_SPELL_RANGED && apItem->GetDelivery() == MagicSystem::AIMED) ||
           (aeSpellType == POTYPE_SPELL_SELF && apItem->GetDelivery() == MagicSystem::SELF) ||
           (aeSpellType == POTYPE_SPELL_TOUCH && apItem->GetDelivery() == MagicSystem::TOUCH);
}

}  // namespace

void Actor::SetRefraction(bool abEnable, float afRefractionPower) {
    float fpower = afRefractionPower;
    if (abEnable && afRefractionPower <= 0.0f && pCurrentProcess)
        fpower = pCurrentProcess->GetScriptRefractionPower();
    bool useFlag = abEnable;
    if (abEnable && fpower <= 0.0f)
        useFlag = false;
    NiAVObject *target = Get3D();
    BSLightingShaderProperty::SetRefractionRecurse(target, useFlag, fpower, false);
    spExtraList->SetRefractionPropertyExtra(useFlag, afRefractionPower);
}

bool Actor::IsRefractive() {
    return QExtra().HasExtra(EXTRA_REFRACTION_PROPERTY);
}

void Actor::BeginSummonBehavior() {
    ActorPtr spcommander(pCurrentProcess->GetCommandingActor());
    if (spcommander)
        InitCommandedActor(spcommander, nullptr);
}

namespace {

CheckSummonedActorEffect::CheckSummonedActorEffect(Actor *apTarget, bool abDispel) : pFoundEffect(0), pTarget(apTarget),
                                                   bDispel(abDispel) {}

}  // namespace

void Actor::CleanupCommandedActor(ActiveEffect *apActiveEffect) {
    if (pCurrentProcess)
        pCurrentProcess->SetCommandingActor(BSPointerHandle<Actor>(BSUntypedPointerHandle<>::hNull), this, apActiveEffect);
    TESForm *pdoform = BGSDefaultObjectManager::GetDefaultObject(static_cast<DEFAULT_OBJECT>(19));
    if (pdoform && pdoform->GetFormType() == SPEL_ID)
        RemoveSpell(static_cast<SpellItem *>(pdoform));
    if (pCurrentProcess) {
        TESPackage *ppackage = pCurrentProcess->GetCurrentPackage();
        if (ppackage)
            ppackage->SetScriptPackage(false);
    }
    SetEVPBuffered(true);
}

void Actor::InvalidateCommandedActorEffect(ActiveEffect *apEffect) {
    if (pCurrentProcess)
        pCurrentProcess->InvalidateCommandedActorEffect(apEffect);
}

IsCastingMagicCasterVisitor::IsCastingMagicCasterVisitor(MagicItem *apSpell) : pSpell(apSpell), bIgnoreReadyState(false),
                                                         bFindAllCasters(false), ucCastersCasting(0) {}

void IsCastingMagicCasterVisitor::DefaultInit(MagicItem *apSpell) {
    pSpell = apSpell;
    bIgnoreReadyState = false;
    bFindAllCasters = false;
    ucCastersCasting = 0;
}

bool IsCastingMagicCasterVisitor::QIsCasting(unsigned char aucCasters) const {
    return (ucCastersCasting & aucCasters) != 0;
}

unsigned char IsCastingMagicCasterVisitor::QCastersCasting() const {
    return ucCastersCasting;
}

void IsCastingMagicCasterVisitor::SetFindAllCasters(bool abSetting) {
    bFindAllCasters = abSetting;
}

bool IsCastingMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster) {
        MagicSystem::CastingSource esource = apCaster->GetCastingSource();
        if (apCaster->QIsCasting() && (!bIgnoreReadyState || apCaster->QMagicCasterState() != MagicCaster::READY) && (!pSpell || apCaster->QCurrentSpell() == pSpell))
            ucCastersCasting |= 1 << esource;
    }
    return bFindAllCasters || !ucCastersCasting;
}

bool Actor::IsCasting(MagicItem *apSpell) {
    unsigned char mask = 0;
    bool bcontinue = true;
    for (unsigned int i = 0; i < 4 && bcontinue; ++i) {
        ActorMagicCaster *slot = pMagicCastersA[i];
        if (slot) {
            MagicSystem::CastingSource esource = slot->GetCastingSource();
            if (slot->QIsCasting() && (!apSpell || slot->QCurrentSpell() == apSpell))
                mask |= static_cast<unsigned char>(1 << esource);
        }
        bcontinue = !mask;
    }
    return mask != 0;
}

unsigned char Actor::WhoIsCasting() {
    IsCastingMagicCasterVisitor visitor(nullptr);
    visitor.SetFindAllCasters(true);
    ForEachMagicCaster(visitor);
    return visitor.QCastersCasting();
}

void Actor::SetDualCasting(bool abVal) {
    if (pCurrentProcess && pSelectedSpell[0] && !pSelectedSpell[0]->GetNoDualCastModifications())
        pCurrentProcess->SetDualCasting(abVal);
}

bool Actor::GetIsDualCasting() const {
    return pCurrentProcess ? pCurrentProcess->GetIsDualCasting() : false;
}

bool Actor::ShouldRestoreActionPoints() {
    return (!GetSprinting() || IsOnMount()) && (!QIsPlayer() || !PlayerCamera::QInstance().QBowZoom());
}

namespace {

DispelFirstOnlyFunctor::DispelFirstOnlyFunctor(Actor &arTarget, MagicItem *apSpell) : rTarget(arTarget), pSpell(apSpell) {}

BSContainer::ForEachResult DispelFirstOnlyFunctor::operator()(EffectItem *apEffect) {
    rTarget.Dispel(apEffect, pSpell, nullptr, true);
    return BSContainer::Continue;
}

StopStartEquipabilityFunctor::StopStartEquipabilityFunctor(Actor &arTarget, bool abStart) : rTarget(arTarget), bStart(abStart) {}

BSContainer::ForEachResult StopStartEquipabilityFunctor::operator()(EffectItem *apEffect) {
    if (apEffect->QEffectSetting()->QEquipAbility()) {
        if (bStart) {
            MagicCaster *pcaster = rTarget.GetMagicCaster(MagicSystem::INSTANT);
            pcaster->CastAbility(apEffect->QEffectSetting()->QEquipAbility(), false);
        } else {
            DispelFirstOnlyFunctor functor(rTarget, apEffect->QEffectSetting()->QEquipAbility());
            apEffect->QEffectSetting()->QEquipAbility()->Traverse(functor);
        }
    }
    return BSContainer::Continue;
}

void StartStopEquipAbilities(Actor &arTarget, MagicItem &arSpell, bool abStart) {
    StopStartEquipabilityFunctor functor(arTarget, abStart);
    arSpell.Traverse(functor);
}

}  // namespace

bool Actor::HasCastableSpell(MagicSystem::CastingSource aeWhichHand) const {
    return pSelectedSpell[aeWhichHand] && pSelectedSpell[aeWhichHand]->GetSpellType() != MagicSystem::ENCHANTMENT;
}

void Actor::DeselectSpell(MagicItem *apSpell) {
    if (!apSpell)
        return;
    bool bfound = false;
    for (unsigned int i = 0; i < 4; ++i) {
        if (pSelectedSpell[i] == apSpell) {
            bfound = true;
            pSelectedSpell[i] = 0;
            ClearFromEquippedItems(apSpell);
            MagicCaster *pcaster = GetMagicCaster(static_cast<MagicSystem::CastingSource>(i));
            if (pcaster)
                pcaster->DeselectSpell();
        }
    }
    TESForm *current = pSelectedPower;
    if (!current || current->GetFormTypeAsChar() != SPEL_ID)
        current = 0;
    if (current == apSpell) {
        pSelectedPower = 0;
        apSpell->Unload(true);
    } else if (bfound)
        apSpell->Unload(true);
}

SpellItem *Actor::GetSelectedSpellPower() const {
    return pSelectedPower && pSelectedPower->GetFormType() == SPEL_ID ? static_cast<SpellItem *>(pSelectedPower) : nullptr;
}

namespace {

bool DrawSheathMagicHelper(Actor &arActor, MagicSystem::CastingSource aeSource, bool abDrawn) {
    bool bresult = false;
    if (arActor.QSelectedSpell(aeSource)) {
        bresult = abDrawn;
        TaskQueueInterface::GetInstance()->QueueAttachDetachCastingAudioVisuals(&arActor, aeSource, bresult, true);
        if (!bresult) {
            MagicCaster *presult = arActor.GetMagicCasterAt(aeSource);
            if (presult)
                presult->InterruptCast(true);
        }
    }
    return bresult;
}

}  // namespace

FindCasterBySpellFunctor::FindCasterBySpellFunctor(MagicItem *apSpell) : pSpell(apSpell), pCaster(0) {}

bool FindCasterBySpellFunctor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster && pSpell && apCaster->QCurrentSpell() == pSpell)
        pCaster = apCaster;
    return !pCaster;
}

ReAddCasterLightsVisitor::ReAddCasterLightsVisitor(ShadowSceneNode &arShadowSceneNode) : pShadowSceneNode(&arShadowSceneNode) {}

bool ReAddCasterLightsVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster)
        apCaster->ReAddLight(*pShadowSceneNode);
    return true;
}

void Actor::ReAddCasterLights(ShadowSceneNode &arShadowSceneNode) {
    ReAddCasterLightsVisitor visitor(arShadowSceneNode);
    ForEachMagicCaster(visitor);
}

unsigned int Actor::GetSoul() {
    return TESSoulGem::GetSoulLevelValue(GetSoulLevel());
}

SOUL_LEVEL Actor::GetSoulLevel() {
    if (pCurrentProcess && !pCurrentProcess->GetSoulTrapped())
        return MagicFormulas::GetActorSoulLevel(GetLevel(), IsNPC());
    return SOUL_NONE;
}

bool Actor::TrapSoul(Actor *) {
    return false;
}

void Actor::DispelAlteredStates(EffectArchetypes::ArchetypeID aeException) {
    if (QInvisible() && aeException != EffectArchetypes::INVISIBILITY)
        Dispel(EffectArchetypes::INVISIBILITY, nullptr);
    if (GetGhost() && aeException != EffectArchetypes::ETHEREALIZE)
        Dispel(EffectArchetypes::ETHEREALIZE, nullptr);
}

void Actor::ApplySpell(SpellItem *apSpell, Actor *, TESBoundObject *) {
    if (apSpell) {
        MagicSystem::SpellType eType = apSpell->GetSpellType();
        if (eType == MagicSystem::DISEASE || eType == MagicSystem::ABILITY || eType == MagicSystem::ADDICTION) {
            AddSpell(apSpell);
            return;
        }
        MagicCaster *pcaster = GetMagicCaster(MagicSystem::INSTANT);
        pcaster->CastSpellImmediate(apSpell, false, this, 1.0f, false, 0.0f, 0);
    }
}

void Actor::HandleKillBlowRecharge(Actor *apTarget, TESBoundObject *apItemUsed, MagicItem *apEnchantment,
    MagicSystem::CastingSource aeWhichHand) {
    if (!apTarget)
        return;
    float fsoulPct = 0.0f;
    BGSObjectInstance targetInstance(apTarget, 0);
    BGSObjectInstance itemInstance(apItemUsed, 0);
    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::MOD_SOUL_PCT_CAPTURED_TO_WEAPON, this, &targetInstance, &itemInstance, &fsoulPct);
    const ActorValueInfo *pwhichAV = MagicUtilities::GetAssociatedResource(apEnchantment, aeWhichHand);
    if (fsoulPct > 0.0f && pwhichAV)
        ModActorValue(AVM_DAMAGE, *pwhichAV, TESSoulGem::GetSoulLevelValue(MagicFormulas::GetActorSoulLevel(apTarget->GetLevel(),
            apTarget->IsNPC())) * fsoulPct);
}
