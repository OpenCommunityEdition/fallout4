#include "bsanimation/bsanimationgraphmanager.h"
#include "bscore/bscoretypes.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsshader/bslight.h"
#include "bsshader/shaders/bslightingshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actor_magic.local.h"
#include "game/ai/aiprocess.h"
#include "game/gameenums.h"
#include "game/magic/activeeffect.h"
#include "game/magic/actormagiccaster.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/actorvalueowner.h"
#include "shared/ai/packagedefs.h"
#include "shared/animation/simpleanimationgraphmanagerholder.local.h"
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
#include "shared/misc/bgsinventoryitem.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsentrypoint.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsartobject.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tessoulgem.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace MagicUtilities { float GetCooldownTimer(const MagicItem *apSpell); }
namespace MagicUtilities { const ActorValueInfo *GetSpellResistance(const MagicItem &arSpell); }
namespace MagicSystem { MagicSystem::FlareType CheckEffectFlares(const EffectSetting *__formal); }
namespace MagicUtilities { const ActorValueInfo *GetAssociatedResource(const MagicItem *apSpell, MagicSystem::CastingSource aeSource); }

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
    for (const CastPowerItem *pcurrent = this; pcurrent; pcurrent = pcurrent->pNext) {
        apSaveGameBuffer->SaveFormID(pPower, 0);
        apSaveGameBuffer->SaveData(&fTimeRemaining, 4, 0);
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

MagicSystem::CastingSource Actor::GetMagicCastingSource(const BGSEquipSlot *apEquipSlot) const {
    return MagicSystem::RIGHT_HAND;
}

MagicSystem::CastingSource Actor::GetMagicCastingSource(BGSEquipIndex aEquipIndex) const {
    return MagicSystem::RIGHT_HAND;
}

void Actor::ClearMagicCasters() {
    AutoMemContext tempMemContext(MC_GAME_EFFECTS, false, __FILE__, __LINE__);
    for (int i = 0; i < 4; ++i) {
        if (pMagicCastersA[i]) {
            delete pMagicCastersA[i];
            pMagicCastersA[i] = 0;
        }
    }
}

MagicCaster *Actor::GetMagicCasterAt(MagicSystem::CastingSource aeSource) {
    if (aeSource != MagicSystem::CASTING_SOURCE_COUNT)
        return pMagicCastersA[aeSource];
    return 0;
}

InterruptCastMagicCasterVisitor::InterruptCastMagicCasterVisitor(bool abRefund) : bRefund(abRefund) {}

bool InterruptCastMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (apCaster)
        apCaster->InterruptCast(bRefund);
    return true;
}

CheckCastMagicCasterVisitor::CheckCastMagicCasterVisitor(MagicItem *apSpell, bool abDualCast, MagicSystem::CannotCastReason *apReason) :
                                                         pSpell(apSpell), bCastOK(false), bDualCast(abDualCast), pReason(apReason) {}

bool CheckCastMagicCasterVisitor::QCastOK() const {
    return bCastOK;
}

bool Actor::CheckCast(MagicItem *apSpell, bool abDualCast, MagicSystem::CannotCastReason *apReason) {
    bool bcontinue = false;
    bool bContinue = true;
    for (unsigned int i = 0; i < 4 && bContinue; ++i) {
        ActorMagicCaster *pCaster = pMagicCastersA[i];
        if (pCaster)
            bcontinue = pCaster->CheckCast(apSpell, abDualCast, 0, apReason, false);
        bContinue = !bcontinue;
    }
    return bcontinue;
}

namespace {

CanCastWornEnchantmentVisitor::CanCastWornEnchantmentVisitor(EffectItem *apEffectToEquip) : pToEquip(apEffectToEquip), bCanCast(true) {}

MagicItem *GetEnchantmentFromInventoryItem(const BGSObjectInstance &arItem, const BGSInventoryItem::Stack &arStack) {
    return TESEnchantableForm::GetFormEnchanting(arItem.QObject(), &arStack.QExtra());
}

MagicItem *GetPoisonFromInventoryItem(const BGSObjectInstance &, const BGSInventoryItem::Stack &arStack) {
    return arStack.QExtra().GetPoison();
}

}  // namespace

void Actor::RemoveCastScroll(TESBoundObject *, MagicSystem::CastingSource) {
}

const ExtraDataList *FindEquippedExtraFunctor::QExtra() const {
    return pExtra;
}

