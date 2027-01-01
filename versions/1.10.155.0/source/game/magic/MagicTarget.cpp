#include <intrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "game/magic/magiccaster.h"
#include "game/magic/magictarget.h"
#include "game/magic/magictarget.local.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesenchantableform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formulas/magicformulas.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitemfindfunctor.h"
#include "shared/magic/magicitemfindkeywordfunctor.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> sMagicEffectResisted;
namespace SendHUDMessage { void ShowHUDMessage(const char *apcMessageA, const char *apcSoundA, bool abThrottle, bool abWarning); }
extern ActiveEffect *(*InstantiateFunctionsA[50])(Actor *, MagicItem *, EffectItem *);
extern bool (*CheckCastFunctionsA[50])(MagicCaster *, MagicItem *, EffectItem *, unsigned int &);
extern bool (*CheckTargetFunctionsA[50])(ActiveEffectFactory::CheckTargetArgs &);
namespace { bool GetEffectsDispel(const MagicItem &); }

namespace ActiveEffectFactory {

void RegisterActiveEffect(EffectArchetypes::ArchetypeID aeArchetype,
                          ActiveEffect *(*apInstantiateFunction)(Actor *, MagicItem *, EffectItem *),
                          bool (*apCheckCastFunction)(MagicCaster *, MagicItem *, EffectItem *, unsigned int &),
                          bool (*apCheckTargetFunction)(CheckTargetArgs &)) {
    InstantiateFunctionsA[aeArchetype] = apInstantiateFunction;
    CheckCastFunctionsA[aeArchetype] = apCheckCastFunction;
    CheckTargetFunctionsA[aeArchetype] = apCheckTargetFunction;
}

AutoAERegistrar::AutoAERegistrar(EffectArchetypes::ArchetypeID aeArchetypeID,
                                 ActiveEffect *(*apInstantiateFunction)(Actor *, MagicItem *, EffectItem *),
                                 bool (*apCheckCastFunction)(MagicCaster *, MagicItem *, EffectItem *, unsigned int &),
                                 bool (*apCheckTargetFunction)(CheckTargetArgs &)) {
    CheckTargetFunctionsA[aeArchetypeID] = apCheckTargetFunction;
    InstantiateFunctionsA[aeArchetypeID] = apInstantiateFunction;
    CheckCastFunctionsA[aeArchetypeID] = apCheckCastFunction;
}

bool CheckCast(MagicCaster *apCaster, MagicItem *apSpell, EffectItem *apEffectItem, unsigned int &auiReason) {
    return apEffectItem && (!CheckCastFunctionsA[apEffectItem->QEffectSetting()->QEffectArchetype()] ||
        CheckCastFunctionsA[apEffectItem->QEffectSetting()->QEffectArchetype()](apCaster, apSpell, apEffectItem, auiReason));
}

void ReportAddTargetFailure(const CheckTargetArgs &arArgs) {
    if (arArgs.pCaster && arArgs.pCaster->QIsPlayer()) {
        char msg[1024];
        msg[0] = '\0';
        if (arArgs.eFailReason != CheckTargetArgs::CTFR_TARGET_LEVEL_TOO_HIGH || !arArgs.pTarget)
            return;
        TESObjectREFR *ptargetREFR = arArgs.pTarget->GetTargetStatsObject();
        if (ptargetREFR && arArgs.pSpell && arArgs.pSpell->GetFullNameLength()) {
            const char *format = sMagicEffectResisted.String();
            const char *spell = arArgs.pSpell->GetFullName();
            const char *name = ptargetREFR->GetBaseFullName();
            BSsprintf(msg, 1024, format, name, spell);
        }
        if (msg[0])
            SendHUDMessage::ShowHUDMessage(msg, 0, true, true);
    }
}

}  // namespace ActiveEffectFactory

KeywordDispelFunctor::KeywordDispelFunctor(ActiveEffect &arThisEffect) : spThisEffect(&arThisEffect), pCurrentKeyword(0) {}

