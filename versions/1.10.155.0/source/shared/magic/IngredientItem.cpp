#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/magic/ingredientitem.h"
#include "shared/magic/ingredientitem.local.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> IngredientItem::iIngredientUseEffectThreshold("iIngredientUseEffectThreshold", 50);
SettingT<GameSettingCollection> IngredientItem::iIngredientAlchemyUses("iIngredientAlchemyUses", 0);
SettingT<GameSettingCollection> IngredientItem::iIngredientWortcraftUses("iIngredientWortcraftUses", 0);
SettingT<GameSettingCollection> fDefaultIngredientSkillUseModifier("fDefaultIngredientSkillUseModifier", 1.0f);

namespace {

ItemPairSaver::ItemPairSaver(BGSSaveGameBuffer *apSaveGameBuffer) : apSaveGameBuffer(apSaveGameBuffer) {}

}  // namespace
