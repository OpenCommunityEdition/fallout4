#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/tescondition.h"
#include "shared/pathfinding/pathing/teleportpath.h"

class BGSKeyword;
class BSActorPathingMessageQueue;
class BSTArrayHeapAllocator;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESQuest;
struct ConditionCheckParams;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSStreamer { class ScrapStreamer; }

struct QUEST_TARGET_FILEDATA {
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    unsigned int uiKeywordID;  // 0x0
    unsigned int uiTargetAlias;  // 0x4
    unsigned char cFlags;  // 0x8
};

class TESQuestTarget {
public:
    struct REF_DATA {
        REF_DATA();
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetReference(bool abAllowPickUpActor) const;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef() const;
        TeleportPath _TeleportPath;  // 0x0
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;  // 0x50
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;  // 0x58
        bool ForceRebuildQueued;  // 0x60
    };
    TESQuestTarget();
    ~TESQuestTarget();
    void Load(TESFile * apFile);
    void InitItem(TESForm * apOwner);
    TESCondition * GetConditions();
    void SetConditions(TESCondition * apCond);
    BGSKeyword * QKeyword() const;
    void SetKeyword(BGSKeyword *);
    bool GetIgnoreLocks() const;
    void SetIgnoreLocks(bool);
    bool QHostile() const;
    void SetHostile(bool);
    bool QStraightLinePath() const;
    void SetStraightLinePath(bool);
    bool IsEmpty() const;
    const TESQuestTarget::REF_DATA * GetRefData(unsigned int auiIndex) const;
    void UpdateTargetArray(const TESQuest & arQuest, ConditionCheckParams * apCheckParams, bool abForceRepath);
    void UpdateTargetRef(TESObjectREFR * apUpdateRef);
protected:
    unsigned char cFlags;  // 0x0
    TESCondition objConditions;  // 0x8
    unsigned int uiTargetAlias;  // 0x10
    BGSKeyword * pKeyword;  // 0x18
    BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator> TargetA;  // 0x20
};
