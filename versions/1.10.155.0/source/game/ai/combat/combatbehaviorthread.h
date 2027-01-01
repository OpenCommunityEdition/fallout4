#pragma once
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatdefs.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorController;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;
class CombatDebugText;
template <class T, class U> struct BSTTuple;

class CombatBehaviorThread {
public:
    enum STATUS {
        NORMAL,
        FAILED,
        ABORTED,
        STATUS_COUNT,
    };
    enum STATE {
        ASCENDING,
        UPDATING,
        DESCENDING,
        RESTARTING,
    };
    enum FLAGS {
        PAUSED = 1,
        SUSPENDED,
        CONTEXT_UPDATED = 4,
        CONTEXT_ABORTED = 8,
    };
    class ObjectPtr {
    public:
        ObjectPtr(CombatBehaviorThread * apThread, unsigned int auiStackIndex);
        ObjectPtr();
        const CombatBehaviorTreeNode * GetBehaviorTreeNode() const;
        CombatBehaviorThread * QThread() const;
    protected:
        CombatBehaviorThread * pThread;  // 0x0
        unsigned int uiStackIndex;  // 0x8
    };
    CombatBehaviorThread(CombatBehaviorController * apController, CombatBehaviorThread * apParentThread);
    ~CombatBehaviorThread();
    CombatBehaviorStack * QStack();
    const CombatBehaviorStack * QStack() const;
    const CombatBehaviorThread::ObjectPtr & QContext() const;
    void SetContext(const CombatBehaviorThread::ObjectPtr & arContextPtr);
    bool StartUpdate();
    bool Update();
    void Ascend(const CombatBehaviorTreeNode * apNode);
    void Ascend();
    void Descend(const CombatBehaviorTreeNode * auiIndex);
    void Descend(unsigned int auiIndex);
    void Restart();
    void SetPreviousNode(const CombatBehaviorTreeNode * apNode);
    CombatBehaviorController * QController() const;
    CombatBehaviorThread * QParentThread() const;
    const CombatBehaviorTreeNode * QCurrentNode() const;
    const CombatBehaviorTreeNode * QPreviousNode() const;
private:
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
public:
    void SetStatus(CombatBehaviorThread::STATUS aeStatus);
    CombatBehaviorThread::STATUS QStatus() const;
    bool QCompleted() const;
    bool QPaused() const;
    bool QSuspended() const;
    bool QActive() const;
    bool QSucceeded() const;
    bool QFailed() const;
    bool QAborted() const;
    bool QContextAborted() const;
    bool QUpdating() const;
    bool GetInitialUpdate() const;
    bool GetAscendingUpdate() const;
    bool CheckParent(const CombatBehaviorThread * apThread) const;
    bool CheckRelated(const CombatBehaviorThread * apThread) const;
    unsigned int QThreadID() const;
    void Pause();
    void Resume();
    void Abort();
    void Suspend();
    void Unsuspend();
    void SetFailed(bool abFailed);
    void ClearAborted();
    void AddChildThread(CombatBehaviorThread * apChildThread);
    void RemoveChildThread(CombatBehaviorThread * apChildThread);
    unsigned int GetChildThreadIndex(const CombatBehaviorThread * apChildThread) const;
    unsigned int GetChildIndex() const;
    unsigned int QStackPosition() const;
    const CombatBehaviorTreeNode * QStackNode(unsigned int auiIndex) const;
    unsigned int QStackOffset(unsigned int auiIndex) const;
    unsigned int QChildThreadCount() const;
    CombatBehaviorThread * QChildThread(unsigned int auiIndex) const;
    bool ContainsNode(const CombatBehaviorTreeNode * apNode) const;
    static void Save(BGSSaveFormBuffer * apSaveGameBuffer, CombatBehaviorThread * apThread);
    static void Load(BGSLoadFormBuffer * apLoadGameBuffer, CombatBehaviorThread * apThread);
    void DisplaySimpleDebugText(const CombatDebugText & arDebugText) const;
    void DisplayDebugText(CombatDebugText & arDebugText) const;
    CombatBehaviorThread::ObjectPtr QCurrentObject();
protected:
    void PushStackFrame();
    void PopStackFrame();
    void SetAborted();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    CombatBehaviorStack Stack;  // 0x0
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode *, unsigned int>, 16> StackFrameArray;  // 0x10
    unsigned int uiStackPosition;  // 0x120
    CombatBehaviorThread::ObjectPtr ContextPtr;  // 0x128
    const CombatBehaviorTreeNode * pCurrentNode;  // 0x138
    const CombatBehaviorTreeNode * pPreviousNode;  // 0x140
    CombatBehaviorThread::STATUS eStatus;  // 0x148
    CombatBehaviorThread::STATE eState;  // 0x14c
    CombatFlagsT<int> Flags;  // 0x150
    unsigned int uiThreadID;  // 0x154
    CombatBehaviorController * pController;  // 0x158
    CombatBehaviorThread * pParentThread;  // 0x160
    BSTSmallArray<CombatBehaviorThread *, 4> ChildThreadArray;  // 0x168
};
