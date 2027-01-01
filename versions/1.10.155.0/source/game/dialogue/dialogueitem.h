#pragma once
#include "bscore/bstarray.h"
#include "shared/sharedenums.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSTArrayHeapAllocator;
class DialogueItem;
class DialogueResponse;
class TESObjectREFR;
class TESQuest;
class TESTopic;
class TESTopicInfo;

class DialogueItem {
public:
    DialogueItem(DialogueItem && aRhs);
    DialogueItem(TESQuest * apQuest, TESTopic * apTopic, TESTopicInfo * apInfo, TESObjectREFR * apSpeaker);
    DialogueItem();
    ~DialogueItem();
    const DialogueItem & operator=(DialogueItem && aRhs);
    bool FirstResponse();
    bool NextResponse();
    bool HasNextResponse() const;
    DialogueResponse * GetCurrentResponse() const;
    TESObjectREFR * GetSpeaker() const;
    TESTopicInfo * GetInfo() const;
    TESTopic * GetTopic() const;
    TESQuest * GetQuest() const;
    bool QEndResponse() const;
    void SetEndResponse(bool abStop);
    void RunResult(TOPIC_INFO_RESULT_SCRIPT aeScript, bool abMenuWaiting);
    void RunStartSceneOnEndResult();
    void SetCurrentResponse(DialogueResponse * apDialogueResponse);
    short GetDialogueResponseIndex(DialogueResponse * apDialogueResponse) const;
    DialogueResponse * GetDialogueResponseByIndex(short aiIndex) const;
    bool QOnLastResponse() const;
    bool QSpeakingFirstResponse() const;
    void InsertResponse(DialogueResponse * apResponse);
    void SetCanSkip();
    bool QCanSkip() const;
    void SetSubtitleShown(bool abShow);
    bool QSubtitleShown() const;
    void LogDialogueItem();
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadGameBuffer *);
private:
    BSTArray<DialogueResponse *, BSTArrayHeapAllocator> lResponses;  // 0x0
    TESTopicInfo * pInfo;  // 0x18
    TESTopic * pTopic;  // 0x20
    TESQuest * pQuest;  // 0x28
    TESObjectREFR * pSpeaker;  // 0x30
    unsigned int CurrentResponse;  // 0x38
    bool bEndResponse;  // 0x3c
    bool bCanSkip;  // 0x3d
    bool bSubtitle;  // 0x3e
};
