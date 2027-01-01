#pragma once

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorController;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;
class CombatBlackboard;
class CombatController;
class CombatDebugText;
class CombatGroup;
class CombatInventory;
class CombatState;
template <class T, class U> class BSPointerHandle;
template <class T> class CombatHandlePtrProxy;
template <int T, int U> class BSUntypedPointerHandle;

class CombatBehaviorAccessors {
public:
    static CombatBehaviorThread * GetThread();
    static const CombatBehaviorTreeNode * GetNode();
    static CombatBehaviorController * GetBehaviorController();
    static CombatController * GetCombatController();
    static CombatGroup * GetCombatGroup();
    static CombatState * GetCombatState();
    static CombatInventory * GetCombatInventory();
    static CombatBlackboard * GetCombatBlackboard();
    static CombatHandlePtrProxy<Actor> GetAttacker();
    static CombatHandlePtrProxy<Actor> GetTarget();
    static BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetAttackerHandle();
    static BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetHandle();
    static void Finish(bool abFailed);
    static void Finish();
    static void Descend(unsigned int auiIndex);
    static void Restart();
    static bool GetSucceeded();
    static bool GetFailed();
    static bool GetAborted();
    static void SetFailed(bool abFailed);
    static void Fail();
};

class CombatBehavior : protected CombatBehaviorAccessors {
public:
    void Enter();
    void Exit();
    void Update();
    void Abort();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    void DisplayDebugTextHeader(const CombatDebugText & arDebugText) const;
protected:
    bool CheckTargetChanged();
    CombatBehaviorThread * CreateChildThread(unsigned int auiChildIndex, bool abAddThread) const;
    void StartChildThread(CombatBehaviorThread * apThread, unsigned int auiChildIndex, bool abAddThread) const;
};

class CombatBehaviorNode : public CombatBehavior {
public:
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

class CombatBehaviorBranch : public CombatBehavior {
public:
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

class CombatBehaviorAction : public CombatBehavior {
public:
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

template <class T, class U>
class CombatBehaviorComposite : public T, public U {
    // TODO CombatBehaviorComposite: its parameters differ between instantiations
public:
    void Enter();
    void Update();
    void Abort();
    void Exit();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
};
