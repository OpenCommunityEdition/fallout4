#pragma once
#include "bscore/bsassert.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatdefs.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\game\\ai\\combat\\combatbehaviorthread.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorController;
class CombatBehaviorTreeNode;
class CombatDebugText;

// One line of execution through a behavior tree.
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

    // The object of a node that the thread is in.
    class ObjectPtr {
    public:
        ObjectPtr() : pThread(0), uiStackIndex(0) {}
        ObjectPtr(CombatBehaviorThread *apThread, unsigned int auiStackIndex) : pThread(apThread), uiStackIndex(auiStackIndex) {}

        template <class T> T *GetObjectA() const { return pThread->QStack()->GetObjectA<T>(pThread->QStackOffset(uiStackIndex)); }
        const CombatBehaviorTreeNode *GetBehaviorTreeNode() const { return pThread->QStackNode(uiStackIndex); }
        CombatBehaviorThread *QThread() const { return pThread; }

    protected:
        CombatBehaviorThread *pThread;
        unsigned int uiStackIndex;
    };

    CombatBehaviorThread(CombatBehaviorController *apController, CombatBehaviorThread *apParentThread);
    ~CombatBehaviorThread();

    const CombatBehaviorStack *QStack() const { return &Stack; }
    CombatBehaviorStack *QStack() { return &Stack; }

    const ObjectPtr &QContext() const { return ContextPtr; }
    void SetContext(const ObjectPtr &arContextPtr) { ContextPtr = arContextPtr; }

    bool StartUpdate();
    bool Update();
    void Ascend();
    void Ascend(const CombatBehaviorTreeNode *apNode);
    void Descend(unsigned int auiIndex);
    void Descend(const CombatBehaviorTreeNode *apNode);
    void Restart();
    void SetPreviousNode(const CombatBehaviorTreeNode *apNode) { pPreviousNode = apNode; }

    CombatBehaviorController *QController() const { return pController; }
    CombatBehaviorThread *QParentThread() const { return pParentThread; }
    const CombatBehaviorTreeNode *QCurrentNode() const { return pCurrentNode; }
    const CombatBehaviorTreeNode *QPreviousNode() const { return pPreviousNode; }

private:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

public:
    void SetStatus(STATUS aeStatus) { eStatus = aeStatus; }
    STATUS QStatus() const { return eStatus; }

    bool QCompleted() const { return pCurrentNode == 0; }
    bool QPaused() const { return QFlag(PAUSED); }
    bool QSuspended() const { return QFlag(SUSPENDED); }
    bool QActive() const { return !QFlag(PAUSED | SUSPENDED); }
    bool QSucceeded() const { return eStatus == NORMAL; }
    bool QFailed() const { return eStatus == FAILED; }
    bool QAborted() const { return eStatus == ABORTED; }
    bool QContextAborted() const { return QAborted() && QFlag(CONTEXT_ABORTED); }
    bool QUpdating() const { return eState == UPDATING; }
    bool GetInitialUpdate() const;
    bool GetAscendingUpdate() const;
    bool CheckParent(const CombatBehaviorThread *apThread) const;
    bool CheckRelated(const CombatBehaviorThread *apThread) const;
    unsigned int QThreadID() const { return uiThreadID; }

    void Pause() {
        BSASSERT(91, !QFlag(PAUSED), "Already paused");
        SetFlag(PAUSED, true);
    }
    void Resume();
    void Abort();
    void Suspend();
    void Unsuspend();
    void SetFailed(bool abFailed);
    void ClearAborted() {
        eStatus = NORMAL;
        SetFlag(CONTEXT_ABORTED, false);
    }

    void AddChildThread(CombatBehaviorThread *apChildThread) { ChildThreadArray.Add(apChildThread); }

    void RemoveChildThread(CombatBehaviorThread *apChildThread) {
        unsigned int uiindex = GetChildThreadIndex(apChildThread);
        if (uiindex != 0xffffffff)
            ChildThreadArray.Remove(uiindex);
    }

    unsigned int GetChildThreadIndex(const CombatBehaviorThread *apChildThread) const { return Find(ChildThreadArray, apChildThread); }
    unsigned int GetChildIndex() const { return pParentThread ? pParentThread->GetChildThreadIndex(this) : 0xffffffff; }

    unsigned int QStackPosition() const { return uiStackPosition; }
    const CombatBehaviorTreeNode *QStackNode(unsigned int auiIndex) const { return StackFrameArray[auiIndex].First; }
    unsigned int QStackOffset(unsigned int auiIndex) const { return StackFrameArray[auiIndex].Second; }

    unsigned int QChildThreadCount() const { return ChildThreadArray.QSize(); }
    CombatBehaviorThread *QChildThread(unsigned int auiIndex) const { return ChildThreadArray[auiIndex]; }

    bool ContainsNode(const CombatBehaviorTreeNode *apNode) const;
    static void Save(BGSSaveFormBuffer *apSaveGameBuffer, CombatBehaviorThread *apThread);
    static void Load(BGSLoadFormBuffer *apLoadGameBuffer, CombatBehaviorThread *apThread);
    void DisplaySimpleDebugText(const CombatDebugText &arDebugText) const;
    void DisplayDebugText(CombatDebugText &arDebugText) const;

    ObjectPtr QCurrentObject() { return ObjectPtr(this, StackFrameArray.QSize() - 1); }

protected:
    void PushStackFrame();
    void PopStackFrame();
    void SetAborted();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode *, unsigned int>, 16> StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode *pCurrentNode;
    const CombatBehaviorTreeNode *pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned int uiThreadID;
    CombatBehaviorController *pController;
    CombatBehaviorThread *pParentThread;
    BSTSmallArray<CombatBehaviorThread *, 4> ChildThreadArray;
};
