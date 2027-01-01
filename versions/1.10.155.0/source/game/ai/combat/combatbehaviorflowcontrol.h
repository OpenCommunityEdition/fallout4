#pragma once
#include "bscore/bstarray.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatdefs.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class CombatBehaviorDynamicConditionalNode;
class CombatBehaviorIdle;
class CombatBehaviorParallel;
class CombatBehaviorRepeat;
class CombatBehaviorSpawnParallel;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;
class CombatDebugText;
class CombatPtr;
template <class T, class U> class CombatBehaviorWaitForEventBase;
template <class T> class CombatBehaviorWaitForEvent;
template <class T> class CombatFlagsT;

class CombatBehaviorSequence : public CombatBehaviorNode {
public:
    CombatBehaviorSequence();
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    unsigned int uiCurrentChild;  // 0x0
};

template <class T>
class CombatBehaviorChildSelector : public CombatBehaviorNode, private T {
public:
    void Enter();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

template <class T>
class CombatBehaviorFallbackSelector : public CombatBehaviorNode, private T {
public:
    CombatBehaviorFallbackSelector();
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode * apNode);
protected:
    unsigned int uiCurrentChild;
};

template <class T>
class CombatBehaviorImmediateFallbackSelector : public CombatBehaviorFallbackSelector<T> {
    // TODO CombatBehaviorImmediateFallbackSelector: DEPENDENT CombatBehaviorImmediateFallbackSelector(DEPENDENT)
    // TODO Update: DEPENDENT Update()
    // TODO SaveGame: DEPENDENT SaveGame(BGSSaveFormBuffer *)
    // TODO LoadGame: DEPENDENT LoadGame(BGSLoadFormBuffer *)
protected:
    AITimer Timer;
};

template <class T>
class CombatBehaviorLoopFallbackSelector : public CombatBehaviorFallbackSelector<T> {
    // TODO Update: DEPENDENT Update()
};

template <class T>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, private T {
    // TODO CombatBehaviorDynamicSelector: DEPENDENT CombatBehaviorDynamicSelector(CombatBehaviorDynamicSelector<T> &)
    // TODO CombatBehaviorDynamicSelector: DEPENDENT CombatBehaviorDynamicSelector(DEPENDENT, DEPENDENT)
    // TODO CombatBehaviorDynamicSelector: DEPENDENT CombatBehaviorDynamicSelector(DEPENDENT)
    // TODO ~CombatBehaviorDynamicSelector: DEPENDENT ~CombatBehaviorDynamicSelector()
    // TODO Enter: DEPENDENT Enter()
    // TODO Update: DEPENDENT Update()
    // TODO Abort: DEPENDENT Abort()
    // TODO SaveGame: DEPENDENT SaveGame(BGSSaveFormBuffer *)
    // TODO LoadGame: DEPENDENT LoadGame(BGSLoadFormBuffer *)
    // TODO DisplayDebugText: DEPENDENT DisplayDebugText(const CombatDebugText &)
public:
    static const CombatBehaviorTreeNode * GetSelectedNode();
    // TODO Validate: DEPENDENT Validate(const CombatBehaviorTreeNode *)
    // TODO uiCurrentChild: its type differs between instantiations, such as unsigned int
    // TODO fInterval: its type differs between instantiations, such as float
protected:
    CombatBehaviorThread * pChildThread;
    AITimer UpdateTimer;
};

class ChildSelectorBase {
public:
    void SaveGame(BGSSaveFormBuffer *) const {}
    void LoadGame(BGSLoadFormBuffer *) {}
    static bool Validate(const CombatBehaviorTreeNode *) { return true; }
    static bool ValidateChildren(const CombatBehaviorTreeNode * apNode, const BSFixedString & arChildType);
};

class NextChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode * apNode, unsigned int auiCurrentChild) const;
};

class PriorityChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode * apNode, unsigned int auiCurrentChild) const;
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

class RandomChanceChildSelector : public ChildSelectorBase {
public:
    RandomChanceChildSelector();
    unsigned int SelectChild(const CombatBehaviorTreeNode * apNode, unsigned int auiCurrentChild);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode * apNode);
protected:
    unsigned int uiSelectedChildren;  // 0x0
};

class WeightedRandomChildSelector : public ChildSelectorBase {
public:
    WeightedRandomChildSelector();
    unsigned int SelectChild(const CombatBehaviorTreeNode * apNode, unsigned int auiCurrentChild);
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    static bool Validate(const CombatBehaviorTreeNode * apNode);
protected:
    unsigned int uiSelectedChildren;  // 0x0
};

class ValueChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode * apNode, unsigned int auiCurrentChild) const;
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

class ConditionalChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode * apNode, unsigned int auiCurrentChild) const;
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

class IndexChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *, unsigned int) const;
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

class RandomChoiceChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode *, unsigned int) const;
    static bool Validate(const CombatBehaviorTreeNode * apNode);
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
    CombatBehaviorParallel(CombatBehaviorParallel & aFlags);
public:
    CombatBehaviorParallel(CombatFlagsT<int> aFlags);
    ~CombatBehaviorParallel();
    void Enter();
    void Update();
    void Abort();
private:
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
public:
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;  // 0x0
    CombatFlagsT<int> Flags;  // 0x18
};

class CombatBehaviorSpawnParallel : public CombatBehaviorParallel {
protected:
    CombatBehaviorSpawnParallel(CombatBehaviorSpawnParallel &);
public:
    CombatBehaviorSpawnParallel(unsigned int auiCount, CombatFlagsT<int> aFlags);
    void Enter();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    unsigned int uiCount;  // 0x20
};

class CombatBehaviorDynamicConditionalNode : public CombatBehaviorBranch {
protected:
    CombatBehaviorDynamicConditionalNode(CombatBehaviorDynamicConditionalNode & afInterval);
public:
    CombatBehaviorDynamicConditionalNode(float afInterval);
    ~CombatBehaviorDynamicConditionalNode();
    void Enter();
    void Update();
    void Abort();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
    static bool Validate(const CombatBehaviorTreeNode * apNode);
protected:
    CombatBehaviorThread * pChildThread;  // 0x0
    AITimer UpdateTimer;  // 0x8
};

class CombatBehaviorRepeat : public CombatBehaviorBranch {
public:
    enum FLAGS {
        SUCCESS = 1,
        FAILURE,
    };
private:
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int, bool);
protected:
    CombatBehaviorRepeat(CombatBehaviorRepeat & aeFlags);
public:
    CombatBehaviorRepeat(float, CombatBehaviorRepeat::FLAGS);
    CombatBehaviorRepeat(CombatBehaviorRepeat::FLAGS aeFlags);
    CombatBehaviorRepeat(float aeFlags);
    CombatBehaviorRepeat();
    void Enter();
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    CombatFlagsT<int> Flags;  // 0x0
    float fRepeatTime;  // 0x4
    AITimer RepeatTimer;  // 0x8
};

template <class T, class U>
class CombatBehaviorEventSink {
public:
    typedef void (T::*FunctionType)(U &);
    CombatBehaviorEventSink();
    ~CombatBehaviorEventSink();
    static void EvalBehaviorFunction(const CombatPtr & arObjectPtr, U & arEvent);
};

template <class T, class U>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch, public CombatBehaviorEventSink<T, const DEPENDENT> {
public:
    enum FLAGS {
        SUCCESS = 1,
        FAILURE,
        WAITING = 4,
    };
private:
    bool QFlag(int aFlags) const;
    bool QFlags(int) const;
    void SetFlag(int aFlags, bool abValue);
protected:
    CombatBehaviorWaitForEventBase(CombatBehaviorWaitForEventBase<T, U> & aFlags);
public:
    CombatBehaviorWaitForEventBase(CombatFlagsT<int> aFlags);
    void Enter();
    void Update();
    // TODO ProcessEvent: void ProcessEvent(const DEPENDENT &)
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    CombatFlagsT<int> Flags;
};

template <class T>
class CombatBehaviorWaitForEvent : public CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<T>, T> {
public:
    typedef CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<T>, T> Base;
    CombatBehaviorWaitForEvent(CombatFlagsT<int> aFlags);
};

class CombatBehaviorWaitForCondition : public CombatBehaviorAction {
public:
    void Update();
    static bool Validate(const CombatBehaviorTreeNode * apNode);
};

class CombatBehaviorIdle : public CombatBehaviorAction {
protected:
    CombatBehaviorIdle(CombatBehaviorIdle & afTime);
public:
    CombatBehaviorIdle(float afTime);
    void Enter() {}
    void Update();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void DisplayDebugText(const CombatDebugText & arDebugText) const;
protected:
    AITimer Timer;  // 0x0
};

class CombatBehaviorPause : public CombatBehaviorAction {
public:
    void Enter();
};

class CombatBehaviorForceFail : public CombatBehaviorAction {
public:
    void Enter();
};

class CombatBehaviorForceSuccess : public CombatBehaviorAction {
public:
    void Enter();
};

class CombatBehaviorIgnoreFailure : public CombatBehaviorBranch {
public:
    void Enter();
    void Update();
};
