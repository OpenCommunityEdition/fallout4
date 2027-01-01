#include <string.h>
#include "bscore/bsreadwritelock.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/xinisetting.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesresponse.h"
#include "shared/tesforms/character/tesresponse.local.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"

SettingT<INISettingCollection> TESResponse::sFileTypeGame("sFileTypeGame:Voice", "wav");
SettingT<INISettingCollection> TESResponse::sFileTypeSource("sFileTypeSource:Voice", "wav");
SettingT<INISettingCollection> TESResponse::sFileTypeLip("sFileTypeLip:Voice", "lip");
SettingT<INISettingCollection> TESResponse::sFileTypeLTF("sFileTypeLTF:Voice", "ltf");
SettingT<INISettingCollection> TESResponse::sFileTypeFUZ("sFileTypeFUZ:Voice", "fuz");
SettingT<GameSettingCollection> TESResponse::iStandardEmotionValue("iStandardEmotionValue", 0);

namespace {

BSReadWriteLock CameraPathMapLock;
BSReadWriteLock StopOnSceneEndMapLock;
BSReadWriteLock CamTargetMapLock;
BSReadWriteLock CamLocMapLock;
BSReadWriteLock SpeakIdleMapLock;
BSReadWriteLock ListenIdleMapLock;
BSReadWriteLock VoiceSoundMapLock;

}  // namespace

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

bool TESResponse::TestAudioFullPath(char *apDest, const char *apDirPath, const char *apMPFileName, const char *apVoiceTypeName,
    const char *apFileName, const char *apFileExt) {
    *apDest = '\0';
    BSstrcat(apDest, 260, apDirPath);
    BSstrcat(apDest, 260, "\\");
    BSstrcat(apDest, 260, apMPFileName);
    BSstrcat(apDest, 260, "\\");
    BSstrcat(apDest, 260, apVoiceTypeName);
    BSstrcat(apDest, 260, "\\");
    BSstrcat(apDest, 260, apFileName);
    BSstrcat(apDest, 260, ".");
    BSstrcat(apDest, 260, apFileExt);
    return true;
}

BGSKeyword *TESResponse::GetAnimFaceArchType() const {
    return FaceArchetype.GetKeyword();
}

void TESResponse::SetAnimFaceArchType(BGSKeyword *apArchetype) {
    FaceArchetype.SetKeyword(apArchetype);
}

void TESResponse::GetAudioQuestTopicCombined(const TESTopic *apTopic, char *apOutBuffer, unsigned int auiBufferSize) {
    if (!auiBufferSize)
        return;
    if (!apOutBuffer || !apTopic || !apTopic->GetOwnerQuest())
        return;
    *apOutBuffer = '\0';
    char pquestname[272];
    char ptopicname[272];
    const char *s = apTopic->GetOwnerQuest()->GetFormEditorID();
    char *d = pquestname;
    while (*d++ = *s++)
        ;
    s = const_cast<TESTopic *>(apTopic)->GetFormEditorID();
    d = ptopicname;
    while (*d++ = *s++)
        ;
    unsigned __int64 iqlen = strlen(pquestname);
    unsigned __int64 imaxtlen = strlen(ptopicname);
    if (iqlen + imaxtlen > 25) {
        unsigned __int64 n = 15;
        if (iqlen > 10)
            pquestname[10] = '\0';
        else
            n = 25 - iqlen;
        ptopicname[n] = '\0';
    }
    BSsprintf(apOutBuffer, auiBufferSize, "%s_%s", pquestname, ptopicname);
}

void TESResponse::GetAudioFilename(char *apDest, const TESTopic *apOwnerTopic, const TESTopicInfo *apOwnerInfo,
    bool abIncludeQuestAndTopic) const {
    if (!apOwnerTopic || !apOwnerInfo)
        return;
    if (apOwnerInfo->QDataInfo()) {
        apOwnerTopic = apOwnerInfo->QDataInfo()->GetOwnerTopic();
        apOwnerInfo = apOwnerInfo->QDataInfo();
    }
    unsigned int temp = GetResponseID();
    if (temp) {
        const char *poverride = const_cast<TESTopicInfo *>(apOwnerInfo)->GetOverrideFilename();
        if (poverride) {
            BSsprintf(apDest, 260, "%s_%u", poverride, temp);
            return;
        }
        TESFile *pownerFile = const_cast<TESTopicInfo *>(apOwnerInfo)->GetFile(0);
        int idMask = pownerFile && pownerFile->GetSmallFile() ? 4095 : 0xFFFFFF;
        unsigned int infoID = apOwnerInfo->GetFormID() & idMask;
        if (abIncludeQuestAndTopic) {
            char pcombined[260];
            GetAudioQuestTopicCombined(apOwnerTopic, pcombined, 260);
            BSsprintf(apDest, 260, "%s_%08X_%u", pcombined, infoID, temp);
        } else {
            BSsprintf(apDest, 260, "%08X_%u", infoID, temp);
        }
    } else {
        BSstrcpy(apDest, 260, "New Response");
    }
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

TESResponse *TESResponse::Remove(TESResponse *apResp) {
    TESResponse *phead = this;
    if (apResp) {
        if (apResp == this) {
            phead = apResp->pNext;
            apResp->pNext = nullptr;
        } else {
            for (TESResponse *pcurr = this; pcurr; pcurr = pcurr->pNext) {
                if (pcurr->pNext == apResp) {
                    pcurr->pNext = apResp->pNext;
                    apResp->pNext = nullptr;
                    break;
                }
            }
        }
    }
    return phead;
}
