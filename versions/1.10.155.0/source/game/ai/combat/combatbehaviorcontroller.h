#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorthread.h"

class AIProcess;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorResource;
class CombatBehaviorTreeNode;
class CombatBlackboard;
class CombatController;
class CombatDebugText;
class CombatGroup;
class CombatInventory;
class CombatState;
class TESCombatStyle;
template <class T> class BSScrapArray;
template <class T> class NiPointer;

class CombatBehaviorController {
public:
    CombatBehaviorController(CombatController *apCombatController);
    ~CombatBehaviorController();

    // The thread that is being updated.
    static CombatBehaviorThread *QCurrentThread() { return pCurrentThread; }
    static CombatBehaviorThread *SetCurrentThread(CombatBehaviorThread *apThread) {
        CombatBehaviorThread *pPreviousThread = pCurrentThread;
        pCurrentThread = apThread;
        return pPreviousThread;
    }

    CombatController *QCombatController() const { return pCombatController; }
    void SetCombatController(CombatController *apCombatController);

    // The object of a class that a behavior works with: a context that it is in, or something of the actor.
    template <class T> static T *GetClass() { return T::GetClass(QCurrentThread()); }

    void Start(const CombatBehaviorTreeNode *apNode);
    void Update();
    void UpdateThread(CombatBehaviorThread *apThread);
    void Abort();
    void AbortThreads(const CombatBehaviorTreeNode *apNode);
    CombatBehaviorThread *QDefaultThread() const;
    void AddThread(CombatBehaviorThread *apThread);
    void AddThreads(const BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> &arThreadArray);
    void QueueThread(CombatBehaviorThread *apThread);
    void RemoveThread(CombatBehaviorThread *apThread);
    unsigned int GetThreadPosition(const CombatBehaviorThread *apThread) const;
    CombatBehaviorThread *GetThread(unsigned int auiThreadID) const;
    unsigned int GetNextThreadID() { return uiNextThreadID++; }
    bool GetResource(const BSFixedString &arResourceID, NiPointer<CombatBehaviorResource> &arspResource);
    unsigned int GetResourcePriority(const BSFixedString &arResourceID) const;
    void AddResource(CombatBehaviorResource *apResource);
    void RemoveResource(CombatBehaviorResource *apResource);
    bool QUpdating() const { return pCurrentThread != 0; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void DisplaySimpleDebugText(const CombatDebugText &arDebugText) const;
    void DisplayDebugText(CombatDebugText &arDebugText) const;
protected:
    void FindThreads(CombatBehaviorThread *apThread, const CombatBehaviorTreeNode *apNode,
                     BSScrapArray<CombatBehaviorThread *> &arThreadArray) const;
    static CombatState *GetCurrentCombatState();
    static CombatInventory *GetCurrentCombatInventory();
    static CombatGroup *GetCurrentCombatGroup();
    static TESCombatStyle *GetCurrentCombatStyle();
    static CombatController *GetCurrentCombatController();
    static CombatBlackboard *GetCurrentCombatBlackboard();
    static Actor *GetCurrentAttacker();
    static AIProcess *GetCurrentAttackerProcess();
    
    static __declspec(thread) CombatBehaviorThread *pCurrentThread;
    BSTHashMap<BSFixedString, CombatBehaviorResource *, BSTDefaultScatterTable> ResourceMap;
    BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ThreadArray;
    BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> CurrentThreadStack;
    CombatBehaviorThread *pDefaultThread;
    CombatController *pCombatController;
    unsigned int uiNextThreadID;
};

template <>
inline CombatController *CombatBehaviorController::GetClass<CombatController>() {
    return GetCurrentCombatController();
}

template <>
inline CombatState *CombatBehaviorController::GetClass<CombatState>() {
    return GetCurrentCombatState();
}

template <>
inline CombatInventory *CombatBehaviorController::GetClass<CombatInventory>() {
    return GetCurrentCombatInventory();
}

template <>
inline CombatGroup *CombatBehaviorController::GetClass<CombatGroup>() {
    return GetCurrentCombatGroup();
}

template <>
inline CombatBlackboard *CombatBehaviorController::GetClass<CombatBlackboard>() {
    return GetCurrentCombatBlackboard();
}

template <>
inline Actor *CombatBehaviorController::GetClass<Actor>() {
    return GetCurrentAttacker();
}

template <>
inline AIProcess *CombatBehaviorController::GetClass<AIProcess>() {
    return GetCurrentAttackerProcess();
}

template <>
inline CombatBehaviorThread *CombatBehaviorController::GetClass<CombatBehaviorThread>() {
    return QCurrentThread();
}
