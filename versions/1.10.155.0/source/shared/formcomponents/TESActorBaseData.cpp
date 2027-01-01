#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> TESActorBaseData::iBaseDisposition("iBaseDisposition", 35);
SettingT<GameSettingCollection> TESActorBaseData::fAlignEvilMaxKarma("fAlignEvilMaxKarma", -250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignGoodMinKarma("fAlignGoodMinKarma", 250.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryEvilMaxKarma("fAlignVeryEvilMaxKarma", -750.0f);
SettingT<GameSettingCollection> TESActorBaseData::fAlignVeryGoodMinKarma("fAlignVeryGoodMinKarma", 750.0f);
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