bool Actor::RefreshItemCharge(TESBoundObject *) {
    return false;
}

namespace {

CastAliasSpellVisitor::CastAliasSpellVisitor(CastPermanentMagicFunctor &arSpellFunc) : SpellFunc(arSpellFunc) {}

DispelAliasSpellVisitor::DispelAliasSpellVisitor(Actor *apActor) : pActor(apActor) {}

DispelWornItemEnchantsVisitor::DispelWornItemEnchantsVisitor(MagicTarget &arDispeller, bool abNow) : rDispeller(arDispeller), bNow(abNow) {}

PreloadWornItemEnchantsVisitor::PreloadWornItemEnchantsVisitor() {}

UnloadWornItemEnchantsVisitor::UnloadWornItemEnchantsVisitor() {}

}  // namespace

HasSpellVisitor::HasSpellVisitor(SpellItem *apSearch) : pSearch(apSearch), bFound(false) {}

bool HasSpellVisitor::QFound() const {
    return bFound;
}

BSContainer::ForEachResult HasSpellVisitor::operator()(SpellItem &arSpell) {
    bool found = &arSpell == pSearch;
    bFound = found;
    return static_cast<BSContainer::ForEachResult>(!found);
}

UpdateMagicCasterVisitor::UpdateMagicCasterVisitor(float afDelta) : fDelta(afDelta) {}

bool UpdateMagicCasterVisitor::operator()(ActorMagicCaster *apCaster) {
    if (!apCaster)
        return true;
    apCaster->Update(fDelta);
    return true;
}

ActiveEffectList *Actor::GetActiveEffectList() {
    AIProcess *t = pCurrentProcess;
    if (t)
        return t->GetActiveEffectList();
    return 0;
}

void Actor::SetAlpha(float afNewAlpha) {
    if (GetProcessLevel())
        return;
    pCurrentProcess->SetMaxAlpha(afNewAlpha);
    if (QIsPlayer()) {
        NiAVObject *pav = Get3D(false);
        if (pav)
            pav->SetFadeAmount(afNewAlpha);
        pav = Get3D(true);
        if (pav)
            pav->SetFadeAmount(afNewAlpha);
    } else {
        NiAVObject *pAVObject = Get3D();
        if (pAVObject)
            pAVObject->SetFadeAmount(afNewAlpha);
    }
}

float Actor::GetAlpha() {
    if (!GetProcessLevel())
        return pCurrentProcess->QMaxAlpha();
    return 1.0f;
}

float Actor::GetAlphaMult() {
    AIProcess *ptr = pCurrentProcess;
    if (ptr)
        return ptr->GetAlphaMult();
    return 1.0f;
}

void Actor::SetAlphaMult(float afAlpha) {
    if (pCurrentProcess)
        pCurrentProcess->SetAlphaMult(afAlpha);
}

MagicSystem::WardState Actor::GetWardState() const {
    if (pCurrentProcess)
        return pCurrentProcess->GetWardState();
    return MagicSystem::WS_NONE;
}

void Actor::SetWardState(MagicSystem::WardState eState) {
    if (pCurrentProcess)
        pCurrentProcess->SetWardState(eState);
}

float Actor::GetMaxWardPower() const {
    AIProcess *selector = pCurrentProcess;
    if (selector)
        return selector->GetMaxWardPower();
    return -1.0f;
}

void Actor::SetMaxWardPower(float afVal) {
    if (pCurrentProcess)
        pCurrentProcess->SetMaxWardPower(afVal);
}

MagicTarget *Actor::GetMagicTarget() {
    if (this)
        return this;
    return 0;
}

bool Actor::CanAddActiveEffect() const {
    if (GetProcessLevel()) {
        if (GetProcessLevel() != PROCESS_TYPE_MIDDLE_HIGH)
            return false;
    }
    return true;
}

namespace {

bool AddTarget_IfGhostIgnoreSpell(Actor &arActor, MagicItem &arSpell) {
    if (arActor.GetGhost()) {
        if (arSpell.GetSpellType() == MagicSystem::ENCHANTMENT) {
            if (!arSpell.GetCastingType())
                return false;
        }
        unsigned int uiValue;
        if (arActor.QIsPlayer())
            uiValue = !arSpell.IsPermanent();
        else
            uiValue = arSpell.GetSpellType() != MagicSystem::ABILITY;
        if (uiValue)
            return true;
    }
    return false;
}

}  // namespace

