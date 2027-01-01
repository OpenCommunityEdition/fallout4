#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"

class Actor;
class BSTArrayHeapAllocator;
class CombatBehaviorTreeNode;

class CombatBehaviorTree {
public:
    class TreeBuilder {
    public:
        TreeBuilder(CombatBehaviorTreeNode * apNode);
        CombatBehaviorTree::TreeBuilder & operator,(const CombatBehaviorTree::TreeBuilder & arBuilder);
        CombatBehaviorTree::TreeBuilder & operator[](const CombatBehaviorTree::TreeBuilder & arBuilder);
        const BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator> & QNodeArray() const;
        CombatBehaviorTreeNode * GetNode() const;
        operator CombatBehaviorTreeNode *() const;
    protected:
        BSTArray<CombatBehaviorTreeNode *, BSTArrayHeapAllocator> NodeArray;  // 0x0
    };
    class CombatBehaviorAttacker {
    public:
        operator Actor *() const;
    };
    class CombatBehaviorTarget {
    public:
        operator Actor *() const;
    };
    virtual void Initialize() = 0;
    CombatBehaviorTree(const char * apName);
    ~CombatBehaviorTree();
    CombatBehaviorTreeNode * QRoot() const;
    const BSFixedString & QName() const;
    bool ValidateTree() const;
    static CombatBehaviorTree::TreeBuilder AddNode(const char * apName, CombatBehaviorTreeNode * apNode);
    static CombatBehaviorTreeNode * CreateLink(const char * apLinkName);
protected:
    void CreateTree(CombatBehaviorTreeNode * apNode);
    static CombatBehaviorTree::CombatBehaviorAttacker Attacker;
    static CombatBehaviorTree::CombatBehaviorTarget Target;
    BSFixedString Name;  // 0x8
    CombatBehaviorTreeNode * pRoot;  // 0x10
};
