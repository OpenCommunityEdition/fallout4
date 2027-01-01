#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/iomanager.h"
#include "bsmain/queuedfiles.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "shared/ai/actorvalue.h"
#include "shared/animation/animationsystemfileloadutils.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/effectsettingcollection.h"
#include "shared/magic/magicitem.h"
#include "shared/magic/magicitem.local.h"
#include "shared/magic/magicitemfindfunctor.h"
#include "shared/magic/magicitemtraversalfunctor.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/gameplay/tesscript.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"

static EffectItem *plasteffect = 0;
namespace EffectArchetypes { bool IsFlagSet(ArchetypeID, unsigned int); }
namespace EffectArchetypes { ENUM_FORM_ID GetAssociatedFormType(ArchetypeID); }

namespace {

QueuedMagicItem::~QueuedMagicItem() {}

}  // namespace

MagicItem::MagicItem() : iHostileCount(0), pAVEffectSetting(0), uiPreloadCount(0) {}

void MagicItem::InitializeData() {
    TESForm::InitializeData();
}

MagicItem::~MagicItem() {
    RemoveAllEffects();
}

FindNonExcludedDeliveryFunctor::FindNonExcludedDeliveryFunctor(MagicSystem::Delivery aeDelivery) : eExcludedDelivery(aeDelivery) {}

bool FindNonExcludedDeliveryFunctor::MatchCondition(EffectItem *apItem) {
    return apItem && (apItem->QEffectSetting() ? apItem->QEffectSetting()->QDelivery() : 5) != eExcludedDelivery;
}

bool MagicItem::IsSelfTargetedOnly() {
    return GetDelivery() == MagicSystem::SELF;
}

bool MagicItem::IsTouchTargetedOnly() {
    return GetDelivery() == MagicSystem::TOUCH;
}

unsigned int MagicItem::GetMagicItemFormID() {
    return GetFormID();
}

MagicItem *MagicItem::GetMagicItemByNumericID(unsigned int aiFormID) {
    TESForm *pFormByNumericID = TESForm::GetFormByNumericID(aiFormID);
    if (pFormByNumericID && pFormByNumericID->IsMagicItem())
        return dynamic_cast<MagicItem *>(pFormByNumericID);
    return 0;
}

EffectSetting *MagicItem::GetAVEffect() {
    if (!pAVEffectSetting) {
        EffectItem *pavEffect = 0;
        int imaxCost = -2147483648;
        bool bcheckProjectile = GetDelivery() == MagicSystem::AIMED;
        for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
            int ithisCost = static_cast<int>((&listOfEffects.GetFirst())[i]->GetCost(0));
            if (!(&listOfEffects.GetFirst())[i]->IsDisabled() && ithisCost > imaxCost && (!bcheckProjectile
                || (&listOfEffects.GetFirst())[i]->QEffectSetting()->QProjectile())) {
                pavEffect = (&listOfEffects.GetFirst())[i];
                imaxCost = ithisCost;
            }
        }
        pAVEffectSetting = pavEffect ? pavEffect->QEffectSetting() : 0;
    }
    return pAVEffectSetting;
}

namespace {

PreloadCountVisitor::PreloadCountVisitor() : uiCount(0) {}

unsigned int PreloadCountVisitor::QCount() const {
    return uiCount;
}

void PreloadCountVisitor::VisitModel(TESModel *apModel) {
    ++uiCount;
}

void PreloadCountVisitor::VisitWeapon(TESObjectWEAP *apWEAP) {
    ++uiCount;
}

PreloadModelsVisitor::PreloadModelsVisitor(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> *apQueued) :
                                           pQueued(apQueued) {}

}  // namespace

bool MagicItem::IsLoading() {
    QueuedFile *pQueuedFile = spPreloadedItem.GetPtr();
    return !spPreloadedItem ? false : pQueuedFile->GetState() != BS_TASK_STATE_COMPLETED;
}

