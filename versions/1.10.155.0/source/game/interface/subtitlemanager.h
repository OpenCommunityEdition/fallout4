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
    HUDSubtitleDisplayData(const char * apSpeakerName, const BSFixedStringCS & arSubtitleText);
    bool operator==(const HUDSubtitleDisplayData & arRHS) const;
    BSFixedStringCS SpeakerName;  // 0x0
    BSFixedStringCS SubtitleText;  // 0x8
};

class HUDSubtitleDisplayEvent : public BSTValueEvent<HUDSubtitleDisplayData> {
public:
    HUDSubtitleDisplayEvent(const HUDSubtitleDisplayData & arValue);
    HUDSubtitleDisplayEvent(BSTValueEventFlag arValue);
};

struct SubtitleInfo {
    SubtitleInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahSpeaker, const BSFixedStringCS & arSubtitleText, TESTopicInfo * apTopicInfo, SUBTITLE_PRIORITY aePriority, float afDistFromPlayer);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;  // 0x0
    BSFixedStringCS strSubtitleText;  // 0x8
    TESTopicInfo * pTopicInfo;  // 0x10
    SUBTITLE_PRIORITY ePriority;  // 0x18
    float fDistFromPlayer;  // 0x1c
};

class SubtitleManager : public BSTSingletonSDM<SubtitleManager, BSTSingletonSDMOpStaticBuffer> {
public:
    SubtitleManager();
    void ShowSubtitle(TESObjectREFR * apSpeaker, const BSFixedStringCS & arSubtitleText, TESTopicInfo * apTopicInfo, bool aSpokenToPlayer);
    void HideSubtitle(TESObjectREFR * apSpeaker);
    void KillSubtitles();
    void UpdateSubtitles();
    bool GetGeneralSubtitlesEnabled() const;
    bool GetDialogueSubtitlesEnabled() const;
    void SetGeneralSubtitlesEnabled(bool abFlag);
    void SetDialogueSubtitlesEnabled(bool abFlag);
    int operator()(const SubtitleInfo & arInfo1, const SubtitleInfo & arInfo2) const;
    BSContainer::ForEachResult operator()(SubtitleInfo &) const;
protected:
    bool DisplayNextSubtitle();
    void ApplyDistanceCheck();
    BSTArray<SubtitleInfo, BSTArrayHeapAllocator> SubtitlePriorityArray;  // 0x8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentSpeaker;  // 0x20
    BSTValueEventSource<HUDSubtitleDisplayEvent> SubtitleDisplayData;  // 0x28
};