void Actor::EffectRemoved(ActiveEffect *apEffect) {
    if (!apEffect)
        return;
    if (pCurrentProcess) {
        EffectSetting *pEffectSetting = apEffect->QEffectSetting();
        if (MagicSystem::CheckEffectFlares(pEffectSetting))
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
    if (!apPower)
        return;
    MagicSystem::SpellType type = apPower->GetSpellType();
    if (type == MagicSystem::POWER || QIsPlayer()) {
        float f = MagicUtilities::GetCooldownTimer(apPower);
        AddCastPower(apPower, f);
    }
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
    if (aeSpellType == POTYPE_SPELL || (aeSpellType == POTYPE_SPELL_RANGED && apItem->GetDelivery() == MagicSystem::AIMED)
        || (aeSpellType == POTYPE_SPELL_SELF && !apItem->GetDelivery()) || (aeSpellType == POTYPE_SPELL_TOUCH
        && apItem->GetDelivery() == MagicSystem::TOUCH))
        return true;
    return false;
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

namespace {

CheckSummonedActorEffect::CheckSummonedActorEffect(Actor *apTarget, bool abDispel) : pFoundEffect(0), pTarget(apTarget),
                                                   bDispel(abDispel) {}

}  // namespace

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
        MagicItem *targetSlot = apCaster->QCurrentSpell();
        if (apCaster->QIsCasting()) {
            if (!bIgnoreReadyState || apCaster->QMagicCasterState() != MagicCaster::READY) {
                MagicItem *current = pSpell;
                if (!current || targetSlot == current)
                    ucCastersCasting |= static_cast<unsigned char>(1 << esource);
            }
        }
    }
    if (!bFindAllCasters && ucCastersCasting)
        return false;
    return true;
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

void Actor::SetDualCasting(bool abVal) {
    if (!pCurrentProcess)
        return;
    MagicItem *pMagicItem = pSelectedSpell[0];
    if (!pMagicItem)
        return;
    if (pMagicItem->GetNoDualCastModifications())
        return;
    pCurrentProcess->SetDualCasting(abVal);
}

bool Actor::GetIsDualCasting() const {
    AIProcess *pObject = pCurrentProcess;
    if (pObject)
        return pObject->GetIsDualCasting();
    return false;
}

namespace {

DispelFirstOnlyFunctor::DispelFirstOnlyFunctor(Actor &arTarget, MagicItem *apSpell) : rTarget(arTarget), pSpell(apSpell) {}

StopStartEquipabilityFunctor::StopStartEquipabilityFunctor(Actor &arTarget, bool abStart) : rTarget(arTarget), bStart(abStart) {}

}  // namespace

bool Actor::HasCastableSpell(MagicSystem::CastingSource aeWhichHand) const {
    MagicItem *pMagicItem = pSelectedSpell[aeWhichHand];
    if (pMagicItem) {
        if (static_cast<unsigned int>(pMagicItem->GetSpellType()) != 6)
            return true;
    }
    return false;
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
    TESForm *f = pSelectedPower;
    if (f && f->GetFormTypeAsChar() == SPEL_ID)
        return static_cast<SpellItem *>(f);
    return 0;
}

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

unsigned int Actor::GetSoul() {
    AIProcess *ptr = pCurrentProcess;
    SOUL_LEVEL eValue;
    if (ptr && !ptr->GetSoulTrapped())
        eValue = MagicFormulas::GetActorSoulLevel(GetLevel(), IsNPC());
    else
        eValue = SOUL_NONE;
    return TESSoulGem::GetSoulLevelValue(eValue);
}

SOUL_LEVEL Actor::GetSoulLevel() {
    AIProcess *pAIProcess = pCurrentProcess;
    if (pAIProcess && !pAIProcess->GetSoulTrapped())
        return MagicFormulas::GetActorSoulLevel(GetLevel(), IsNPC());
    return SOUL_NONE;
}

bool Actor::TrapSoul(Actor *apTarget) {
    return false;
}

void Actor::DispelAlteredStates(EffectArchetypes::ArchetypeID aeException) {
    if (QFlag(MTF_INVISIBLE)) {
        if (aeException != EffectArchetypes::INVISIBILITY)
            Dispel(EffectArchetypes::INVISIBILITY, 0);
    }
    if (GetGhost()) {
        if (aeException != EffectArchetypes::ETHEREALIZE)
            Dispel(EffectArchetypes::ETHEREALIZE, 0);
    }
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
