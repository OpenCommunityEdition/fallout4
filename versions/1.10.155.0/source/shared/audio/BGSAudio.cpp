#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/audio/bgsaudio.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundkeywordmapping.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"

namespace { extern KeywordStringSearchTree SKMSearchTree; }
namespace { extern bool ESMDataReady; }
namespace { extern BGSDefaultObject DefaultCategorySnapshot; }
namespace { extern SettingT<GameSettingCollection> fSpeedOfSoundDefault; }
namespace { extern SettingT<GameSettingCollection> fRadioStationFuzzyRange; }
namespace { extern SettingT<GameSettingCollection> fPipboyRadioMinFrequency; }
namespace { extern SettingT<GameSettingCollection> fPipboyRadioMaxFrequency; }
namespace { extern BGSDefaultObject RadioStaticSound; }
namespace { extern BGSDefaultObject RadioOnSound; }
namespace { extern BGSDefaultObject RadioOffSound; }
namespace { extern BGSDefaultObject TerminalLoop; }
namespace { extern BGSDefaultObject PipboyRadioSoundCategory; }
namespace { extern BGSDefaultObject WorldRadioSoundCategory; }
namespace { extern BGSDefaultObject PlayerVoiceSoundCategory; }
namespace { extern BGSDefaultObject HolotapeSoundCategory; }
namespace { extern BGSDefaultObject MainMenuSoundCategory; }
namespace { extern BGSDefaultObject WeatherSoundCategory; }
namespace { extern BGSDefaultObject RadioMusicTypeOverride; }
namespace { extern BGSDefaultObject PlayerSoundKeyword; }
namespace { extern BGSDefaultObject PowerArmorHelmetEffect; }
namespace { extern BGSDefaultObject PowerArmorHelmetEffectFP; }
namespace { extern BGSDefaultObject WorldRadioOutputModel; }
namespace { extern BGSDefaultObject PipboyMusicOutputModel; }
namespace { extern BGSDefaultObject PipboyVoiceOutputModel; }
namespace { extern BGSDefaultObject PipboyHolotapeOutputModel; }
namespace { extern BGSDefaultObject Player1stVoiceOutputModel; }
namespace { extern BGSDefaultObject Player1stOtherOutputModel; }
namespace { extern BGSDefaultObject Player3rdVoiceOutputModel; }
namespace { extern BGSDefaultObject Player3rdOtherOutputModel; }
namespace { extern BGSDefaultObject PlayerVoiceHelmetReverb; }

namespace {

KeywordStringSearchNode::KeywordStringSearchNode(const BGSKeyword *apKey) : pKey(apKey), pValue(0) {}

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

BGSSoundCategorySnapshot *QDefaultCategorySnapshot() {
    return static_cast<BGSSoundCategorySnapshot *>(ESMDataReady ? DefaultCategorySnapshot.QForm() : 0);
}

void SetESMDataReady(bool abVal) {
    ESMDataReady = abVal;
}

float QDefaultSpeedOfSound() {
    return fSpeedOfSoundDefault.Float();
}

float QRadioFuzzyRange() {
    return fRadioStationFuzzyRange.Float();
}

float QPipboyRadioMinFrequency() {
    return fPipboyRadioMinFrequency.Float();
}

float QPipboyRadioMaxFrequency() {
    return fPipboyRadioMaxFrequency.Float();
}

const BGSSoundDescriptorForm *QRadioStaticSound() {
    return static_cast<const BGSSoundDescriptorForm *>(ESMDataReady ? RadioStaticSound.QForm() : 0);
}

const BGSSoundDescriptorForm *QRadioOnSound() {
    return static_cast<const BGSSoundDescriptorForm *>(ESMDataReady ? RadioOnSound.QForm() : 0);
}

const BGSSoundDescriptorForm *QRadioOffSound() {
    return static_cast<const BGSSoundDescriptorForm *>(ESMDataReady ? RadioOffSound.QForm() : 0);
}

const BGSSoundDescriptorForm *QDefaultTerminalLoop() {
    return static_cast<const BGSSoundDescriptorForm *>(ESMDataReady ? TerminalLoop.QForm() : 0);
}

BGSSoundCategory *QPipboyRadioSoundCategory() {
    return static_cast<BGSSoundCategory *>(ESMDataReady ? PipboyRadioSoundCategory.QForm() : 0);
}

BGSSoundCategory *QWorldRadioSoundCategory() {
    return static_cast<BGSSoundCategory *>(ESMDataReady ? WorldRadioSoundCategory.QForm() : 0);
}

BGSSoundCategory *QPlayerVoiceSoundCategory() {
    return static_cast<BGSSoundCategory *>(ESMDataReady ? PlayerVoiceSoundCategory.QForm() : 0);
}

BGSSoundCategory *QHolotapeSoundCategory() {
    return static_cast<BGSSoundCategory *>(ESMDataReady ? HolotapeSoundCategory.QForm() : 0);
}

BGSSoundCategory *QMainMenuSoundCategory() {
    return static_cast<BGSSoundCategory *>(ESMDataReady ? MainMenuSoundCategory.QForm() : 0);
}

BGSSoundCategory *QWeatherSoundCategory() {
    return static_cast<BGSSoundCategory *>(ESMDataReady ? WeatherSoundCategory.QForm() : 0);
}

BGSMusicType *QRadioMusicTypeOverride() {
    return static_cast<BGSMusicType *>(ESMDataReady ? RadioMusicTypeOverride.QForm() : 0);
}

BGSKeyword *QPlayerSoundKeyword() {
    return static_cast<BGSKeyword *>(ESMDataReady ? PlayerSoundKeyword.QForm() : 0);
}

const BGSAudioEffectChain *QPowerArmorHelmetEffect() {
    return static_cast<const BGSAudioEffectChain *>(ESMDataReady ? PowerArmorHelmetEffect.QForm() : 0);
}

const BGSAudioEffectChain *QPowerArmorHelmetEffectFP() {
    return static_cast<const BGSAudioEffectChain *>(ESMDataReady ? PowerArmorHelmetEffectFP.QForm() : 0);
}

const BGSSoundOutput *QWorldRadioOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? WorldRadioOutputModel.QForm() : 0);
}

const BGSSoundOutput *QPipboyMusicOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? PipboyMusicOutputModel.QForm() : 0);
}

const BGSSoundOutput *QPipboyVoiceOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? PipboyVoiceOutputModel.QForm() : 0);
}

const BGSSoundOutput *QPipboyHolotapeOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? PipboyHolotapeOutputModel.QForm() : 0);
}

const BGSSoundOutput *QPlayer1stVoiceOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? Player1stVoiceOutputModel.QForm() : 0);
}

const BGSSoundOutput *QPlayer1stOtherOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? Player1stOtherOutputModel.QForm() : 0);
}

const BGSSoundOutput *QPlayer3rdVoiceOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? Player3rdVoiceOutputModel.QForm() : 0);
}

const BGSSoundOutput *QPlayer3rdOtherOutputModel() {
    return static_cast<const BGSSoundOutput *>(ESMDataReady ? Player3rdOtherOutputModel.QForm() : 0);
}

BGSReverbParameters *QPlayerVoiceHelmetReverb() {
    return static_cast<BGSReverbParameters *>(ESMDataReady ? PlayerVoiceHelmetReverb.QForm() : 0);
}

void RegisterKeywordSoundMapping(const BGSSoundKeywordMapping &arMapping) {
    SKMSearchTree.Insert(arMapping);
}

}  // namespace BGSAudio