void MagicItem::LoadEffectItemList(TESFile *apFile, const char *apSpellName) {
    switch (apFile->GetTESChunk()) {
    case EFID_ID: {
        unsigned int ieffectID;
        apFile->GetChunkData(&ieffectID, 4);
        AddCompileIndex(ieffectID, apFile);
        EffectSetting *peffectSetting = dynamic_cast<EffectSetting *>(GetFormByNumericID(ieffectID));
        if (peffectSetting) {
            EffectItem *peffect = new EffectItem(peffectSetting, 0.0f, 0, 0);
            apFile->NextChunk();
            if (peffect->Load(apFile, apSpellName)) {
                AddEffect(peffect);
            } else {
                delete peffect;
                peffect = 0;
            }
            plasteffect = peffect;
        }
        break;
    }
    case CIDA_ID:
        if (plasteffect) {
            plasteffect->Load(apFile, apSpellName);
            if (plasteffect->IsHostile())
                ++iHostileCount;
        }
        break;
    }
}

void MagicItem::Copy(TESForm *apCopy) {
    if (apCopy) {
        CopyAllComponents(apCopy);
        CopyMagicItemData(static_cast<MagicItem *>(apCopy));
        RemoveAllEffects();
        for (unsigned int i = 0; i < static_cast<MagicItem *>(apCopy)->listOfEffects.QSize(); ++i)
            AddEffect(new EffectItem(static_cast<MagicItem *>(apCopy)->listOfEffects[i]));
    }
}

FindEqualsFunctor::FindEqualsFunctor(EffectItem *apTarget) : pLookFor(apTarget) {}

bool FindEqualsFunctor::MatchCondition(EffectItem *apItem) {
    return apItem == pLookFor;
}

bool MagicItem::HasEffect(const EffectSetting *apSetting) const {
    bool bfound = false;
    unsigned int i = listOfEffects.QSize();
    for (unsigned int j = 0; j < i && !bfound; ++j) {
        EffectItem *e = (&listOfEffects.GetFirst())[j];
        if (e) {
            const EffectSetting *o = e->QEffectSetting();
            if (o == apSetting && !e->IsDisabled())
                bfound = true;
        }
    }
    return bfound;
}

bool MagicItem::HasEffect(EffectArchetypes::ArchetypeID apEffect) const {
    for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
        if (listOfEffects[i] && listOfEffects[i]->QEffectSetting()->QEffectArchetype() == apEffect)
            return true;
    }
    return false;
}

bool MagicItem::HasScript(Script *apScript) {
    for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
        if (listOfEffects[i] && listOfEffects[i]->GetScript() == apScript && !listOfEffects[i]->QEffectSetting()->IsDisabled())
            return true;
    }
    return false;
}

bool MagicItem::HasAreaEffect() {
    for (int i = 0; i < listOfEffects.QSize(); ++i) {
        if (listOfEffects[i] && listOfEffects[i]->GetArea() > 0 && !listOfEffects[i]->QEffectSetting()->IsDisabled())
            return true;
    }
    return false;
}

bool MagicItem::HasActorValueEffect(const ActorValueInfo &arWhichActorValue) {
    for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
        if (listOfEffects[i] && EffectArchetypes::IsFlagSet(listOfEffects[i]->QEffectSetting()->QEffectArchetype(), 2) &&
            !listOfEffects[i]->QEffectSetting()->IsDisabled() &&
            (&arWhichActorValue == listOfEffects[i]->QEffectSetting()->QPrimaryAV() ||
            &arWhichActorValue == listOfEffects[i]->QEffectSetting()->QSecondaryAV()))
            return true;
    }
    return false;
}

EffectItem *MagicItem::GetUsageMonitorEffect() {
    for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
        if (listOfEffects[i] && listOfEffects[i]->QEffectSetting() == EffectSettingCollection::GetUsageMonitorEffectSetting())
            return listOfEffects[i];
    }
    return 0;
}

bool MagicItem::IsDisabled() const {
    for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
        if (listOfEffects[i] && listOfEffects[i]->QEffectSetting()->IsDisabled())
            return true;
    }
    return false;
}

