#pragma once

class CombatBehaviorTree;
class CombatBehaviorTreeNode;

class ValidateTreeFunctor {
public:
    ValidateTreeFunctor(const CombatBehaviorTree * apTree);
    void operator()(const CombatBehaviorTreeNode * apNode);
    bool QError();
protected:
    const CombatBehaviorTree * pTree;  // 0x0
    bool bError;  // 0x8
};
