#include "bscore/bsstring.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectitem.h"
#include "shared/magic/effectitem.local.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/effectsettingcollection.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/tesscript.h"

SettingT<GameSettingCollection> sMagicEffectItemPointsPlural("sMagicEffectItemPointsPlural", "pts");

EffectItem::EffectItem(EffectSetting *apEffectSetting, float afMagnitude, int aiDuration, int aiArea) : pEffectSetting(0), fRawCost(0.0f) {
    pEffectSetting = apEffectSetting;
    RecalculateRawCost();
    data.fMagnitude = afMagnitude;
    data.iArea = aiArea;
    data.iDuration = aiDuration;
    RecalculateRawCost();
}

void EffectItem::Initialize(EffectSetting *apEffectSetting, float afMagnitude, int aiDuration, int aiArea) {
    pEffectSetting = apEffectSetting;
    RecalculateRawCost();
    data.fMagnitude = afMagnitude;
    data.iArea = aiArea;
    data.iDuration = aiDuration;
    RecalculateRawCost();
}

EffectItem::EffectItem(const EffectItem *apEffect) : pEffectSetting(0), fRawCost(0.0f) {
    pEffectSetting = apEffect->pEffectSetting;
    RecalculateRawCost();
    data.iArea = 0;
    data.iDuration = 0;
    data.fMagnitude = 0.0f;
    RecalculateRawCost();
    Copy(apEffect);
}

EffectItem::~EffectItem() {
    Conditions.ClearAllConditionItems();
}

void EffectItem::InitItem(TESForm *apForm) {
    unsigned int f = apForm->GetFormFlags();
    unsigned char bit = f >> 3;
    if (bit & 1)
        return;
    if (GetConditions())
        Conditions.InitItem(apForm);
}

void EffectItem::SetEffect(EffectSetting *apEffectSetting) {
    pEffectSetting = apEffectSetting;
    RecalculateRawCost();
}

void EffectItemData::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    apSaveGameBuffer->SaveData(&fMagnitude, 4, 0);
    apSaveGameBuffer->SaveData(&iDuration, 4, 0);
    apSaveGameBuffer->SaveData(&iArea, 4, 0);
}

void EffectItemData::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(this), 4);
    apLoadGameBuffer->LoadData(&iDuration, 4);
    apLoadGameBuffer->LoadData(&iArea, 4);
}

EFFECT_ITEM_PRE_22::EFFECT_ITEM_PRE_22() : iMagnitude(0), iArea(0), iDuration(0) {}

Script *EffectItem::GetScript() {
    EffectSetting *psetting = QEffectSetting();
    if (EffectArchetypes::GetAssociatedFormType(psetting->QEffectArchetype()) == SCPT_ID) {
        TESForm *form = psetting->QAssociatedForm();
        if (form && form->GetFormTypeAsChar() == 22) {
            EffectSetting *currentData = QEffectSetting();
            return static_cast<Script *>(currentData->QAssociatedForm());
        }
    }
    return 0;
}

const BGSLocalizedString &EffectItem::GetEffectName() const {
    return pEffectSetting->GetEffectName();
}

bool EffectItem::IsHostile() {
    return pEffectSetting->IsFlagSet(EffectSetting::HOSTILE);
}

bool EffectItem::IsUsageMonitorEffect() {
    return QEffectSetting() == EffectSettingCollection::GetUsageMonitorEffectSetting();
}

void EffectItem::SetConditions(const TESCondition *apCondition) {
    if (apCondition) {
        Conditions.Copy(apCondition, 0);
    } else {
        TESCondition temp;
        Conditions.Copy(&temp, 0);
    }
}

namespace {

EffectItemReplaceTagsFunc::EffectItemReplaceTagsFunc(EffectItem *apItem, const char *apBeginTagFormat, const char *apEndTagFormat,
                                                     float aCalcedMagnitude, float aCalcedDuration) : pItem(apItem),
                                                     pBeginTagFormat(apBeginTagFormat), pEndTagFormat(apEndTagFormat),
                                                     CalcedMagnitude(aCalcedMagnitude), CalcedDuration(aCalcedDuration) {}

}  // namespace