BSContainer::ForEachResult KeywordDispelFunctor::operator()(const BSTSmartPointer<ActiveEffect,
                                                          BSTSmartPointerIntrusiveRefCount> &arspActiveEffect) {
    if (arspActiveEffect && arspActiveEffect->QSpell() != spThisEffect->QSpell() && arspActiveEffect->QEffectSetting() &&
        arspActiveEffect->QEffectSetting()->HasKeyword(pCurrentKeyword, 0))
        arspActiveEffect->Dispel(true);
    return BSContainer::Continue;
}

Actor *MagicTarget::GetTargetAsActor() {
    if (MagicTargetIsActor())
        return static_cast<Actor *>(this);
    return 0;
}

IsSpellTargetFunctor::IsSpellTargetFunctor(MagicItem *apSpell) : pCheckSpell(apSpell), bFound(false) {}

BSContainer::ForEachResult IsSpellTargetFunctor::operator()(const BSTSmartPointer<ActiveEffect> &arspEffect) {
    ActiveEffect *effect = arspEffect.GetPtr();
    bFound = effect && effect->QSpell() == pCheckSpell && !effect->QEffectItem()->IsUsageMonitorEffect();
    return static_cast<BSContainer::ForEachResult>(!bFound);
}

bool IsSpellTargetFunctor::QFound() const {
    return bFound;
}

IsSpellTypeTargetFunctor::IsSpellTypeTargetFunctor(MagicSystem::SpellType aeSpellType) : eSpellType(aeSpellType), bFound(false) {}

BSContainer::ForEachResult IsSpellTypeTargetFunctor::operator()(const BSTSmartPointer<ActiveEffect> &arspEffect) {
    bFound = arspEffect.GetPtr() && arspEffect->QSpell() && arspEffect->QSpell()->GetSpellType() == eSpellType && !arspEffect->IsDone();
    return static_cast<BSContainer::ForEachResult>(!bFound);
}

bool IsSpellTypeTargetFunctor::QFound() const {
    return bFound;
}

