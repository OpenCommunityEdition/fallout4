#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"

class BSFixedString;
class CombatBehaviorTree;
class CombatBehaviorTreeManager;
class CombatBehaviorTreeNode;
template <class T, class U> struct BSTDefaultScatterTable;

class CombatBehaviorTreeManager : public BSTSingletonImplicit<CombatBehaviorTreeManager> {
public:
    void RegisterBehaviorTree(CombatBehaviorTree * apTree);
    const CombatBehaviorTree * FindTree(const BSFixedString & arTreeName) const;
    const CombatBehaviorTree * FindRoot(const BSFixedString & arRootID) const;
    CombatBehaviorTreeNode * FindRootNode(const BSFixedString & arRootID) const;
    void Init();
protected:
    void InitializeTrees();
    void ValidateTrees();
    BSTHashMap<BSFixedString, CombatBehaviorTree *, BSTDefaultScatterTable> BehaviorTreeMap;  // 0x0
};
