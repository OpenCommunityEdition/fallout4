#pragma once
#include "bsmain/bspointerhandle.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorTreeNode;
class CombatBlackboard;
class CombatDebugText;
class CombatGroup;
class CombatInventory;
class CombatState;

// What a behavior can reach through the current thread.
class CombatBehaviorAccessors {
public:
    static CombatBehaviorThread *GetThread() { return CombatBehaviorController::QCurrentThread(); }
    static const CombatBehaviorTreeNode *GetNode() { return GetThread()->QCurrentNode(); }
    static CombatBehaviorController *GetBehaviorController() { return GetThread()->QController(); }

    static CombatController *GetCombatController() { return GetBehaviorController()->QCombatController(); }
    static CombatGroup *GetCombatGroup() { return GetCombatController()->GetCombatGroup(); }
    static CombatState *GetCombatState() { return GetCombatController()->GetCombatState(); }
    static CombatInventory *GetCombatInventory() { return GetCombatController()->QCombatInventory(); }
    static CombatBlackboard *GetCombatBlackboard() { return GetCombatController()->QCombatBlackboard(); }
    static CombatHandlePtrProxy<Actor> GetAttacker() { return GetCombatController()->GetAttacker(); }
    static CombatHandlePtrProxy<Actor> GetTarget() { return GetCombatController()->GetTarget(); }
    static BSPointerHandle<Actor> GetAttackerHandle() { return GetCombatController()->QAttackerHandle(); }
    static BSPointerHandle<Actor> GetTargetHandle() { return GetCombatController()->QTargetHandle(); }

    static void Finish() { GetThread()->Ascend(); }
    static void Finish(bool abFailed) {
        CombatBehaviorThread *pThread = GetThread();
        pThread->SetFailed(abFailed);
        pThread->Ascend();
    }

    static void Descend(unsigned int auiIndex) { GetThread()->Descend(auiIndex); }
    static void Restart() { GetThread()->Restart(); }
    static bool GetSucceeded() { return GetThread()->QSucceeded(); }
    static bool GetFailed() { return GetThread()->QFailed(); }
    static bool GetAborted() { return GetThread()->QAborted(); }
    static void SetFailed(bool abFailed) { GetThread()->SetFailed(abFailed); }
    static void Fail() {
        CombatBehaviorThread *pThread = GetThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatBehavior : protected CombatBehaviorAccessors {
public:
    void Enter() {}
    void Exit() {}
    void Update() { Finish(); }
    void Abort() { Finish(); }

    void SaveGame(BGSSaveFormBuffer *) const {}
    void LoadGame(BGSLoadFormBuffer *) {}
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
    void DisplayDebugTextHeader(const CombatDebugText &arDebugText) const;

protected:
    bool CheckTargetChanged();
    CombatBehaviorThread *CreateChildThread(unsigned int auiChildIndex, bool abAddThread) const;
    void StartChildThread(CombatBehaviorThread *apThread, unsigned int auiChildIndex, bool abAddThread) const;
};

// A behavior with any number of children.
class CombatBehaviorNode : public CombatBehavior {
public:
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

// One with a single child.
class CombatBehaviorBranch : public CombatBehavior {
public:
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

// One without children.
class CombatBehaviorAction : public CombatBehavior {
public:
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

// Two behaviors at the same time: the second goes on while the first has not finished.
template <class T, class U>
class CombatBehaviorComposite : public T, public U {
public:
    CombatBehaviorComposite() {}
    template <class Arg> CombatBehaviorComposite(const Arg &arArg) : T(arArg) {}

    void Enter();
    void Update();
    void Abort();
    void Exit();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
};

#include "game/ai/combat/combatbehavior.inl"
