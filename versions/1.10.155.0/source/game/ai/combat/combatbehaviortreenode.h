#pragma once
#include "bssystem/bsfixedstring.h"
#include "game/ai/combat/combatbehaviorexpression.h"
#include "game/ai/combat/combatbehaviormelee.h"
#include "game/ai/combat/combatbehaviorstack.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class BSTArrayHeapAllocator;
class CombatBehaviorContextBase;
class CombatBehaviorEquipContext;
class CombatBehaviorThread;
class CombatBehaviorTreeNode;
class NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipContext::*)(void)const;
template <class T, class U> class BSTArray;
template <class T, class U> class CombatBehaviorMemberFunc;

class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString & GetName() const;
    virtual void Enter(CombatBehaviorThread *) const;
    virtual void Exit(CombatBehaviorThread *) const;
    virtual void Update(CombatBehaviorThread * apThread) const;
    virtual void Abort(CombatBehaviorThread * apThread) const;
    virtual void SaveGame(CombatBehaviorThread *, BGSSaveFormBuffer *) const;
    virtual void LoadGame(CombatBehaviorThread *, BGSLoadFormBuffer *) const;
    virtual bool Validate(const CombatBehaviorTreeNode *) const;
    virtual const BSFixedString & GetType() const = 0;
    CombatBehaviorTreeNode();
    const char * GetDisplayName() const;
    void SetName(const char * apName);
    const BSFixedString & QID() const;
    void AddChild(CombatBehaviorTreeNode * apChild);
    void AddChildren(const BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator> & arChildArray);
    CombatBehaviorTreeNode * QParent() const;
    CombatBehaviorTreeNode * QChild(unsigned int auiIndex) const;
    unsigned int QChildCount() const;
    CombatBehaviorTreeNode * FindChild(const BSFixedString & arID) const;
    unsigned int FindChildIndex(const BSFixedString & arID) const;
    static const BSFixedString & GetClassType();
protected:
    void SetParent(CombatBehaviorTreeNode * apParent);
    BSFixedString Name;  // 0x8
    CombatBehaviorTreeNode * pParent;  // 0x10
    CombatBehaviorTreeNode ** pChildArray;  // 0x18
    unsigned int uiChildCount;  // 0x20
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread * apThread) const;
    virtual void Update(CombatBehaviorThread * apThread) const;
    virtual void Abort(CombatBehaviorThread * apThread) const;
    virtual void SaveGame(CombatBehaviorThread * apThread, BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread * apThread, BGSLoadFormBuffer * apLoadGameBuffer) const;
    virtual bool Validate(const CombatBehaviorTreeNode * apNode) const;
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
};

template <class T>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    virtual void Enter(CombatBehaviorThread * apThread) const;
};

template <class T, class U>
class CombatBehaviorTreeNodeObject1 : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    CombatBehaviorTreeNodeObject1(const U & arData1);
    virtual void Enter(CombatBehaviorThread * apThread) const;
protected:
    U Data1;
};

template <class T, class U, class V>
class CombatBehaviorTreeNodeObject2 : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    CombatBehaviorTreeNodeObject2(const U & arData1, const V & arData2);
    virtual void Enter(CombatBehaviorThread * apThread) const;
protected:
    U Data1;
    V Data2;
};

template <class T, class U, class V, class W>
class CombatBehaviorTreeNodeObject3 : public CombatBehaviorTreeNodeObjectBase<T> {
public:
    CombatBehaviorTreeNodeObject3(const U & arData1, const V & arData2, const W & arData3);
    virtual void Enter(CombatBehaviorThread * apThread) const;
protected:
    U Data1;
    V Data2;
    W Data3;
};

template <class T>
class CombatBehaviorTreeNodeCondition : public CombatBehaviorTreeNode {
    // TODO CombatBehaviorTreeNodeCondition: DEPENDENT CombatBehaviorTreeNodeCondition(const T &)
    // TODO Enter: DEPENDENT Enter(CombatBehaviorThread *)
public:
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
protected:
    T Condition;
};

template <class T>
class CombatBehaviorTreeNodeUpdateFunction : public CombatBehaviorTreeNode {
    // TODO CombatBehaviorTreeNodeUpdateFunction: DEPENDENT CombatBehaviorTreeNodeUpdateFunction(const T &)
    // TODO Update: DEPENDENT Update(CombatBehaviorThread *)
public:
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
protected:
    T Func;
};

