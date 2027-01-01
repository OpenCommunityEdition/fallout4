#pragma once
#include "bssystem/bsfixedstring.h"

class BGSKeyword;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSSoundDescriptorForm;
class TESIdleForm;
class TESObjectREFR;
class TESQuest;
class TESResponse;
class TESTopic;
class TESTopicInfo;

class DialogueResponse {
public:
    DialogueResponse(TESTopic * apTopic, TESTopicInfo * apInfo, TESObjectREFR * apSpeaker, TESResponse * apResponse, TESQuest * apQuest);
    DialogueResponse();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    const BSFixedStringCS & GetText() const;
    BGSKeyword * GetAnimArchTypeKeyword() const;
    const BSFixedString & GetVoice() const;
    BGSSoundDescriptorForm * GetVoiceSound() const;
    bool GetUseEmotion() const;
    unsigned short GetInterruptPercent() const;
    TESIdleForm * GetSpeakerIdle() const;
    TESIdleForm * GetListenerIdle() const;
    bool QSoundLip() const;
    void SetSoundLip(bool abVal);
    bool QEndOnSceneEnd() const;
    void SetText(const BSFixedStringCS & acText);
    void SetVoiceFile(const BSFixedString & acVoice);
private:
    BSFixedStringCS cText;  // 0x0
    BGSKeyword * pAnimFaceArchType;  // 0x8
    unsigned short uiPercent;  // 0x10
    BSFixedString strVoice;  // 0x18
    TESIdleForm * pSpeakerIdle;  // 0x20
    TESIdleForm * pListenIdle;  // 0x28
    BGSSoundDescriptorForm * pVoiceSound;  // 0x30
    bool bUseEmotion;  // 0x38
    bool bSoundLip;  // 0x39
    bool bEndonSceneEnd;  // 0x3a
};
