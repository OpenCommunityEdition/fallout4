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
    DialogueResponse(TESTopic *apTopic, TESTopicInfo *apInfo, TESObjectREFR *apSpeaker, TESResponse *apResponse, TESQuest *apQuest);
    DialogueResponse();
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    const BSFixedStringCS &GetText() const { return cText; }
    BGSKeyword *GetAnimArchTypeKeyword() const { return pAnimFaceArchType; }
    const BSFixedString &GetVoice() const { return strVoice; }
    BGSSoundDescriptorForm *GetVoiceSound() const { return pVoiceSound; }
    bool GetUseEmotion() const { return bUseEmotion; }
    unsigned short GetInterruptPercent() const { return uiPercent; }
    TESIdleForm *GetSpeakerIdle() const { return pSpeakerIdle; }
    TESIdleForm *GetListenerIdle() const;
    bool QSoundLip() const { return bSoundLip; }
    void SetSoundLip(bool abVal) { bSoundLip = abVal; }
    bool QEndOnSceneEnd() const { return bEndonSceneEnd; }
    void SetText(const BSFixedStringCS &acText) { cText = acText; }
    void SetVoiceFile(const BSFixedString &acVoice) { strVoice = acVoice; }
private:
    BSFixedStringCS cText;
    BGSKeyword *pAnimFaceArchType;
    unsigned short uiPercent;
    BSFixedString strVoice;
    TESIdleForm *pSpeakerIdle;
    TESIdleForm *pListenIdle;
    BGSSoundDescriptorForm *pVoiceSound;
    bool bUseEmotion;
    bool bSoundLip;
    bool bEndonSceneEnd;
};
