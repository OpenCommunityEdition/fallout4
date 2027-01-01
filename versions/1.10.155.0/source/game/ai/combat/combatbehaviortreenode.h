#pragma once
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorcontext.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
template <class T, class Allocator> class BSTArray;

// The nodes of a behavior tree do not change while it runs: what a thread does at a node is kept on the stack of the thread.
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString &GetName() const;
    virtual void Enter(CombatBehaviorThread *apThread) const;
    virtual void Exit(CombatBehaviorThread *apThread) const;
    virtual void Update(CombatBehaviorThread *apThread) const;
    virtual void Abort(CombatBehaviorThread *apThread) const;
    virtual void SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatBehaviorThread *apThread, const CombatDebugText &arDebugText) const;
#endif
    virtual bool Validate(const CombatBehaviorTreeNode *apNode) const;
    virtual const BSFixedString &GetType() const = 0;

    CombatBehaviorTreeNode();

    const char *GetDisplayName() const;
    void SetName(const char *apName) { Name = BSFixedString(apName); }
    const BSFixedString &QID() const { return Name; }

    void AddChild(CombatBehaviorTreeNode *apChild);
    void AddChildren(const BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator> &arChildArray);
    CombatBehaviorTreeNode *QParent() const { return pParent; }
    CombatBehaviorTreeNode *QChild(unsigned int auiIndex) const { return pChildArray[auiIndex]; }
    unsigned int QChildCount() const { return uiChildCount; }
    CombatBehaviorTreeNode *FindChild(const BSFixedString &arID) const;
    unsigned int FindChildIndex(const BSFixedString &arID) const;

    // Calls the functor for this node and for everything below it.
    template <class Functor>
    void Visit(Functor &arFunctor) const;

    static const BSFixedString &GetClassType();

protected:
    void SetParent(CombatBehaviorTreeNode *apParent);

    BSFixedString Name;
    CombatBehaviorTreeNode *pParent;
    CombatBehaviorTreeNode **pChildArray;
    unsigned int uiChildCount;
};

// A node for a behavior of class T.
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread *apThread) const;
    virtual void Update(CombatBehaviorThread *apThread) const;
    virtual void Abort(CombatBehaviorThread *apThread) const;
    virtual void SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatBehaviorThread *apThread, const CombatDebugText &arDebugText) const;
#endif
    virtual bool Validate(const CombatBehaviorTreeNode *apNode) const { return T::Validate(apNode); }
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeNodeObject");
        return type;
    }
};

// The numbered classes give the behavior that many arguments.
template <class T>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    virtual void Enter(CombatBehaviorThread *apThread) const;
};

template <class T, class U>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    CombatBehaviorTreeNodeObject1(const U &arData1) : Data1(arData1) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;

protected:
    U Data1;
};

template <class T, class U, class V>
class CombatBehaviorTreeNodeObject2 : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    CombatBehaviorTreeNodeObject2(const U &arData1, const V &arData2) : Data1(arData1), Data2(arData2) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;

protected:
    U Data1;
    V Data2;
};

template <class T, class U, class V, class W>
class CombatBehaviorTreeNodeObject3 : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    CombatBehaviorTreeNodeObject3(const U &arData1, const V &arData2, const W &arData3) : Data1(arData1), Data2(arData2), Data3(arData3) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;

protected:
    U Data1;
    V Data2;
    W Data3;
};

// Nodes for an expression: one that fails if it is false, one that is evaluated until it is true, one that is evaluated once and fails
// if it is false, and one that is called once.
template <class T>
class CombatBehaviorTreeNodeCondition : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeCondition(const T &arCondition) : Condition(arCondition) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeNodeCondition");
        return type;
    }

protected:
    T Condition;
};

template <class T>
class CombatBehaviorTreeNodeUpdateFunction : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeUpdateFunction(const T &arFunc) : Func(arFunc) {}
    virtual void Update(CombatBehaviorThread *apThread) const;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeNodeUpdateFunction");
        return type;
    }

protected:
    T Func;
};

template <class T>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeEvaluateFunction(const T &arFunc) : Func(arFunc) {}
    virtual void Update(CombatBehaviorThread *apThread) const;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeNodeEvaluateFunction");
        return type;
    }

protected:
    T Func;
};

