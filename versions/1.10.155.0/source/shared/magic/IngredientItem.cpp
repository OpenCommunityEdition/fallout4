#include "bscore/bscoretypes.h"
#include "bsmain/setting.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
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

namespace {

ItemPairSaver::ItemPairSaver(BGSSaveGameBuffer *apSaveGameBuffer) : apSaveGameBuffer(apSaveGameBuffer) {}

BSContainer::ForEachResult ItemPairSaver::operator()(unsigned __int64 aiVal) {
    apSaveGameBuffer->SaveFormID(aiVal >> 32, 0);
    apSaveGameBuffer->SaveFormID(static_cast<unsigned int>(aiVal), 0);
    return BSContainer::Continue;
}

}  // namespace

float IngredientItem::GetSkillUseModifier() {
    if (fSkillUseModifier == -1.0f)
        return fDefaultIngredientSkillUseModifier.Float();
    return fSkillUseModifier;
}

void IngredientItem::InitFromChunk(TESFile *apFile) {
    apFile->GetChunkData(const_cast<MagicItem::Data *>(GetData()), static_cast<unsigned int>(GetDataSize()));
}
