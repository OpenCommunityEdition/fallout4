#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavior.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorflowcontrol.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"

void CombatBehaviorSequence::Enter() {
    CombatBehaviorController::QCurrentThread()->Descend(uiCurrentChild);
}

void CombatBehaviorSequence::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    const CombatBehaviorTreeNode *pCurrentNode = CombatBehaviorController::QCurrentThread()->QCurrentNode();
    BSFixedString kFixedString;
    apLoadGameBuffer->LoadStringA(kFixedString);
    uiCurrentChild = pCurrentNode->FindChildIndex(kFixedString);
}

unsigned int NextChildSelector::SelectChild(const CombatBehaviorTreeNode *apNode, unsigned int auiCurrentChild) const {
    return auiCurrentChild + 1 >= apNode->QChildCount() ? -1 : auiCurrentChild + 1;
}

bool PriorityChildSelector::Validate(const CombatBehaviorTreeNode *apNode) {
    return ChildSelectorBase::ValidateChildren(apNode, CombatBehaviorTreeValueNode<unsigned int>::GetClassType());
}

void RandomChanceChildSelector::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
}

bool RandomChanceChildSelector::Validate(const CombatBehaviorTreeNode *apNode) {
    return ChildSelectorBase::ValidateChildren(apNode, CombatBehaviorTreeValueNode<float>::GetClassType());
}

void WeightedRandomChildSelector::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadDataEndian(this, 4, 4);
}

bool WeightedRandomChildSelector::Validate(const CombatBehaviorTreeNode *apNode) {
    return ChildSelectorBase::ValidateChildren(apNode, CombatBehaviorTreeValueNode<float>::GetClassType());
}

bool ConditionalChildSelector::Validate(const CombatBehaviorTreeNode *apNode) {
    return ChildSelectorBase::ValidateChildren(apNode, CombatBehaviorTreeValueNode<unsigned int>::GetClassType());
}

void CombatBehaviorLoop::Update() {
    if (CombatBehaviorController::QCurrentThread()->QStatus() == CombatBehaviorThread::FAILED) {
        CombatBehaviorController::QCurrentThread()->Ascend();
    } else {
        ++uiCurrentChild;
        if (CombatBehaviorController::QCurrentThread()->QCurrentNode()->QChildCount() != 0 &&
            uiCurrentChild >= CombatBehaviorController::QCurrentThread()->QCurrentNode()->QChildCount())
            uiCurrentChild %= CombatBehaviorController::QCurrentThread()->QCurrentNode()->QChildCount();
        CombatBehaviorController::QCurrentThread()->Descend(uiCurrentChild);
    }
}

void CombatBehaviorParallel::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    Flags.SaveGame(apSaveGameBuffer);
    unsigned int uiValue = this ? ChildThreadArray.QSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiValue);
    for (unsigned int i = 0; i < uiValue; ++i)
        CombatBehaviorThread::Save(apSaveGameBuffer, ChildThreadArray[i]);
}

void CombatBehaviorSpawnParallel::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorParallel::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&uiCount, 4, 4);
}

CombatBehaviorDynamicConditionalNode::~CombatBehaviorDynamicConditionalNode() {
    CombatBehaviorThread *pChildThread2 = pChildThread;
    delete pChildThread2;
}

void CombatBehaviorDynamicConditionalNode::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    UpdateTimer.SaveGame(apSaveGameBuffer);
    CombatBehaviorThread::Save(apSaveGameBuffer, pChildThread);
}

void CombatBehaviorRepeat::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Flags.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fRepeatTime, 4, 4);
    RepeatTimer.LoadGame(apLoadGameBuffer);
}

bool CombatBehaviorWaitForCondition::Validate(const CombatBehaviorTreeNode *apNode) {
    const BSFixedString &kClassType = CombatBehaviorTreeValueNode<unsigned int>::GetClassType();
    return apNode->GetType() == kClassType;
}

void CombatBehaviorIdle::Update() {
    if (AITimer::QTimer() - Timer.QStartTime() >= Timer.QTargetTime())
        CombatBehaviorController::QCurrentThread()->Ascend();
}

void CombatBehaviorIdle::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    Timer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorIdle::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    Timer.LoadGame(apLoadGameBuffer);
}
