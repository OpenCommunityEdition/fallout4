#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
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
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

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

}  // namespace ActiveEffectFactory

KeywordDispelFunctor::KeywordDispelFunctor(ActiveEffect &arThisEffect) : spThisEffect(&arThisEffect), pCurrentKeyword(0) {}

BSContainer::ForEachResult KeywordDispelFunctor::operator()(const BSTSmartPointer<ActiveEffect,
                                                          BSTSmartPointerIntrusiveRefCount> &arspActiveEffect) {
    if (arspActiveEffect && arspActiveEffect->QSpell() != spThisEffect->QSpell() && arspActiveEffect->QEffectSetting() &&
        arspActiveEffect->QEffectSetting()->HasKeyword(pCurrentKeyword, 0))
        arspActiveEffect->Dispel(true);
    return BSContainer::Continue;
}

IsSpellTargetFunctor::IsSpellTargetFunctor(MagicItem *apSpell) : pCheckSpell(apSpell), bFound(false) {}

bool IsSpellTargetFunctor::QFound() const {
    return bFound;
}

IsSpellTypeTargetFunctor::IsSpellTypeTargetFunctor(MagicSystem::SpellType aeSpellType) : eSpellType(aeSpellType), bFound(false) {}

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

MagicTarget::DispelFromBoundObject::DispelFromBoundObject(const MagicItem *apSpell,
                                                          BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
                                                          const TESBoundObject *apSource, const EffectItem *apSourceEffect,
                                                          MagicTarget *apTarget, MagicSystem::CastingSource aeSource) : pSpell(apSpell),
                                                          hCaster(ahCaster), pObject(apSource), pEffectItem(apSourceEffect),
                                                          pTarget(apTarget), eOnlyThisSource(aeSource) {}

namespace {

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

void MagicTarget::InvalidateCommandedActorEffect(ActiveEffect *apActiveEffect) {}

void ActiveEffectList::Save(BGSSaveFormBuffer *apSaveGameBuffer) const {
    unsigned int uiValue = this ? DataA.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiValue);
    for (unsigned int i = 0; i < uiValue; ++i)
        DataA[i]->SaveActiveEffect(apSaveGameBuffer);
}
