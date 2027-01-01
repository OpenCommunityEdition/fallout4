#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/tesforms/gameplay/genericstack.h"

extern char pstring[100];

char *Indent(unsigned int auiCount) {
    memset(pstring, 32, auiCount);
    pstring[auiCount] = 0;
    return pstring;
}

void CombatBehaviorThread::Ascend() {
    if (pCurrentNode) {
        pPreviousNode = pCurrentNode;
        CombatBehaviorTreeNode *pParent = pCurrentNode->QParent();
        eState = ASCENDING;
        pCurrentNode = pParent;
    }
}

void CombatBehaviorThread::Ascend(const CombatBehaviorTreeNode *apNode) {
    const CombatBehaviorTreeNode *pCurrentNode2 = pCurrentNode;
    eState = ASCENDING;
    pCurrentNode = apNode;
    pPreviousNode = pCurrentNode2;
}

void CombatBehaviorThread::Descend(const CombatBehaviorTreeNode *auiIndex) {
    const CombatBehaviorTreeNode *pCurrentNode2 = pCurrentNode;
    eState = DESCENDING;
    pCurrentNode = auiIndex;
    pPreviousNode = pCurrentNode2;
}

void CombatBehaviorThread::Restart() {
    if (pCurrentNode) {
        pPreviousNode = pCurrentNode;
        CombatBehaviorTreeNode *pParent = pCurrentNode->QParent();
        eState = ASCENDING;
        pCurrentNode = pParent;
    }
    eState = RESTARTING;
}

bool CombatBehaviorThread::GetInitialUpdate() const {
    return pCurrentNode && pCurrentNode->QParent() == pPreviousNode;
}

bool CombatBehaviorThread::GetAscendingUpdate() const {
    return pCurrentNode && pPreviousNode && pCurrentNode == pPreviousNode->QParent();
}

void CombatBehaviorThread::PushStackFrame() {
    uiStackPosition = Stack.QSize();
    StackFrameArray.Add(pCurrentNode, Stack.QSize());
}

void CombatBehaviorThread::Save(BGSSaveFormBuffer *apSaveGameBuffer, CombatBehaviorThread *apThread) {
    unsigned int uiStartVariableSizedValue = apSaveGameBuffer->StartVariableSizedValue();
    unsigned int uiDataSize = apSaveGameBuffer->GetDataSize();
    apThread->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetDataSize() - uiDataSize, uiStartVariableSizedValue);
}
