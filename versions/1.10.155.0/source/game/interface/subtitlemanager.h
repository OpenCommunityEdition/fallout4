#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "shared/sharedenums.h"

class BSFixedStringCS;
class BSTArrayHeapAllocator;
class HUDSubtitleDisplayEvent;
class SubtitleManager;
class TESObjectREFR;
class TESTopicInfo;
struct HUDSubtitleDisplayData;
struct SubtitleInfo;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

struct HUDSubtitleDisplayData {
    HUDSubtitleDisplayData(const char *apSpeakerName, const BSFixedStringCS &arSubtitleText)
        : SpeakerName(apSpeakerName), SubtitleText(arSubtitleText) {}

    bool operator==(const HUDSubtitleDisplayData &arRHS) const {
        return SpeakerName == arRHS.SpeakerName && SubtitleText == arRHS.SubtitleText;
    }

    BSFixedStringCS SpeakerName;
    BSFixedStringCS SubtitleText;
};

class HUDSubtitleDisplayEvent : public BSTValueEvent<HUDSubtitleDisplayData> {
public:
    HUDSubtitleDisplayEvent(const HUDSubtitleDisplayData &arValue) : BSTValueEvent(arValue) {}
    HUDSubtitleDisplayEvent(BSTValueEventFlag) {}
};

struct SubtitleInfo {
    SubtitleInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahSpeaker, const BSFixedStringCS &arSubtitleText,
                 TESTopicInfo *apTopicInfo, SUBTITLE_PRIORITY aePriority, float afDistFromPlayer)
        : hSpeaker(ahSpeaker), strSubtitleText(arSubtitleText), pTopicInfo(apTopicInfo), ePriority(aePriority), fDistFromPlayer(afDistFromPlayer) {}

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;
    BSFixedStringCS strSubtitleText;
    TESTopicInfo *pTopicInfo;
    SUBTITLE_PRIORITY ePriority;
    float fDistFromPlayer;
};

class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
public:
    SubtitleManager() : hCurrentSpeaker(BSUntypedPointerHandle<21, 5>::hNull) {}
    void ShowSubtitle(TESObjectREFR *apSpeaker, const BSFixedStringCS &arSubtitleText, TESTopicInfo *apTopicInfo, bool aSpokenToPlayer);
    void HideSubtitle(TESObjectREFR *apSpeaker);
    void KillSubtitles();
    void UpdateSubtitles();
    bool GetGeneralSubtitlesEnabled() const;
    bool GetDialogueSubtitlesEnabled() const;
    void SetGeneralSubtitlesEnabled(bool abFlag);
    void SetDialogueSubtitlesEnabled(bool abFlag);
    int operator()(const SubtitleInfo &arInfo1, const SubtitleInfo &arInfo2) const;
    BSContainer::ForEachResult operator()(SubtitleInfo &) const;
protected:
    bool DisplayNextSubtitle();
    void ApplyDistanceCheck();
    BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitlePriorityArray;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentSpeaker;
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;
};
