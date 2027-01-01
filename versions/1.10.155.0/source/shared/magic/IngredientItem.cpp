#include "bscore/bscoretypes.h"
#include "bscore/bstsingleton.h"
#include "bsmain/queuedfiles.h"
#include "bsmain/setting.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/magic/ingredientitem.h"
#include "shared/magic/ingredientitem.local.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/objects/tesobject.h"

extern SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier;

SettingT<GameSettingCollection> IngredientItem::iIngredientUseEffectThreshold("iIngredientUseEffectThreshold", 50);
SettingT<GameSettingCollection> IngredientItem::iIngredientAlchemyUses("iIngredientAlchemyUses", 0);
SettingT<GameSettingCollection> IngredientItem::iIngredientWortcraftUses("iIngredientWortcraftUses", 0);
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);

IngredientItem::~IngredientItem() {
    RemoveAllEffects();
    TESForm::ClearData();
}

void IngredientItem::InitializeData() {
    data.Initialize();
    MagicItem::InitializeData();
}

void IngredientItem::ClearData() {
    RemoveAllEffects();
    TESForm::ClearData();
}

void IngredientItem::CopyMagicItemData(MagicItem *apCopy) {
    if (apCopy && apCopy->GetFormTypeAsChar() == GetFormTypeAsChar())
        data = static_cast<IngredientItem *>(apCopy)->data;
}

bool IngredientItem::GetSkillUsageData(MagicItem::SkillUsageData &arData) const {
    if (!IsFood()) {
        arData.pSkill = &ActorValue::QALCHEMY();
        float scale = fSkillUseModifier;
        if (scale == -1.0f)
            scale = fDefaultIngredientSkillUseModifier.uValue.f;
        arData.fMagnitude = GetCost(0) * scale;
        return true;
    }
    return false;
}

void IngredientItem::SetIngredientEffectLearned(unsigned int aiEffectIndex) {
    gamedata.usKnownEffectFlags |= 1 << aiEffectIndex;
    AddChange(-2147483648);
}

void IngredientItem::LearnAllIngredientEffects() {
    for (unsigned int i = 0; i < 4; ++i) {
        gamedata.usKnownEffectFlags |= 1 << i;
        AddChange(-2147483648);
    }
}

unsigned int IngredientItem::LearnNextIngredientEffect() {
    unsigned int inext = 0xFFFFFFFF;
    unsigned int index = 0;
    for (; index < 4; ++index) {
        if (!GetIngredientEffectLearned(index))
            break;
    }
    if (index < 4) {
        SetIngredientEffectLearned(index);
        inext = index;
    }
    return inext;
}

unsigned int IngredientItem::AddIngredientUse(unsigned short asUses) {
    unsigned int uilearnedEffect = -1;
    gamedata.usPlayerUses += asUses;
    int ithresholdExcess = gamedata.usPlayerUses - iIngredientUseEffectThreshold.uValue.i;
    if (ithresholdExcess >= 0) {
        uilearnedEffect = LearnNextIngredientEffect();
        gamedata.usPlayerUses = ithresholdExcess;
    }
    AddChange(-2147483648);
    return uilearnedEffect;
}

namespace {

ItemPairSaver::ItemPairSaver(BGSSaveGameBuffer *apSaveGameBuffer) : apSaveGameBuffer(apSaveGameBuffer) {}

BSContainer::ForEachResult ItemPairSaver::operator()(unsigned __int64 aiVal) {
    apSaveGameBuffer->SaveFormID(aiVal >> 32, 0);
    apSaveGameBuffer->SaveFormID(static_cast<unsigned int>(aiVal), 0);
    return BSContainer::Continue;
}

}  // namespace

void IngredientItem::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    TESForm::SaveGame(apSaveGameBuffer);
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(0x80000000))
        apSaveGameBuffer->SaveDataEndian(&gamedata, 4, 1, 0);
}

void IngredientItem::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::LoadGame(apLoadGameBuffer);
    if (apLoadGameBuffer->GetChangeFlags().CheckFlags(0x80000000))
        apLoadGameBuffer->LoadDataEndian(&gamedata, 4, 1);
}

void IngredientItem::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm::Revert(apLoadGameBuffer);
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x80000000)) {
        gamedata.usKnownEffectFlags = 0;
        gamedata.usPlayerUses = 0;
    }
}

float IngredientItem::GetSkillUseModifier() {
    if (fSkillUseModifier == -1.0f)
        return fDefaultIngredientSkillUseModifier.Float();
    return fSkillUseModifier;
}

void IngredientItem::InitFromChunk(TESFile *apFile) {
    apFile->GetChunkData(const_cast<MagicItem::Data *>(GetData()), static_cast<unsigned int>(GetDataSize()));
}
