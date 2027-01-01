#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

class Actor;
class CombatBehaviorTreeNode;
template <class T> class CombatBehaviorExpression;
template <class T> class CombatBehaviorFunc;
template <class T, class U> class CombatBehaviorFunc1;
template <class T, class U, class V> class CombatBehaviorFunc2;
template <class T, class U> class CombatBehaviorMemberFunc;
template <class T, class U, class V> class CombatBehaviorMemberFunc1;

// What an actor does in one field of combat, such as moving or firing a gun. A tree builds itself in Initialize.
class CombatBehaviorTree {
public:
    // Lets the source look like the tree: node[child, child[child]].
    class TreeBuilder {
    public:
        TreeBuilder(CombatBehaviorTreeNode *apNode) { NodeArray.Add(apNode); }
        TreeBuilder &operator,(const TreeBuilder &arBuilder);
        TreeBuilder &operator[](const TreeBuilder &arBuilder);
        const BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator> &QNodeArray() const { return NodeArray; }
        CombatBehaviorTreeNode *GetNode() const;
        operator CombatBehaviorTreeNode *() const { return GetNode(); }

    protected:
        BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator> NodeArray;
    };

    // Arguments for expressions: the actor, and the one it fights.
    class CombatBehaviorAttacker {
    public:
        operator Actor *() const;
    };
    class CombatBehaviorTarget {
    public:
        operator Actor *() const;
    };

    virtual void Initialize() = 0;

    CombatBehaviorTree(const char *apName);
    ~CombatBehaviorTree();

    CombatBehaviorTreeNode *QRoot() const { return pRoot; }
    const BSFixedString &QName() const { return Name; }
    bool ValidateTree() const;

    static TreeBuilder AddNode(const char *apName, CombatBehaviorTreeNode *apNode);
    static CombatBehaviorTreeNode *CreateLink(const char *apLinkName);
    template <class T> static TreeBuilder AddCondition(const char *apName, const T &arCondition);
    template <class T>
    static TreeBuilder AddConditionalSequenceNode(const char *apName, const T &arCondition, CombatBehaviorTreeNode *apNode);
    template <class T>
    static TreeBuilder AddConditionalSelectorNode(const char *apName, const T &arCondition, CombatBehaviorTreeNode *apNode);
    template <class T> static TreeBuilder AddRandomNode(const char *apName, const T &arChance, CombatBehaviorTreeNode *apNode);
    template <class T> static TreeBuilder AddRandomSequenceNode(const char *apName, const T &arChance, CombatBehaviorTreeNode *apNode);
    template <class T> static TreeBuilder AddValueNode(const char *apName, const T &arValue, CombatBehaviorTreeNode *apNode) {
        return AddValueNodeT<unsigned int>(apName, arValue, apNode);
    }

    template <class T> static TreeBuilder AddValueNodeF(const char *apName, const T &arValue, CombatBehaviorTreeNode *apNode) {
        return AddValueNodeT<float>(apName, arValue, apNode);
    }

    template <class T, class U> static TreeBuilder AddValueNodeT(const char *apName, const U &arValue, CombatBehaviorTreeNode *apNode);

    template <class T> static CombatBehaviorTreeNode *CreateObject();
    template <class T, class U> static CombatBehaviorTreeNode *CreateObject(const U &arData1);
    template <class T, class U, class V> static CombatBehaviorTreeNode *CreateObject(const U &arData1, const V &arData2);
    template <class T, class U, class V, class W> static CombatBehaviorTreeNode *CreateObject(const U &arData1, const V &arData2,
                                                                                              const W &arData3);
    template <class T> static CombatBehaviorTreeNode *UpdateFunction(const T &arFunction);
    template <class T> static CombatBehaviorTreeNode *EvaluateFunction(const T &arFunction);
    template <class T> static CombatBehaviorTreeNode *ExecuteFunction(const T &arFunction);
    template <class T> static CombatBehaviorTreeNode *CreateConditionalNode(const T &arCondition, bool abFail);
    template <class T> static CombatBehaviorTreeNode *CreateContext();
    template <class T, class U> static CombatBehaviorTreeNode *CreateContext(const U &arData1);
    template <class T, class U, class V> static CombatBehaviorTreeNode *CreateContext(const U &arData1, const V &arData2);

    template <class T, class U>
    static CombatBehaviorExpression<CombatBehaviorMemberFunc<T, U> > CreateExpression(U aFunc);
    template <class T, class U, class V>
    static CombatBehaviorExpression<CombatBehaviorMemberFunc1<T, U, V> > CreateExpression(U aFunc, const V &arData1);
    template <class T>
    static CombatBehaviorExpression<CombatBehaviorFunc<T> > CreateExpression(T aFunc);
    template <class T, class U>
    static CombatBehaviorExpression<CombatBehaviorFunc1<T, U> > CreateExpression(T aFunc, const U &arData1);
    template <class T, class U, class V>
    static CombatBehaviorExpression<CombatBehaviorFunc2<T, U, V> > CreateExpression(T aFunc, const U &arData1, const V &arData2);

protected:
    void CreateTree(CombatBehaviorTreeNode *apNode);

    static CombatBehaviorAttacker Attacker;
    static CombatBehaviorTarget Target;

    BSFixedString Name;
    CombatBehaviorTreeNode *pRoot;
};

#include "game/ai/combat/combatbehaviortree.inl"