void MagicItem::RemoveAllEffects() {
    for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
        EffectItem *effect = listOfEffects[i];
        delete effect;
    }
    listOfEffects.Clear(true);
}

void MagicItem::AdjustCost(float &arValue, Actor *apActor) const {}

bool MagicItem::HasSummonedActorEffect() {
    for (unsigned int i = 0; i < listOfEffects.QSize(); ++i) {
        if (listOfEffects[i] && listOfEffects[i]->QEffectSetting() &&
            EffectArchetypes::GetAssociatedFormType(listOfEffects[i]->QEffectSetting()->QEffectArchetype()) == NPC__ID)
            return true;
    }
    return false;
}

GetCostliestEffectFunctor::GetCostliestEffectFunctor(MagicSystem::Delivery aeDelivery, bool abAreaOnly) : pCostliestItem(0), iMaxCost(-1),
                                                     eDelivery(aeDelivery), bAreaOnly(abAreaOnly) {}

GetCostliestEffectFunctor::~GetCostliestEffectFunctor() {}

BSContainer::ForEachResult GetCostliestEffectFunctor::operator()(EffectItem *apItem) {
    MagicItem::CheckItemCost(apItem, eDelivery, bAreaOnly, pCostliestItem, iMaxCost);
    return BSContainer::Continue;
}

EffectItem *GetCostliestEffectFunctor::QCostliestItem() const {
    return pCostliestItem;
}

void MagicItem::SetCastingType(MagicSystem::CastingType aeCastingType) {}

void MagicItem::SetDelivery(MagicSystem::Delivery aeDelivery) {}

BSContainer::ForEachResult LongestDurationFunctor::operator()(EffectItem *apItem) {
    int iIntResult = QIntResult();
    int iDuration = apItem->GetDuration();
    SetResult(iDuration > iIntResult ? iDuration : iIntResult);
    return BSContainer::Continue;
}

int LongestDurationFunctor::QDuration() const {
    return QIntResult();
}

BSContainer::ForEachResult LargestAreaFunctor::operator()(EffectItem *apItem) {
    int iIntResult = QIntResult();
    int iArea = apItem->GetArea();
    SetResult(iArea > iIntResult ? iArea : iIntResult);
    return BSContainer::Continue;
}

int LargestAreaFunctor::QArea() const {
    return QIntResult();
}

bool MagicItem::IsValidDelivery(MagicSystem::Delivery aeDelivery) {
    return true;
}

float MagicItem::GetFixedCastDuration() const {
    return 0.0f;
}

float MagicItem::GetRange() const {
    return 0.0f;
}

bool MagicItem::CanCastUnderwater() const {
    bool bok = true;
    MagicSystem::Delivery eValue = const_cast<MagicItem *>(this)->GetDelivery();
    if (eValue >= MagicSystem::AIMED && eValue <= MagicSystem::TARGET_LOCATION)
        bok = false;
    return bok;
}

bool MagicItem::IgnoreResistance() const {
    return false;
}

bool MagicItem::IgnoreLOS() const {
    return false;
}

bool MagicItem::IsFood() const {
    return false;
}

bool MagicItem::GetNoAbsorb() const {
    return false;
}

bool MagicItem::GetNoDualCastModifications() const {
    return false;
}

bool MagicItem::IsTwoHanded() const {
    return false;
}

bool MagicItem::GetSkillUsageData(MagicItem::SkillUsageData &arSkillUsageData) const {
    return false;
}

void MagicItem::LoadChunkDataPostProcess(TESFile *apFile) {}

void MagicItem::Traverse(MagicItemTraversalFunctor &arFunctor) const {
    listOfEffects.ForEach(arFunctor);
}

bool MagicItem::ShouldAdjustEffects() const {
    if (IgnoreResistance())
        return false;
    switch (GetSpellType()) {
    case MagicSystem::ABILITY:
    case MagicSystem::WORTCRAFT:
    case MagicSystem::ADDICTION:
        return false;
    case MagicSystem::ENCHANTMENT:
        return GetCastingType() != 0;
    default:
        return true;
    }
}
