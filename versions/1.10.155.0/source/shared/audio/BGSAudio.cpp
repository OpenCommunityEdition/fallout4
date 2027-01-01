#include <ctype.h>
#include <stdlib.h>
#include <windows.h>
#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bscoremath.h"
#include "bscore/bstsingleton.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/audio/bgsaudio.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssoundcategorysnapshot.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundkeywordmapping.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"

namespace { template <class T> bool FormToSoundDescriptor(TESForm *, T *&); }
namespace BGSAudio { TESForm *FindSoundForm(const char *); }
namespace { extern float fSidechainAttackDeltaPerMS; }
namespace { extern float fSidechainReleaseDeltaPerMS; }
namespace { extern float fSidechainThresholdMaxAmp; }
namespace { extern float fSidechainThresholdMinAmp; }
namespace { extern float fSidechainTransitionPct; }
namespace { extern unsigned __int64 uiSidechainLastUpdate; }
namespace { void UpdateCategoryCompressionLevels(); }
namespace { extern SettingT<GameSettingCollection> uiRadioStaticAttackTimeMS; }
namespace { extern bool ESMDataReady; }
namespace { extern KeywordStringSearchTree SKMSearchTree; }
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
BGSDefaultObject RadioStaticSound("RadioStaticSD_DO", 132, "The sound to use for radio static.");
BGSDefaultObject RadioOnSound("RadioOnSD_DO", 132, "The sound to play when turning a radio on.");
BGSDefaultObject RadioOffSound("RadioOffSD_DO", 132, "The sound to play when turning a radio off.");

BGSDefaultObject TerminalLoop("TerminalLoopSD_DO", 132,
    "The default sound to play for Terminals in the world, if not overridden by the Terminal form's Looping Sound.");

BGSDefaultObject PipboyRadioSoundCategory("PipboyRadioCategory_DO", 134,
    "The SoundCategory to use for radio sounds that come from the Pipboy radio.");

BGSDefaultObject WorldRadioSoundCategory("WorldRadioCategory_DO", 134,
    "The SoundCategory to use for radio sounds that come from radios in the world.");

BGSDefaultObject PlayerVoiceSoundCategory("PlayerVoiceSoundCategory_DO", 134, "The SoundCategory to use for all player voice sounds.");
BGSDefaultObject HolotapeSoundCategory("HolotapeSoundCategory_DO", 134, "The SoundCategory to use for holotape voice sounds.");

BGSDefaultObject MainMenuSoundCategory("MainMenuSoundCategory_DO", 134,
    "The SoundCategory to use for UI SFX in the Main Menu. (Category on the Descriptor used elsewhere.)");

BGSDefaultObject WeatherSoundCategory("WeatherSoundCategory_DO", 134,
    "The SoundCategory for weather sounds. Acoustic Spaces can attenuate this category if desired.");

BGSDefaultObject DefaultCategorySnapshot("DefaultCategorySnapshot_DO", 152, "The SoundCategorySnapshot to use when no others are set.");

BGSDefaultObject RadioMusicTypeOverride("RadioMusicOverride_DO", 113,
    "The (probably silent) MusicType that is pushed to the Music Stack when the Pipboy radio is enabled.");

BGSDefaultObject PlayerSoundKeyword("PlayerSoundKeyword_DO", 4,
    "The sound-type keyword associated with player-fired weapons (used for determining audio).");

BGSDefaultObject PowerArmorHelmetEffect("PowerArmorHelmetEffect_DO", 149,
    "The audio effect chain to apply to voices coming out of a power armor helmet.");

BGSDefaultObject PowerArmorHelmetEffectFP("PowerArmorHelmetEffectFP_DO", 149,
    "The audio effect chain to apply to the player's voice when in 1st person with a PA helmet.");

BGSDefaultObject WorldRadioOutputModel("WorldRadioOutputModel_DO", 135, "The output model to apply to sounds coming out of world radios.");

BGSDefaultObject PipboyMusicOutputModel("PipboyMusicOutputModel_DO", 135,
    "The output model to apply to music coming out of the Pipboy radio.");

BGSDefaultObject PipboyVoiceOutputModel("PipboyVoiceOutputModel_DO", 135,
    "The output model to apply to voices coming out of the Pipboy radio.");

BGSDefaultObject PipboyHolotapeOutputModel("PipboyHolotapeOutputModel_DO", 135,
    "The output model to apply to sounds coming out of the Pipboy holotape player.");

BGSDefaultObject Player1stVoiceOutputModel("Player1stVoiceOutputModel_DO", 135,
    "The output model to apply to the player's voice lines when in 1st person.");

BGSDefaultObject Player3rdVoiceOutputModel("Player3rdVoiceOutputModel_DO", 135,
    "The output model to apply to the player's voice lines when in 3rd person.");

BGSDefaultObject Player1stOtherOutputModel("Player1stOtherOutputModel_DO", 135,
    "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 1st person.");

BGSDefaultObject Player3rdOtherOutputModel("Player3rdOtherOutputModel_DO", 135,
    "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 3rd person.");

BGSDefaultObject PlayerVoiceHelmetReverb("PlayerVoiceHelmetReverb_DO", 138,
    "The reverb type to apply to the player's voice when wearing Power Armor in 1st person.");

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

