#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bstsmallarray.h"
#include "game/ai/combat/combatbehaviorstack.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "shared/tesforms/gameplay/genericstack.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#include "game/ai/combat/combatdefs.h"
#endif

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

void CombatBehaviorThread::Descend(unsigned int auiIndex) {
    const CombatBehaviorTreeNode *pCombatBehaviorTreeNode = pCurrentNode;
    if (pCombatBehaviorTreeNode) {
        pPreviousNode = pCombatBehaviorTreeNode;
        pCurrentNode = pCombatBehaviorTreeNode->QChild(auiIndex);
        eState = DESCENDING;
    }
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

bool CombatBehaviorThread::CheckParent(const CombatBehaviorThread *apThread) const {
    CombatBehaviorThread *pparent = QParentThread();
    if (pparent) {
        do {
            if (pparent == apThread)
                break;
            pparent = pparent->QParentThread();
        } while (pparent);
    }
    return pparent == apThread;
}

void CombatBehaviorThread::PushStackFrame() {
    uiStackPosition = Stack.QSize();
    StackFrameArray.Add(pCurrentNode, Stack.QSize());
}

void CombatBehaviorThread::PopStackFrame() {
    StackFrameArray.RemoveLast();
    uiStackPosition = !StackFrameArray.QEmpty() ? StackFrameArray.GetLast().Second : 0;
}

void CombatBehaviorThread::Save(BGSSaveFormBuffer *apSaveGameBuffer, CombatBehaviorThread *apThread) {
    unsigned int uiStartVariableSizedValue = apSaveGameBuffer->StartVariableSizedValue();
    unsigned int uiDataSize = apSaveGameBuffer->GetDataSize();
    apThread->SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetDataSize() - uiDataSize, uiStartVariableSizedValue);
}

void CombatBehaviorThread::Load(BGSLoadFormBuffer *apLoadGameBuffer, CombatBehaviorThread *apThread) {
    unsigned int uisaveGameBufferPosition = apLoadGameBuffer->LoadVariableSizedValue();
    unsigned int uisaveGameSubBufferSize = apLoadGameBuffer->QBufferPosition();
    apThread->LoadGame(apLoadGameBuffer);
    unsigned int total = uisaveGameSubBufferSize + uisaveGameBufferPosition;
    if (apLoadGameBuffer->QBufferPosition() < total)
        apLoadGameBuffer->AdvanceBuffer(uisaveGameSubBufferSize, uisaveGameBufferPosition);
}

#ifdef BETAVERSION
void CombatBehaviorThread::DisplaySimpleDebugText(const CombatDebugText &arDebugText) const {
    const char *pValue = pCurrentNode ? pCurrentNode->GetName().QString() : 0;
    if ((Flags.QFlags() & 3) == 0 && pValue && *pValue != 0 && *pValue != 33 && eState != DESCENDING)
        pCurrentNode->DisplayDebugText(this, arDebugText);
}
#endif
