#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevent.h"
#include "shared/misc/xgamesetting.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatDebugText;

class CombatBehaviorSequence : public CombatBehaviorNode {
public:
    CombatBehaviorSequence() : uiCurrentChild(0) {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    unsigned int uiCurrentChild;
};

// Goes on to the child that T selects.
template <class T>
class CombatBehaviorChildSelector : public CombatBehaviorNode, private T {
public:
    void Enter();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

// Tries the next child when one fails.
template <class T>
class CombatBehaviorFallbackSelector : public CombatBehaviorNode, private T {
public:
    CombatBehaviorFallbackSelector() : uiCurrentChild(static_cast<unsigned int>(-1)) {}
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode *apNode);

protected:
    unsigned int uiCurrentChild;
};

// Only until some time has gone by.
template <class T>
class CombatBehaviorImmediateFallbackSelector : public CombatBehaviorFallbackSelector<T> {
public:
    CombatBehaviorImmediateFallbackSelector(float afTime = 0.0f) : Timer(afTime) {}
    void Update();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);

protected:
    AITimer Timer;
};

// Starts again when a child has succeeded.
template <class T>
class CombatBehaviorLoopFallbackSelector : public CombatBehaviorFallbackSelector<T> {
public:
    void Update();
};

// Looks again from time to time whether another child is the right one. The child runs in a thread of its own.
template <class T>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, private T {
protected:
    CombatBehaviorDynamicSelector(CombatBehaviorDynamicSelector<T> &);

public:
    CombatBehaviorDynamicSelector(float afInterval = 1.0f);
    ~CombatBehaviorDynamicSelector();
    void Enter();
    void Update();
    void Abort();
    static const CombatBehaviorTreeNode *GetSelectedNode();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
    static bool Validate(const CombatBehaviorTreeNode *apNode);

protected:
    CombatBehaviorThread *pChildThread;
    unsigned int uiCurrentChild;
    float fInterval;
    AITimer UpdateTimer;
};

class ChildSelectorBase {
public:
    void SaveGame(BGSSaveFormBuffer *) const {}
    void LoadGame(BGSLoadFormBuffer *) {}
    static bool Validate(const CombatBehaviorTreeNode *) { return true; }
    static bool ValidateChildren(const CombatBehaviorTreeNode *apNode, const BSFixedString &arChildType);
};

class NextChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *apNode, unsigned int auiCurrentChild) const;
};

class PriorityChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *apNode, unsigned int auiCurrentChild) const;
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

class RandomChanceChildSelector : public ChildSelectorBase {
public:
    RandomChanceChildSelector() : uiSelectedChildren(0) {}
    unsigned int SelectChild(const CombatBehaviorTreeNode *apNode, unsigned int auiCurrentChild);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode *apNode);
protected:
    unsigned int uiSelectedChildren;
};

class WeightedRandomChildSelector : public ChildSelectorBase {
public:
    WeightedRandomChildSelector() : uiSelectedChildren(0) {}
    unsigned int SelectChild(const CombatBehaviorTreeNode *apNode, unsigned int auiCurrentChild);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode *apNode);
protected:
    unsigned int uiSelectedChildren;
};

class ValueChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *apNode, unsigned int auiCurrentChild) const;
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

class ConditionalChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *apNode, unsigned int auiCurrentChild) const;
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

class IndexChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *, unsigned int) const;
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

class RandomChoiceChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *, unsigned int) const;
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

class CombatBehaviorLoop : public CombatBehaviorSequence {
public:
    void Update();
};

class CombatBehaviorParallel : public CombatBehaviorNode {
public:
    enum FLAGS {
        COMPLETE_ALL = 1,
        ABORTING = -2147483648,
    };
protected:
    CombatBehaviorParallel(CombatBehaviorParallel &aFlags);
public:
    CombatBehaviorParallel(CombatFlagsT<int> aFlags = 0) : Flags(aFlags) {}
    ~CombatBehaviorParallel();
    void Enter();
    void Update();
    void Abort();
private:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }
public:
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
protected:
    BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;
    CombatFlagsT<int> Flags;
};

class CombatBehaviorSpawnParallel : public CombatBehaviorParallel {
protected:
    CombatBehaviorSpawnParallel(CombatBehaviorSpawnParallel &);
public:
    CombatBehaviorSpawnParallel(unsigned int auiCount = 2, CombatFlagsT<int> aFlags = 0) : CombatBehaviorParallel(aFlags), uiCount(auiCount) {}
    void Enter();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
protected:
    unsigned int uiCount;
};