unsigned short QRadioStaticAttackTimeMS() {
    return uiRadioStaticAttackTimeMS.uValue.i;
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

BGSSoundCategory *QDialogVoiceSoundCategory() {
    if (ESMDataReady)
        return static_cast<BGSSoundCategory *>(BGSDefaultObjectManager::GetDefaultObject(DO_DIALOG_VOICE_CAT));
    return 0;
}

BGSSoundCategory *QNonDialogVoiceSoundCategory() {
    if (ESMDataReady)
        return static_cast<BGSSoundCategory *>(BGSDefaultObjectManager::GetDefaultObject(DO_NONDIALOG_VOICE_CAT));
    return 0;
}

BGSSoundCategory *QFadeFXDuringDialogueSoundCategory() {
    if (ESMDataReady)
        return static_cast<BGSSoundCategory *>(BGSDefaultObjectManager::GetDefaultObject(DO_FADE_FX_DURING_DIALOG_CAT));
    return 0;
}

BGSSoundCategory *QMasterSoundCategory() {
    if (ESMDataReady)
        return static_cast<BGSSoundCategory *>(BGSDefaultObjectManager::GetDefaultObject(DO_MASTER_SOUND_CAT));
    return 0;
}

BGSSoundCategory *QHolotapeSoundCategory() {
    return static_cast<BGSSoundCategory *>(ESMDataReady ? HolotapeSoundCategory.QForm() : 0);
}

BGSSoundCategory *QPauseDuringLoadingMenuCategory() {
    if (ESMDataReady)
        return static_cast<BGSSoundCategory *>(BGSDefaultObjectManager::GetDefaultObject(DO_PAUSE_DURING_LOADING_MENU_CAT));
    return 0;
}

BGSSoundCategory *QMusicCategory() {
    if (ESMDataReady)
        return static_cast<BGSSoundCategory *>(BGSDefaultObjectManager::GetDefaultObject(DO_MUSIC_CAT));
    return 0;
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

BGSMusicType *QDungeonClearedMusic() {
    if (ESMDataReady)
        return static_cast<BGSMusicType *>(BGSDefaultObjectManager::GetDefaultObject(DO_DUNGEON_CLEARED_MUSIC));
    return 0;
}

BGSMusicType *QBattleMusic() {
    if (ESMDataReady)
        return static_cast<BGSMusicType *>(BGSDefaultObjectManager::GetDefaultObject(DO_BATTLE_MUSIC));
    return 0;
}

BGSMusicType *QDeathMusic() {
    if (ESMDataReady)
        return static_cast<BGSMusicType *>(BGSDefaultObjectManager::GetDefaultObject(DO_DEATH_MUSIC));
    return 0;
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

const BGSSoundOutput *QUIOutputModel() {
    if (ESMDataReady)
        return static_cast<const BGSSoundOutput *>(BGSDefaultObjectManager::GetDefaultObject(DO_UI_OPM));
    return 0;
}

BGSReverbParameters *QDefaultReverb() {
    if (ESMDataReady)
        return static_cast<BGSReverbParameters *>(BGSDefaultObjectManager::GetDefaultObject(DO_REVERB_TYPE));
    return 0;
}

BGSReverbParameters *QPlayerVoiceHelmetReverb() {
    return static_cast<BGSReverbParameters *>(ESMDataReady ? PlayerVoiceHelmetReverb.QForm() : 0);
}

bool ResolveSoundID(unsigned int aiFormID, const BSISoundDescriptor *&aprDescriptor) {
    return FormToSoundDescriptor<BSISoundDescriptor const>(TESForm::GetFormByNumericID(aiFormID), aprDescriptor);
}

bool ResolveSoundName(const char *apFormName, const BSISoundDescriptor *&aprDescriptor) {
    return FormToSoundDescriptor<BSISoundDescriptor const>(FindSoundForm(apFormName), aprDescriptor);
}

unsigned int GetSoundKeywordPriority(const BGSKeyword &arSoundKeyword) {
    const char *pkeywordName = arSoundKeyword.GetFormEditorID();
    const char *cursor = pkeywordName ? pkeywordName : "";
    while (!isdigit(static_cast<unsigned char>(*cursor)) && *cursor)
        ++cursor;
    int ipriority = atoi(cursor);
    if (ipriority < 0)
        ipriority = -ipriority;
    return ipriority;
}

void RegisterKeywordSoundMapping(const BGSSoundKeywordMapping &arMapping) {
    SKMSearchTree.Insert(arMapping);
}

void UpdateSidechainCompression(float afLevel) {
    unsigned __int64 uicurrTick = GetTickCount64();
    unsigned __int64 uideltaMS = uicurrTick - uiSidechainLastUpdate;
    float fdesiredPct = BSMAX((afLevel - fSidechainThresholdMinAmp) / (fSidechainThresholdMaxAmp - fSidechainThresholdMinAmp), 0.0f);
    float fnewPct = fdesiredPct >= 1.0f ? 1.0f : fdesiredPct;
    float current = fSidechainTransitionPct;
    if (fnewPct > current) {
        float fValue = uideltaMS * fSidechainAttackDeltaPerMS + current;
        fSidechainTransitionPct = fValue < fnewPct ? fValue : fnewPct;
        UpdateCategoryCompressionLevels();
    } else if (fnewPct < current) {
        fSidechainTransitionPct = BSMAX(current - uideltaMS * fSidechainReleaseDeltaPerMS, 0.0f);
        UpdateCategoryCompressionLevels();
    }
    uiSidechainLastUpdate = uicurrTick;
}

}  // namespace BGSAudio
