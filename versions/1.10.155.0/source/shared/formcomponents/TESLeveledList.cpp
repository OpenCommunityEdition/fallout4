#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);

namespace {

SettingT<INISettingCollection> bShowLLRandomRolls("bShowLLRandomRolls:Debug", false);

}  // namespace