class CombatBehaviorDynamicConditionalNode : public CombatBehaviorBranch {
protected:
    CombatBehaviorDynamicConditionalNode(CombatBehaviorDynamicConditionalNode &afInterval);
public:
    CombatBehaviorDynamicConditionalNode(float afInterval = 0.0f);
    ~CombatBehaviorDynamicConditionalNode();
    void Enter();
    void Update();
    void Abort();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
    static bool Validate(const CombatBehaviorTreeNode *apNode);
protected:
    CombatBehaviorThread *pChildThread;
    AITimer UpdateTimer;
};

class CombatBehaviorRepeat : public CombatBehaviorBranch {
public:
    enum FLAGS {
        SUCCESS = 1,
        FAILURE,
    };
private:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int, bool);
protected:
    CombatBehaviorRepeat(CombatBehaviorRepeat &aeFlags);
public:
    CombatBehaviorRepeat(float afRepeatTime, FLAGS aeFlags) : Flags(aeFlags), fRepeatTime(afRepeatTime) {}
    CombatBehaviorRepeat(FLAGS aeFlags) : Flags(aeFlags), fRepeatTime(0.001f) {}
    CombatBehaviorRepeat(float afRepeatTime) : Flags(SUCCESS | FAILURE), fRepeatTime(afRepeatTime) {}
    CombatBehaviorRepeat() : Flags(SUCCESS | FAILURE), fRepeatTime(0.001f) {}
    void Enter() { Descend(0u); }
    void Update();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
protected:
    CombatFlagsT<int> Flags;
    float fRepeatTime;
    AITimer RepeatTimer;
};

// Registers a behavior of class T for an event for as long as it lives.
template <class T, class U>
class CombatBehaviorEventSink {
public:
    typedef void (T::*FunctionType)(U &);

    CombatBehaviorEventSink();
    ~CombatBehaviorEventSink();

    static void EvalBehaviorFunction(const CombatPtr &arObjectPtr, U &arEvent);
};

// Holds the thread until an event comes, then goes on to its child.
template <class T, class U>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch, public CombatBehaviorEventSink<T, const U> {
public:
    enum FLAGS {
        SUCCESS = 1,
        FAILURE,
        WAITING = 4,
    };

private:
    bool QFlag(int aFlags) const { return Flags.Check(aFlags); }
    bool QFlags(int aFlags) const { return Flags.CheckAll(aFlags); }
    void SetFlag(int aFlags, bool abValue) { Flags.Set(aFlags, abValue); }

protected:
    CombatBehaviorWaitForEventBase(CombatBehaviorWaitForEventBase<T, U> &);

public:
    CombatBehaviorWaitForEventBase(CombatFlagsT<int> aFlags = SUCCESS | FAILURE) : Flags(aFlags) {}
    void Enter();
    void Update();
    void ProcessEvent(const U &arEvent);
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);

protected:
    CombatFlagsT<int> Flags;
};

template <class T>
class CombatBehaviorWaitForEvent : public CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<T>, T> {
public:
    typedef CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<T>, T> Base;

    CombatBehaviorWaitForEvent(CombatFlagsT<int> aFlags = SUCCESS | FAILURE) : Base(aFlags) {}
};

class CombatBehaviorWaitForCondition : public CombatBehaviorAction {
public:
    void Update();
    static bool Validate(const CombatBehaviorTreeNode *apNode);
};

class CombatBehaviorIdle : public CombatBehaviorAction {
protected:
    CombatBehaviorIdle(CombatBehaviorIdle &afTime);
public:
    CombatBehaviorIdle(float afTime = 0.25f);
    void Enter() {}
    void Update();
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText &arDebugText) const;
protected:
    AITimer Timer;
};

class CombatBehaviorPause : public CombatBehaviorAction {
public:
    void Enter();
};

class CombatBehaviorForceFail : public CombatBehaviorAction {
public:
    void Enter() { Finish(true); }
};

class CombatBehaviorForceSuccess : public CombatBehaviorAction {
public:
    void Enter() { Finish(false); }
};

class CombatBehaviorIgnoreFailure : public CombatBehaviorBranch {
public:
    void Enter() { Descend(0u); }
    void Update() { Finish(false); }
};

// For expressions: a setting, read when the tree comes to the node. A value in the definition of a tree is read only once.
template <class T>
T GetGameSettingValue(SettingT<GameSettingCollection> *apGameSetting);

template <>
inline float GetGameSettingValue<float>(SettingT<GameSettingCollection> *apGameSetting) {
    return apGameSetting->Float();
}

#include "game/ai/combat/combatbehaviorflowcontrol.inl"