template <class T>
class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeExecuteFunction(const T &arFunc) : Func(arFunc) {}
    virtual void Update(CombatBehaviorThread *apThread) const;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeNodeExecuteFunction");
        return type;
    }

protected:
    T Func;
};

// Goes on to its child only if a condition is true.
template <class T>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeConditionalNode(const T &arCondition, bool abFail) : Condition(arCondition), bFail(abFail) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode *apNode) const;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeConditionalNode");
        return type;
    }

protected:
    T Condition;
    bool bFail;
};

class CombatBehaviorTreeWrapperNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeWrapperNode(CombatBehaviorTreeNode *apNode) : pNode(apNode) {}
    virtual const BSFixedString &GetName() const;
    virtual void Enter(CombatBehaviorThread *apThread) const;
    virtual void Exit(CombatBehaviorThread *apThread) const;
    virtual void Update(CombatBehaviorThread *apThread) const;
    virtual void Abort(CombatBehaviorThread *apThread) const;
    virtual void SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const;
#ifdef BETAVERSION
    virtual void DisplayDebugText(const CombatBehaviorThread *apThread, const CombatDebugText &arDebugText) const;
#endif
    virtual bool Validate(const CombatBehaviorTreeNode *apNode) const;

protected:
    CombatBehaviorTreeNode *pNode;
};

// A node with a value by which a selector can choose it.
template <class T>
class CombatBehaviorTreeValueNode : public CombatBehaviorTreeWrapperNode {
public:
    virtual T GetValue() const = 0;
    CombatBehaviorTreeValueNode(CombatBehaviorTreeNode *apNode) : CombatBehaviorTreeWrapperNode(apNode) {}
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType();
};

template <class T, class U>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode<T> {
public:
    CombatBehaviorTreeValueNodeT(const U &arValue, CombatBehaviorTreeNode *apNode) : CombatBehaviorTreeValueNode<T>(apNode),
                                 Value(arValue) {}
    virtual T GetValue() const { return static_cast<T>(Value); }

protected:
    U Value;
};

class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode {
public:
    virtual void Enter(CombatBehaviorThread *apThread) const;
    virtual void Update(CombatBehaviorThread *apThread) const;
    virtual void Abort(CombatBehaviorThread *apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode *apNode) const;
    virtual void SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeRootNode");
        return type;
    }
};

// Stands for another tree.
class CombatBehaviorTreeLinkNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeLinkNode(const BSFixedString &arLinkName) : LinkName(arLinkName) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode *apNode) const;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeLinkNode");
        return type;
    }

protected:
    BSFixedString LinkName;
};

class CombatBehaviorTreeCreateContextNodeBase : public CombatBehaviorTreeNode {
public:
    virtual void UpdateContext(CombatBehaviorThread *apThread, CombatBehaviorContextBase *apContext) const = 0;
    virtual const BSFixedString &GetType() const { return GetClassType(); }
    static const BSFixedString &GetClassType() {
        static BSFixedString type("CombatBehaviorTreeCreateContextNode");
        return type;
    }
};

// Makes a context of class T for the nodes below it.
template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase {
public:
    virtual void Enter(CombatBehaviorThread *apThread) const;
    virtual void UpdateContext(CombatBehaviorThread *apThread, CombatBehaviorContextBase *apContext) const;
    virtual void Abort(CombatBehaviorThread *apThread) const;
    virtual void Exit(CombatBehaviorThread *apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode *apNode) const;
    virtual void SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const;

protected:
    void EnterContext(CombatBehaviorThread *apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

template <class T, class U>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeCreateContextNode<T> {
public:
    CombatBehaviorTreeCreateContextNode1(const U &arData1) : Data1(arData1) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;

protected:
    U Data1;
};

template <class T, class U, class V>
class CombatBehaviorTreeCreateContextNode2 : public CombatBehaviorTreeCreateContextNode<T> {
public:
    CombatBehaviorTreeCreateContextNode2(const U &arData1, const V &arData2) : Data1(arData1), Data2(arData2) {}
    virtual void Enter(CombatBehaviorThread *apThread) const;

protected:
    U Data1;
    V Data2;
};

#include "game/ai/combat/combatbehaviortreenode.inl"
