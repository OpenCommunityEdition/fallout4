#pragma once
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"

class AIProcess;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;
class CombatBlackboard;
class CombatController;
class CombatDebugText;
class CombatGroup;
class CombatInventory;
class CombatState;
class TESCombatStyle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class NiPointer;

class CombatBehaviorController {
public:
    CombatBehaviorController(CombatController * apCombatController);
    ~CombatBehaviorController();
    static CombatBehaviorThread * QCurrentThread();
    static CombatBehaviorThread * SetCurrentThread(CombatBehaviorThread * apThread);
    CombatController * QCombatController() const;
    void SetCombatController(CombatController *);
    void Start(const CombatBehaviorTreeNode * apNode);
    void Update();
    void UpdateThread(CombatBehaviorThread * apThread);
    void Abort();
    void AbortThreads(const CombatBehaviorTreeNode * apNode);
    CombatBehaviorThread * QDefaultThread() const;
    void AddThread(CombatBehaviorThread * apThread);
    void AddThreads(const BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> & arThreadArray);
    void QueueThread(CombatBehaviorThread * apThread);
    void RemoveThread(CombatBehaviorThread * apThread);
    unsigned int GetThreadPosition(const CombatBehaviorThread * apThread) const;
    CombatBehaviorThread * GetThread(unsigned int auiThreadID) const;
    unsigned int GetNextThreadID();
    bool GetResource(const BSFixedString & arResourceID, NiPointer<CombatBehaviorResource> & arspResource);
    unsigned int GetResourcePriority(const BSFixedString & arResourceID) const;
    void AddResource(CombatBehaviorResource * apResource);
    void RemoveResource(CombatBehaviorResource * apResource);
    bool QUpdating() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplaySimpleDebugText(const CombatDebugText & arDebugText) const;
    void DisplayDebugText(CombatDebugText & arDebugText) const;
protected:
    void FindThreads(CombatBehaviorThread * apThread, const CombatBehaviorTreeNode * apNode, BSScrapArray<CombatBehaviorThread *> & arThreadArray) const;
    static CombatState * GetCurrentCombatState();
    static CombatInventory * GetCurrentCombatInventory();
    static CombatGroup * GetCurrentCombatGroup();
    static TESCombatStyle * GetCurrentCombatStyle();
    static CombatController * GetCurrentCombatController();
    static CombatBlackboard * GetCurrentCombatBlackboard();
    static Actor * GetCurrentAttacker();
    static AIProcess * GetCurrentAttackerProcess();
    static CombatBehaviorThread * pCurrentThread;
    BSTHashMap<BSFixedString, CombatBehaviorResource *, BSTDefaultScatterTable> ResourceMap;  // 0x0
    BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ThreadArray;  // 0x30
    BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> CurrentThreadStack;  // 0x48
    CombatBehaviorThread * pDefaultThread;  // 0x60
    CombatController * pCombatController;  // 0x68
    unsigned int uiNextThreadID;  // 0x70
};
