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
    DialogueItem(TESQuest *apQuest, TESTopic *apTopic, TESTopicInfo *apInfo, TESObjectREFR *apSpeaker);
    DialogueItem();
    ~DialogueItem();
    const DialogueItem &operator=(DialogueItem && aRhs);
    bool FirstResponse();
    bool NextResponse();
    bool HasNextResponse() const;
    DialogueResponse *GetCurrentResponse() const;
    TESObjectREFR *GetSpeaker() const;
    TESTopicInfo *GetInfo() const { return pInfo; }
    TESTopic *GetTopic() const { return pTopic; }
    TESQuest *GetQuest() const { return pQuest; }
    bool QEndResponse() const { return bEndResponse; }
    void SetEndResponse(bool abStop) { bEndResponse = abStop; }
    void RunResult(TOPIC_INFO_RESULT_SCRIPT aeScript, bool abMenuWaiting);
    void RunStartSceneOnEndResult();
    void SetCurrentResponse(DialogueResponse *apDialogueResponse);
    short GetDialogueResponseIndex(DialogueResponse *apDialogueResponse) const;
    DialogueResponse *GetDialogueResponseByIndex(short aiIndex) const;
    bool QOnLastResponse() const;
    bool QSpeakingFirstResponse() const;
    void InsertResponse(DialogueResponse *apResponse) { lResponses.Insert(0, apResponse); }
    void SetCanSkip() { bCanSkip = true; }
    bool QCanSkip() const { return bCanSkip; }
    void SetSubtitleShown(bool abShow) { bSubtitle = abShow; }
    bool QSubtitleShown() const { return bSubtitle; }
    void LogDialogueItem();
    void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
    void InitLoadGame(BGSLoadGameBuffer *);
private:
    BSTArray<DialogueResponse *, BSTArrayHeapAllocator> lResponses;
    TESTopicInfo *pInfo;
    TESTopic *pTopic;
    TESQuest *pQuest;
    TESObjectREFR *pSpeaker;
    unsigned int CurrentResponse;
    bool bEndResponse;
    bool bCanSkip;
    bool bSubtitle;
};