bool MagicTarget::IsEnchantmentTarget(TESBoundObject *apEnchantmentSource, ExtraDataList *apExtra) {
    bool bfound = false;
    if (apEnchantmentSource) {
        TBO_InstanceData *pinstdata = apExtra ? apExtra->GetInstanceData() : nullptr;
        TESEnchantableForm::ForEachEnchantingOnForm(apEnchantmentSource, apExtra, pinstdata, [&](EnchantmentItem *apEnch) -> BSContainer::ForEachResult {
            if (apEnch) {
                ForEachActiveEffect([&](const BSTSmartPointer<ActiveEffect> &arspActiveEffect) -> BSContainer::ForEachResult {
                    bfound = arspActiveEffect && arspActiveEffect->QSpell() == apEnch && arspActiveEffect->QEnchantmentSource() == apEnchantmentSource;
                    return bfound ? BSContainer::Stop : BSContainer::Continue;
                });
            }
            return bfound ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bfound;
}

FindEffectKeywordOnTargetFunctor::FindEffectKeywordOnTargetFunctor(const BGSKeyword *apKeyword) : MagicItemFindKeywordFunctor(apKeyword),
                                                                   pSpell(0) {}

MagicItem *FindEffectKeywordOnTargetFunctor::QSpell() const {
    return pSpell;
}

ActiveEffect *MagicTarget::FindEffect(MagicItem *apSpell, EffectItem *apEffectItem) {
    ActiveEffect *pactiveEffect = nullptr;

    ForEachActiveEffect([&](const BSTSmartPointer<ActiveEffect> &arspActiveEffect) -> BSContainer::ForEachResult {
        if (arspActiveEffect && arspActiveEffect->QSpell() == apSpell && arspActiveEffect->QEffectItem() == apEffectItem)
            pactiveEffect = arspActiveEffect.GetPtr();
        return pactiveEffect ? BSContainer::Stop : BSContainer::Continue;
    });
    return pactiveEffect;
}

MagicTarget::IPostCreationModification::~IPostCreationModification() {}

namespace {

HasSameUsageEffect::HasSameUsageEffect(const EffectItem *apUsage) : pUsage(apUsage) {}

float CalcEffectiveMagnitude(EffectItem *apEffectItem) {
    EffectSetting *state = apEffectItem->QEffectSetting();
    float rangeMax = state->GetTaperCurve();
    EffectSetting *pEffectSetting = apEffectItem->QEffectSetting();
    float pitch = pEffectSetting->GetTaperWeight();
    EffectSetting *otherState = apEffectItem->QEffectSetting();
    float rangeMin = otherState->GetTaperDuration();
    EffectSetting *newState = apEffectItem->QEffectSetting();
    float offset = newState->GetTaperDuration();
    MagicFormulas::CalcActiveEffectMagnitude(0.0f, apEffectItem->GetFullDuration(), rangeMin, pitch, rangeMax);
    return 0.0f;
}

ResetElapsedTimeMatchingEffects::ResetElapsedTimeMatchingEffects(const MagicTarget::AddTargetData &arData, float afResistance) :
                                                                 rData(arData), fResistance(afResistance), bResetOne(false) {}

}  // namespace

namespace StartSpellHelpers {

EffectGatherFunctor::EffectGatherFunctor() {}

SpellEffectGatherFunctor::SpellEffectGatherFunctor(MagicItem *apSpell) : pSpell(apSpell) {}

BSContainer::ForEachResult SpellEffectGatherFunctor::operator()(const BSTSmartPointer<ActiveEffect,
                                                              BSTSmartPointerIntrusiveRefCount> &arspEffect) {
    if (arspEffect && arspEffect->QSpell() == pSpell && !arspEffect->IsStarted())
        ResultsA.Add(arspEffect);
    return BSContainer::Continue;
}

DoneEffectGatherFunctor::DoneEffectGatherFunctor() {}

BSContainer::ForEachResult DoneEffectGatherFunctor::operator()(const BSTSmartPointer<ActiveEffect,
                                                             BSTSmartPointerIntrusiveRefCount> &arspEffect) {
    if (arspEffect && arspEffect->IsDone())
        ResultsA.Add(arspEffect);
    return BSContainer::Continue;
}

}  // namespace StartSpellHelpers

void MagicTarget::DispelQueuedSpells() {
    while (pPostUpdateDispelList) {
        SpellDispelData *pcurr = pPostUpdateDispelList;
        pPostUpdateDispelList = pPostUpdateDispelList->pNext;
        if (pcurr) {
            Dispel(pcurr->pSpell, pcurr->hCaster, pcurr->spActiveEffect.GetPtr());
            delete pcurr;
        }
    }
}

MagicTarget::DispelFromBoundObject::DispelFromBoundObject(const MagicItem *apSpell,
                                                          BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
                                                          const TESBoundObject *apSource, const EffectItem *apSourceEffect,
                                                          MagicTarget *apTarget, MagicSystem::CastingSource aeSource) : pSpell(apSpell),
                                                          hCaster(ahCaster), pObject(apSource), pEffectItem(apSourceEffect),
                                                          pTarget(apTarget), eOnlyThisSource(aeSource) {}

BSContainer::ForEachResult MagicTarget::DispelFromBoundObject::operator()(const BSTSmartPointer<ActiveEffect> &arspEffect) {
    ActiveEffect *pActiveEffect = arspEffect.GetPtr();
    if (pActiveEffect && !pActiveEffect->IsDone() && pActiveEffect->QSpell() == pSpell && (hCaster == BSUntypedPointerHandle<>::hNull
        || pActiveEffect->QCaster() == hCaster) && (!pObject || pObject == pActiveEffect->QEnchantmentSource())) {
        bool bResult;
        if (pEffectItem && (bResult = const_cast<EffectItem *>(pEffectItem)->Compare(pActiveEffect->QEffectItem()), bResult))
            return BSContainer::Continue;
        if (eOnlyThisSource == MagicSystem::CASTING_SOURCE_COUNT || arspEffect->QCastingSource() == eOnlyThisSource) {
            if (pTarget->QUpdating()) {
                BSPointerHandle<Actor> home = hCaster;
                pTarget->QueueSpellDispel(pSpell, home, arspEffect);
                return BSContainer::Continue;
            }
            arspEffect->Dispel(true);
        }
    }
    return BSContainer::Continue;
}

namespace {

bool GetEffectsDispel(const MagicItem &arSpell) {
    bool bdispel = !arSpell.IsPermanent();
    if (bdispel) {
        switch (arSpell.GetSpellType()) {
        case MagicSystem::SPELL:
        case MagicSystem::POWER:
        case MagicSystem::LESSER_POWER:
        case MagicSystem::POTION:
        case MagicSystem::WORTCRAFT:
        case MagicSystem::VOICE_POWER:
        case MagicSystem::SCROLL:
            bdispel = true;
            break;
        case MagicSystem::ENCHANTMENT:
            bdispel = arSpell.GetCastingType() != 0;
            break;
        default:
            break;
        }
    }
    return bdispel;
}

DispelEffectFunctor::DispelEffectFunctor(bool abDispelImmediately) : bDispelImmediately(abDispelImmediately) {}

BSContainer::ForEachResult DispelEffectFunctor::operator()(const BSTSmartPointer<ActiveEffect,
                                                         BSTSmartPointerIntrusiveRefCount> &arspEffect) {
    MagicItem *pMagicItem = arspEffect ? arspEffect->QSpell() : 0;
    if (pMagicItem && GetEffectsDispel(*pMagicItem))
        arspEffect->Dispel(bDispelImmediately);
    return BSContainer::Continue;
}

}  // namespace

MagicTarget *MagicTarget::GetMagicTargetByNumericID(unsigned int aiFormID) {
    TESForm *pFormByNumericID = TESForm::GetFormByNumericID(aiFormID);
    if (pFormByNumericID) {
        TESObjectREFR *pReference = pFormByNumericID->IsReference();
        if (pReference)
            return pReference->GetMagicTarget();
        return 0;
    }
    return 0;
}

bool MagicTarget::IsAddicted(AlchemyItem *apAddictedToPotion) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    SpellItem *paddictionItem = apAddictedToPotion ? apAddictedToPotion->QAddictionItem() : nullptr;
    if (paddictionItem) {
        ForEachActiveEffect([&](const BSTSmartPointer<ActiveEffect> &arspActiveEffect) -> BSContainer::ForEachResult {
            if (arspActiveEffect && arspActiveEffect->QSpell() == paddictionItem)
                eresult = BSContainer::Stop;
            return eresult;
        });
    }
    return eresult == BSContainer::Stop;
}

void MagicTarget::TransferEffect(ActiveEffect *apEffect, MagicTarget *apNewTarget) {
    if (apEffect && apNewTarget)
        QueueTransferEffect(*apEffect, *apNewTarget);
}

float MagicTarget::CheckResistance(const MagicItem *apMagicItem, EffectItem *apEffectItem, TESBoundObject *apBoundObject) const {
    return 1.0f;
}

void MagicTarget::EffectAdded(ActiveEffect *apActiveEffect) {}

void MagicTarget::EffectRemoved(ActiveEffect *apActiveEffect) {}

void MagicTarget::EffectActiveStatusChanged(ActiveEffect *apActiveEffect) {}

bool MagicTarget::CheckAbsorb(Actor *apActor, MagicItem *apMagicItem, const EffectItem *apEffectItem) {
    return false;
}

FindActiveEffectByIDFunctor::FindActiveEffectByIDFunctor(unsigned short ausID) : usID(ausID) {}

BSContainer::ForEachResult FindActiveEffectByIDFunctor::operator()(const BSTSmartPointer<ActiveEffect> &arspEffect) {
    ActiveEffect *pActiveEffect = arspEffect.GetPtr();
    if (pActiveEffect) {
        if (pActiveEffect->QUniqueID() == usID) {
            spFoundEffect = pActiveEffect;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}

void MagicTarget::InvalidateCommandedActorEffect(ActiveEffect *apActiveEffect) {}

void MagicTarget::HandleRemoveActiveEffect(const BSTSmartPointer<ActiveEffect> &arspEffect) {
    ActiveEffect *pEffect = arspEffect.GetPtr();
    if (pEffect) {
        ActiveEffectList *plist = GetActiveEffectList();
        if (plist) {
            EffectRemoved(pEffect);
            pEffect->OnRemove();
            plist->Remove(*pEffect);
        }
    }
}

void ActiveEffectList::Save(BGSSaveFormBuffer *apSaveGameBuffer) const {
    unsigned int uiValue = this ? DataA.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiValue);
    for (unsigned int i = 0; i < uiValue; ++i)
        DataA[i]->SaveActiveEffect(apSaveGameBuffer);
}
