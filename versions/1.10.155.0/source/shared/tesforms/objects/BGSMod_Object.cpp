#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/bgsmod_object.h"

namespace {

SettingT<GameSettingCollection> iLootJoyLevelsPerTier("iLootJoyLevelsPerTier", 5);
SettingT<GameSettingCollection> iLootJoyLvlsPerTierScaledOffset("iLootJoyLvlsPerTierScaledOffset", 0);
SettingT<GameSettingCollection> iLootJoyStandardTiersAllowedBelow("iLootJoyStandardTiersAllowedBelow", 10);
SettingT<GameSettingCollection> iLootJoyEpicTiersAllowedBelow("iLootJoyEpicTiersAllowedBelow", 0);
SettingT<GameSettingCollection> iLootJoyMaxRankDefault("iLootJoyMaxRankDefault", 4);
SettingT<GameSettingCollection> sRankSuffix00("sRankSuffix00", "");
SettingT<GameSettingCollection> sRankSuffix01("sRankSuffix01", "I");
SettingT<GameSettingCollection> sRankSuffix02("sRankSuffix02", "II");
SettingT<GameSettingCollection> sRankSuffix03("sRankSuffix03", "III");
SettingT<GameSettingCollection> sRankSuffix04("sRankSuffix04", "IV");
SettingT<GameSettingCollection> sRankSuffix05("sRankSuffix05", "V");
SettingT<GameSettingCollection> sRankSuffix06("sRankSuffix06", "VI");
SettingT<GameSettingCollection> sRankSuffix07("sRankSuffix07", "VII");
SettingT<GameSettingCollection> sRankSuffix08("sRankSuffix08", "VIII");
SettingT<GameSettingCollection> sRankSuffix09("sRankSuffix09", "IX");
SettingT<GameSettingCollection> sRankSuffix10("sRankSuffix10", "X");
SettingT<GameSettingCollection> sRankSuffixXX("sRankSuffixXX", "X+");

}  // namespace

namespace BGSMod { namespace Attachment {

SettingT<GameSettingCollection> iDefaultObjectModKeywordChance("iDefaultObjectModKeywordChance", 50);

void Mod::Reset() {
    bOptional = false;
    bChildrenExclusive = false;
    cTargetFormType = 0;
    cMaxRank = 0;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
}

}}  // namespace BGSMod::Attachment
