#include "bsmain/xinisetting.h"
#include "shared/audio/bgsaudio.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/gameplay/bgssoundkeywordmapping.h"

namespace { extern KeywordStringSearchTree SKMSearchTree; }

namespace {

SettingT<INISettingCollection> fSidechainAttackSecs("fSidechainAttackSecs:Audio", 0.01f);
SettingT<INISettingCollection> fSidechainReleaseSecs("fSidechainReleaseSecs:Audio", 3.0f);
SettingT<INISettingCollection> fSidechainThresholdMinDB("fSidechainThresholdMinDB:Audio", -20.0f);
SettingT<INISettingCollection> fSidechainThresholdMaxDB("fSidechainThresholdMaxDB:Audio", -3.0f);
SettingT<GameSettingCollection> fSpeedOfSoundDefault("fSpeedOfSoundDefault", 10000.0f);
SettingT<GameSettingCollection> fRadioStationFuzzyRange("fRadioStationFuzzyRange", 0.5f);
SettingT<GameSettingCollection> uiRadioStaticAttackTimeMS("uiRadioStaticAttackTimeMS", 250u);
SettingT<GameSettingCollection> fPipboyRadioMinFrequency("fPipboyRadioMinFrequency", 80.0f);
SettingT<GameSettingCollection> fPipboyRadioMaxFrequency("fPipboyRadioMaxFrequency", 110.0f);

}  // namespace

namespace BGSAudio {

void RegisterKeywordSoundMapping(const BGSSoundKeywordMapping &arMapping) {
    SKMSearchTree.Insert(arMapping);
}

}  // namespace BGSAudio
