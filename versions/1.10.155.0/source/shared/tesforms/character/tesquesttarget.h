#pragma once
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathmanager.h"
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
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    unsigned int uiKeywordID;
    unsigned int uiTargetAlias;
    unsigned char cFlags;
};

class TESQuestTarget {
public:
    struct REF_DATA {
        REF_DATA() : hReference(BSUntypedPointerHandle<21, 5>::hNull) { ForceRebuildQueued = false; }
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetReference(bool abAllowPickUpActor) const;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTrackingRef() const;
        TeleportPath _TeleportPath;
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hReference;
        BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathMessageQueue;
        bool ForceRebuildQueued;
    };
    TESQuestTarget();
    ~TESQuestTarget();
    void Load(TESFile *apFile);
    void InitItem(TESForm *apOwner);
    TESCondition *GetConditions() { return &objConditions; }
    void SetConditions(TESCondition *apCond);
    BGSKeyword *QKeyword() const;
    void SetKeyword(BGSKeyword *);
    bool GetIgnoreLocks() const { return (cFlags & 0x1) > 0; }
    void SetIgnoreLocks(bool);
    bool QHostile() const { return (cFlags & 0x2) > 0; }
    void SetHostile(bool);
    bool QStraightLinePath() const { return (cFlags & 0x4) > 0; }
    void SetStraightLinePath(bool);
    bool IsEmpty() const { return TargetA.QSize() == 0; }
    const TESQuestTarget::REF_DATA *GetRefData(unsigned int auiIndex) const {
        return auiIndex < TargetA.QSize() ? TargetA[auiIndex] : 0;
    }
    void UpdateTargetArray(const TESQuest &arQuest, ConditionCheckParams *apCheckParams, bool abForceRepath);
    void UpdateTargetRef(TESObjectREFR *apUpdateRef);

    template <class Functor>
    void ForEachTargetData(const Functor &arFunc) const { TargetA.ForEach(arFunc); }
protected:
    unsigned char cFlags;
    TESCondition objConditions;
    unsigned int uiTargetAlias;
    BGSKeyword *pKeyword;
    BSTArray<TESQuestTarget::REF_DATA *, BSTArrayHeapAllocator> TargetA;
};
