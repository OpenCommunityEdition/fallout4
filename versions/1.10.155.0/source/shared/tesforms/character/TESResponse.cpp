#include "bsmain/xinisetting.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesresponse.h"
#include "shared/tesforms/character/tesresponse.local.h"

SettingT<INISettingCollection> TESResponse::sFileTypeGame("sFileTypeGame:Voice", "wav");
SettingT<INISettingCollection> TESResponse::sFileTypeSource("sFileTypeSource:Voice", "wav");
SettingT<INISettingCollection> TESResponse::sFileTypeLip("sFileTypeLip:Voice", "lip");
SettingT<INISettingCollection> TESResponse::sFileTypeLTF("sFileTypeLTF:Voice", "ltf");
SettingT<INISettingCollection> TESResponse::sFileTypeFUZ("sFileTypeFUZ:Voice", "fuz");
SettingT<GameSettingCollection> TESResponse::iStandardEmotionValue("iStandardEmotionValue", 0);

TESResponse::~TESResponse() {
    SetCameraPath(0);
    SetStopOnSceneEnd(false);
    SetSpeakerIdle(0);
    SetListenerIdle(0);
    SetVoiceSound(0);
    SetCameraTargetAlias(0xFFFFFFFF);
    SetCameraLocationAlias(0xFFFFFFFF);
}

const char *TESResponse::GetResponseText() const {
    return ResponseText.QString();
}

RESPONSE_DATA_OLD::RESPONSE_DATA_OLD() {
    uiEmotionValue = 50;
    uiConversationTopic = 0;
    bUseEmotion = true;
    uiUnused = 0;
    uiPercent = 0;
    ucResponseID = 0;
    uiVoiceSound = 0;
}

void TESResponse::LoadResponseText(TESFile &arFile) {
    ResponseText.LoadChunk(arFile);
}
