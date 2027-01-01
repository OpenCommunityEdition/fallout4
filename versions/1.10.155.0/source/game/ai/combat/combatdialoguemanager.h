#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bstsingleton.h"

class Actor;
class CombatBlackboard;
class CombatController;
class CombatDialogueManager;
class TESObjectREFR;
class TESTopicInfo;
struct CombatDialogueTopicData;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

class CombatDialogueManager : public BSTSingletonSDM<CombatDialogueManager, BSTSingletonSDMOpStaticBuffer> {
public:
    bool StartDialogue(Actor * apSpeaker, TESObjectREFR * apTarget, int aiDialogueType, int aiDialogueTopic, TESTopicInfo * abInterrupt, float afOverrideTimer) const;
    bool StartDialogue(Actor * apSpeaker, TESObjectREFR * apTarget, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const;
    bool StartDialogue(CombatController * apCombatController, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const;
    TESTopicInfo * FindDialogue(Actor * apSpeaker, TESObjectREFR * apTarget, int aiDialogueType, int aiDialogueTopic, bool abInterrupt, float afOverrideTimer) const;
protected:
    bool CheckDialogueTimer(CombatController * apCombatController, const CombatDialogueTopicData * apTopicData, float afOverrideTimer) const;
public:
    bool CheckDialogueTimer(CombatController * apCombatController, int aiDialogueType, int aiDialogueTopic, float afOverrideTimer) const;
protected:
    void SetDialogueTimer(CombatController * apCombatBlackboard, const CombatDialogueTopicData * aiDialogueType, bool aiDialogueTopic, float afTime) const;
public:
    void SetDialogueTimer(CombatBlackboard * apCombatBlackboard, int aiDialogueType, int aiDialogueTopic, float afTime) const;
    void SetDialogueTimer(CombatController * apCombatController, int aiDialogueType, int aiDialogueTopic, bool abResult, float afTime) const;
protected:
    bool CheckCanSpeak(Actor * apSpeaker, bool abInterrupt) const;
    bool StartPlayerDialogue(TESObjectREFR * apTarget, int aiDialogueTopic, TESTopicInfo * apTopicInfo) const;
    const CombatDialogueTopicData * GetTopicData(int aiDialogueType, int aiDialogueTopic) const;
    BSReadWriteLock Lock;  // 0x4
};
