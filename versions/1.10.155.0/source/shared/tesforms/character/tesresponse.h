#pragma once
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
    RESPONSE_DATA_FILE();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    BGSKeyword * pAnimFaceArchType;  // 0x0
    BGSSoundDescriptorForm * pVoiceSound;  // 0x8
    unsigned int CameraTargetAliasID;  // 0x10
    unsigned int CameraLocationAliasID;  // 0x14
    unsigned short uiPercent;  // 0x18
    unsigned char ucResponseID;  // 0x1a
    bool bUseEmotion;  // 0x1b
};

class TESResponse {
public:
    struct RespData {
        RespData();
        unsigned short uiPercent;  // 0x0
        unsigned char ucResponseID;  // 0x2
        bool bUseEmotion;  // 0x3
    };
    TESResponse();
    ~TESResponse();
    void Copy(TESResponse * apCopy);
    void Load(TESFile * apFile);
    void LoadResponseText(TESFile & arFile);
    void InitItem(TESForm * apOwner);
    const char * GetResponseText() const;
    unsigned int GetResponseTextLength() const;
    static void GetAudioQuestTopicCombined(const TESTopic * apTopic, char * apOutBuffer, unsigned int auiBufferSize);
    void GetAudioFilename(char * apDest, const TESTopic * apOwnerTopic, const TESTopicInfo * apOwnerInfo, bool abIncludeQuestAndTopic) const;
    bool GetAudioFullPath(char * apDest, BGSVoiceType * apVoiceType, TESTopic * apOwnerTopic, TESTopicInfo * apOwnerInfo);
    FileFinder::FILE_LOCATION GetAudioFullPath(char *, const BGSVoiceType *, const TESTopic *, const TESTopicInfo *, bool, bool, const char *) const;
    unsigned int GetResponseID() const;
    void SetResponseID(unsigned char);
    BGSKeyword * GetAnimFaceArchType() const;
    void SetAnimFaceArchType(BGSKeyword * apArchetype);
    TESIdleForm * GetSpeakerIdle() const;
    void SetSpeakerIdle(TESIdleForm * apIdle);
    TESIdleForm * GetListenerIdle() const;
    void SetListenerIdle(TESIdleForm * apIdle);
    BGSSoundDescriptorForm * GetVoiceSound() const;
    void SetVoiceSound(BGSSoundDescriptorForm * apVoiceSound);
    bool GetUseEmotionCondition() const;
    void SetUseEmotionCondition(bool);
    unsigned int GetListCount();
    TESResponse * QNext() const;
    void AddTail(TESResponse * apResp);
    TESResponse * Remove(TESResponse * apResp);
    void SetNext(TESResponse * apResp);
    unsigned short GetInterruptPercent() const;
    void SetInterruptPercent(unsigned short auiValue);
    BGSCameraPath * GetCameraPath() const;
    void SetCameraPath(BGSCameraPath * apPath);
    unsigned int GetCameraTargetAlias() const;
    void SetCameraTargetAlias(unsigned int aID);
    unsigned int GetCameraLocationAlias() const;
    void SetCameraLocationAlias(unsigned int aID);
    bool GetStopOnSceneEnd() const;
    void SetStopOnSceneEnd(bool abFlag);
    void KillSDM();
protected:
    bool TestAudioFullPath(char * apDest, const char * apDirPath, const char * apMPFileName, const char * apVoiceTypeName, const char * apFileName, const char * apFileExt);
public:
    static SettingT<INISettingCollection> sFileTypeGame;
    static SettingT<INISettingCollection> sFileTypeSource;
    static SettingT<INISettingCollection> sFileTypeLip;
    static SettingT<INISettingCollection> sFileTypeLTF;
    static SettingT<INISettingCollection> sFileTypeFUZ;
    static SettingT<GameSettingCollection> iStandardEmotionValue;
protected:
    BGSLocalizedStringIL ResponseText;  // 0x0
    TESResponse * pNext;  // 0x8
    TESResponse::RespData Data;  // 0x10
    BGSTypedKeywordValue<15> FaceArchetype;  // 0x14
};
