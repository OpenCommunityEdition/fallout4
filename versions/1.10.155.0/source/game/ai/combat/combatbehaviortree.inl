#include <windows.h>

#include "game/ai/combat/combatbehaviortreenode.h"

bool RandomBoolChance(float afChance);
int BSsprintf(char *apBuffer, unsigned __int64 auiBufferSize, const char *apFormat, ...);

template <class T>
CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddCondition(const char *apName, const T &arCondition) {
    CombatBehaviorTreeNode *pNode = new CombatBehaviorTreeNodeCondition<T>(arCondition);
    return AddNode(apName, pNode);
}

template <class T>
CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSequenceNode(const char *apName, const T &arCondition,
                                                                               CombatBehaviorTreeNode *apNode) {
    CombatBehaviorTreeNode *pNode = CreateConditionalNode(arCondition, false);
    char pName[MAX_PATH];
    BSsprintf(pName, MAX_PATH, "ConditionalNode - %s", apName);
    pNode->SetName(pName);
    pNode->AddChild(apNode);
    return AddNode(apName, apNode);
}

template <class T>
CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddConditionalSelectorNode(const char *apName, const T &arCondition,
                                                                               CombatBehaviorTreeNode *apNode) {
    CombatBehaviorTreeNode *pNode = CreateConditionalNode(arCondition, true);
    char pName[MAX_PATH];
    BSsprintf(pName, MAX_PATH, "ConditionalNode - %s", apName);
    pNode->SetName(pName);
    pNode->AddChild(apNode);
    return AddNode(apName, apNode);
}

template <class T>
CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddRandomNode(const char *apName, const T &arChance, CombatBehaviorTreeNode *apNode) {
    CombatBehaviorTreeNode *pNode = CreateConditionalNode(CreateExpression(RandomBoolChance, arChance), true);
    char pName[MAX_PATH];
    BSsprintf(pName, MAX_PATH, "RandomNode - %s", apName);
    pNode->SetName(pName);
    pNode->AddChild(apNode);
    return AddNode(apName, apNode);
}

template <class T>
CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddRandomSequenceNode(const char *apName, const T &arChance,
                                                                          CombatBehaviorTreeNode *apNode) {
    CombatBehaviorTreeNode *pNode = CreateConditionalNode(CreateExpression(RandomBoolChance, arChance), false);
    char pName[MAX_PATH];
    BSsprintf(pName, MAX_PATH, "RandomNode - %s", apName);
    pNode->SetName(pName);
    pNode->AddChild(apNode);
    return AddNode(apName, apNode);
}

template <class T, class U>
CombatBehaviorTree::TreeBuilder CombatBehaviorTree::AddValueNodeT(const char *apName, const U &arValue, CombatBehaviorTreeNode *apNode) {
    CombatBehaviorTreeNode *pNode = new CombatBehaviorTreeValueNodeT<T, U>(arValue, apNode);
    apNode->SetName(apName);
    char pName[MAX_PATH];
    BSsprintf(pName, MAX_PATH, "ValueNode - %s", apName);
    return AddNode(pName, pNode);
}

template <class T>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

template <class T, class U>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateObject(const U &arData1) {
    return new CombatBehaviorTreeNodeObject1<T, U>(arData1);
}

template <class T, class U, class V>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateObject(const U &arData1, const V &arData2) {
    return new CombatBehaviorTreeNodeObject2<T, U, V>(arData1, arData2);
}

template <class T, class U, class V, class W>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateObject(const U &arData1, const V &arData2, const W &arData3) {
    return new CombatBehaviorTreeNodeObject3<T, U, V, W>(arData1, arData2, arData3);
}

template <class T>
CombatBehaviorTreeNode *CombatBehaviorTree::UpdateFunction(const T &arFunction) {
    return new CombatBehaviorTreeNodeUpdateFunction<T>(arFunction);
}

template <class T>
CombatBehaviorTreeNode *CombatBehaviorTree::EvaluateFunction(const T &arFunction) {
    return new CombatBehaviorTreeNodeEvaluateFunction<T>(arFunction);
}

template <class T>
CombatBehaviorTreeNode *CombatBehaviorTree::ExecuteFunction(const T &arFunction) {
    return new CombatBehaviorTreeNodeExecuteFunction<T>(arFunction);
}

template <class T>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateConditionalNode(const T &arCondition, bool abFail) {
    return new CombatBehaviorTreeConditionalNode<T>(arCondition, abFail);
}

template <class T>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateContext() {
    return new CombatBehaviorTreeCreateContextNode<T>;
}

template <class T, class U>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateContext(const U &arData1) {
    return new CombatBehaviorTreeCreateContextNode1<T, U>(arData1);
}

template <class T, class U, class V>
CombatBehaviorTreeNode *CombatBehaviorTree::CreateContext(const U &arData1, const V &arData2) {
    return new CombatBehaviorTreeCreateContextNode2<T, U, V>(arData1, arData2);
}

template <class T, class U>
CombatBehaviorExpression<CombatBehaviorMemberFunc<T, U> > CombatBehaviorTree::CreateExpression(U aFunc) {
    return CombatBehaviorMemberFunc<T, U>(aFunc);
}

template <class T, class U, class V>
CombatBehaviorExpression<CombatBehaviorMemberFunc1<T, U, V> > CombatBehaviorTree::CreateExpression(U aFunc, const V &arData1) {
    return CombatBehaviorMemberFunc1<T, U, V>(aFunc, arData1);
}

template <class T>
CombatBehaviorExpression<CombatBehaviorFunc<T> > CombatBehaviorTree::CreateExpression(T aFunc) {
    return CombatBehaviorFunc<T>(aFunc);
}

template <class T, class U>
CombatBehaviorExpression<CombatBehaviorFunc1<T, U> > CombatBehaviorTree::CreateExpression(T aFunc, const U &arData1) {
    return CombatBehaviorFunc1<T, U>(aFunc, arData1);
}

template <class T, class U, class V>
CombatBehaviorExpression<CombatBehaviorFunc2<T, U, V> > CombatBehaviorTree::CreateExpression(T aFunc, const U &arData1, const V &arData2) {
    return CombatBehaviorFunc2<T, U, V>(aFunc, arData1, arData2);
}