template <class T>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeEvaluateFunction(const T & arFunc);
    virtual void Update(CombatBehaviorThread * apThread) const;
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
protected:
    T Func;
};

template <class T>
class CombatBehaviorTreeNodeExecuteFunction : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNodeExecuteFunction(const T & arFunc);
    virtual void Update(CombatBehaviorThread * apThread) const;
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
protected:
    T Func;
};

template <class T>
class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeConditionalNode(const T & arCondition, bool abFail);
    virtual void Enter(CombatBehaviorThread * apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode * apNode) const;
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
protected:
    T Condition;
    bool bFail;
};

class CombatBehaviorTreeWrapperNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeWrapperNode(CombatBehaviorTreeNode * apNode);
    virtual const BSFixedString & GetName() const;
    virtual void Enter(CombatBehaviorThread * apThread) const;
    virtual void Exit(CombatBehaviorThread * apThread) const;
    virtual void Update(CombatBehaviorThread * apThread) const;
    virtual void Abort(CombatBehaviorThread * apThread) const;
    virtual void SaveGame(CombatBehaviorThread * apThread, BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread * apThread, BGSLoadFormBuffer * apLoadGameBuffer) const;
    virtual bool Validate(const CombatBehaviorTreeNode * apNode) const;
protected:
    CombatBehaviorTreeNode * pNode;  // 0x28
};

template <class T>
class CombatBehaviorTreeValueNode : public CombatBehaviorTreeWrapperNode {
public:
    virtual T GetValue() const = 0;
    CombatBehaviorTreeValueNode(CombatBehaviorTreeNode * apNode);
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
};

template <class T, class U>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode<T> {
public:
    CombatBehaviorTreeValueNodeT(const U & arValue, CombatBehaviorTreeNode * apNode);
    virtual T GetValue() const;
protected:
    U Value;
};

class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode {
public:
    virtual void Enter(CombatBehaviorThread * apThread) const;
    virtual void Update(CombatBehaviorThread * apThread) const;
    virtual void Abort(CombatBehaviorThread * apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode * apNode) const;
    virtual void SaveGame(CombatBehaviorThread * apThread, BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread * apThread, BGSLoadFormBuffer * apLoadGameBuffer) const;
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
};

class CombatBehaviorTreeLinkNode : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeLinkNode(const BSFixedString & arLinkName);
    virtual void Enter(CombatBehaviorThread * apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode * apNode) const;
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
protected:
    BSFixedString LinkName;  // 0x28
};

class CombatBehaviorTreeCreateContextNodeBase : public CombatBehaviorTreeNode {
public:
    virtual void UpdateContext(CombatBehaviorThread *, CombatBehaviorContextBase *) const = 0;
    virtual const BSFixedString & GetType() const;
    static const BSFixedString & GetClassType();
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase {
public:
    virtual void Enter(CombatBehaviorThread * apThread) const;
    virtual void UpdateContext(CombatBehaviorThread * apThread, CombatBehaviorContextBase * apContext) const;
    virtual void Abort(CombatBehaviorThread * apThread) const;
    virtual void Exit(CombatBehaviorThread * apThread) const;
    virtual bool Validate(const CombatBehaviorTreeNode * apNode) const;
    virtual void SaveGame(CombatBehaviorThread * apThread, BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(CombatBehaviorThread * apThread, BGSLoadFormBuffer * apLoadGameBuffer) const;
protected:
    void EnterContext(CombatBehaviorThread * apThread, CombatBehaviorStack::ObjectPtr apContextPtr) const;
};

template <class T, class U>
class CombatBehaviorTreeCreateContextNode1 : public CombatBehaviorTreeCreateContextNode<T> {
public:
    CombatBehaviorTreeCreateContextNode1(const U & arData1);
    virtual void Enter(CombatBehaviorThread * apThread) const;
protected:
    U Data1;
};

template <class T, class U, class V>
class CombatBehaviorTreeCreateContextNode2 : public CombatBehaviorTreeCreateContextNode<T> {
public:
    CombatBehaviorTreeCreateContextNode2(const CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipContext::*)(void)const> > & arData1, const CombatBehaviorContextMelee::ATTACK_TYPE & arData2);
    virtual void Enter(CombatBehaviorThread * apThread) const;
protected:
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, NiPointer<CombatInventoryItem> const & (__cdecl CombatBehaviorEquipContext::*)(void)const> > Data1;
    CombatBehaviorContextMelee::ATTACK_TYPE Data2;
};
