#pragma once
#include "shared/misc/xgamesetting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/filefinder.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/character/bgskeyword.h"

class BGSCameraPath;
class BGSKeyword;
class BGSSoundDescriptorForm;
class BGSVoiceType;
class GameSettingCollection;
class INISettingCollection;
class TESFile;
class TESForm;
class TESIdleForm;
class TESResponse;
class TESTopic;
class TESTopicInfo;
template <class T> class SettingT;
namespace BSStreamer { class ScrapStreamer; }

struct RESPONSE_DATA_FILE {
    RESPONSE_DATA_FILE() {
        CameraTargetAliasID = 0xFFFFFFFF;
        CameraLocationAliasID = 0xFFFFFFFF;
        uiPercent = 0;
        ucResponseID = 0;
        bUseEmotion = true;
        pAnimFaceArchType = 0;
        pVoiceSound = 0;
    }
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    BGSKeyword *pAnimFaceArchType;
    BGSSoundDescriptorForm *pVoiceSound;
    unsigned int CameraTargetAliasID;
    unsigned int CameraLocationAliasID;
    unsigned short uiPercent;
    unsigned char ucResponseID;
    bool bUseEmotion;
};

class TESResponse {
public:
    struct RespData {
        RespData() : uiPercent(0), ucResponseID(0), bUseEmotion(false) {}
        unsigned short uiPercent;
        unsigned char ucResponseID;
        bool bUseEmotion;
    };
    TESResponse();
    ~TESResponse();
    void Copy(TESResponse *apCopy);
    void Load(TESFile *apFile);
    void LoadResponseText(TESFile &arFile);
    void InitItem(TESForm *apOwner);
    const char *GetResponseText() const;
    unsigned int GetResponseTextLength() const;
    static void GetAudioQuestTopicCombined(const TESTopic *apTopic, char *apOutBuffer, unsigned int auiBufferSize);
    void GetAudioFilename(char *apDest, const TESTopic *apOwnerTopic, const TESTopicInfo *apOwnerInfo, bool abIncludeQuestAndTopic) const;
    bool GetAudioFullPath(char *apDest, BGSVoiceType *apVoiceType, TESTopic *apOwnerTopic, TESTopicInfo *apOwnerInfo);
    FileFinder::FILE_LOCATION GetAudioFullPath(char *, const BGSVoiceType *, const TESTopic *, const TESTopicInfo *, bool, bool,
                                               const char *) const;
    unsigned int GetResponseID() const { return Data.ucResponseID; }
    void SetResponseID(unsigned char);
    BGSKeyword *GetAnimFaceArchType() const;
    void SetAnimFaceArchType(BGSKeyword *apArchetype);
    TESIdleForm *GetSpeakerIdle() const;
    void SetSpeakerIdle(TESIdleForm *apIdle);
    TESIdleForm *GetListenerIdle() const;
    void SetListenerIdle(TESIdleForm *apIdle);
    BGSSoundDescriptorForm *GetVoiceSound() const;
    void SetVoiceSound(BGSSoundDescriptorForm *apVoiceSound);
    bool GetUseEmotionCondition() const { return Data.bUseEmotion; }
    void SetUseEmotionCondition(bool);
    unsigned int GetListCount();
    TESResponse *QNext() const { return pNext; }
    void AddTail(TESResponse *apResp) {
        TESResponse *plast = this;
        while (plast->pNext)
            plast = plast->pNext;
        plast->pNext = apResp;
    }
    TESResponse *Remove(TESResponse *apResp);
    void SetNext(TESResponse *apResp) { pNext = apResp; }
    unsigned short GetInterruptPercent() const { return Data.uiPercent; }
    void SetInterruptPercent(unsigned short auiValue) { Data.uiPercent = auiValue; }
    BGSCameraPath *GetCameraPath() const;
    void SetCameraPath(BGSCameraPath *apPath);
    unsigned int GetCameraTargetAlias() const;
    void SetCameraTargetAlias(unsigned int aID);
    unsigned int GetCameraLocationAlias() const;
    void SetCameraLocationAlias(unsigned int aID);
    bool GetStopOnSceneEnd() const;
    void SetStopOnSceneEnd(bool abFlag);
    void KillSDM();
protected:
    bool TestAudioFullPath(char *apDest, const char *apDirPath, const char *apMPFileName, const char *apVoiceTypeName,
                           const char *apFileName, const char *apFileExt);
public:
    static SettingT<INISettingCollection> sFileTypeGame;
    static SettingT<INISettingCollection> sFileTypeSource;
    static SettingT<INISettingCollection> sFileTypeLip;
    static SettingT<INISettingCollection> sFileTypeLTF;
    static SettingT<INISettingCollection> sFileTypeFUZ;
    static SettingT<GameSettingCollection> iStandardEmotionValue;
protected:
    BGSLocalizedStringIL ResponseText;
    TESResponse *pNext;
    TESResponse::RespData Data;
    BGSTypedKeywordValue<15> FaceArchetype;
};
