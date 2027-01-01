#include "bscore/bstsingleton.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatbehaviortreemanager.h"
#include "game/ai/combat/combatbehaviortreenode.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#ifdef BETAVERSION
#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game/ai/combat/combatdebugtext.h"
#endif

CombatBehaviorTreeNode::CombatBehaviorTreeNode() : pParent(0), pChildArray(0), uiChildCount(0) {}

CombatBehaviorTreeNode::~CombatBehaviorTreeNode() {
    for (unsigned int i = 0; i < uiChildCount; ++i)
        delete pChildArray[i];
}

const BSFixedString &CombatBehaviorTreeNode::GetName() const {
    return Name;
}

void CombatBehaviorTreeNode::Enter(CombatBehaviorThread *apCombatBehaviorThread) const {}

void CombatBehaviorTreeNode::Exit(CombatBehaviorThread *apCombatBehaviorThread) const {}

void CombatBehaviorTreeNode::Update(CombatBehaviorThread *apThread) const {
    apThread->Ascend();
}

void CombatBehaviorTreeNode::Abort(CombatBehaviorThread *apThread) const {
    apThread->Ascend();
}

void CombatBehaviorTreeNode::SaveGame(CombatBehaviorThread *apCombatBehaviorThread, BGSSaveFormBuffer *apSaveFormBuffer) const {}

void CombatBehaviorTreeNode::LoadGame(CombatBehaviorThread *apCombatBehaviorThread, BGSLoadFormBuffer *apLoadFormBuffer) const {}

bool CombatBehaviorTreeNode::Validate(const CombatBehaviorTreeNode *apCombatBehaviorTreeNode) const {
    return true;
}

void CombatBehaviorTreeNode::SetParent(CombatBehaviorTreeNode *apParent) {
    pParent = apParent;
}

CombatBehaviorTreeNode *CombatBehaviorTreeNode::FindChild(const BSFixedString &arID) const {
    unsigned int i = uiChildCount;
    unsigned int index = 0;
    if (i) {
        CombatBehaviorTreeNode **items = pChildArray;
        CombatBehaviorTreeNode **item = items;
        do {
            if (operator==((*item)->Name, arID)) {
                if (index != 0xFFFFFFFF)
                    return items[index];
                return 0;
            }
            ++index;
            ++item;
        } while (index < i);
    }
    return 0;
}

unsigned int CombatBehaviorTreeNode::FindChildIndex(const BSFixedString &arID) const {
    for (unsigned int i = 0; i < uiChildCount; ++i) {
        if (pChildArray[i]->Name == arID)
            return i;
    }
    return 0xFFFFFFFF;
}

#ifdef BETAVERSION
void CombatBehaviorTreeNode::DisplayDebugText(const CombatBehaviorThread *apThread, const CombatDebugText &arDebugText) const {
    const char *pString = GetName().QString();
    if (pString && strlen(pString) != 0)
        arDebugText.PrintLine("%s", pString);
}
#endif

bool CombatBehaviorTreeRootNode::Validate(const CombatBehaviorTreeNode *apNode) const {
    return apNode->QChildCount() == 1 && !apNode->QParent();
}

void CombatBehaviorTreeRootNode::SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const {}

void CombatBehaviorTreeLinkNode::Enter(CombatBehaviorThread *apThread) const {
    const CombatBehaviorTree *pBehaviorTree = apThread->QController()->QCombatController()->GetBehaviorTree(LinkName);
    if (pBehaviorTree && pBehaviorTree->QRoot()) {
        apThread->Descend(pBehaviorTree->QRoot());
    } else {
        apThread->SetStatus(CombatBehaviorThread::FAILED);
        apThread->Ascend();
    }
}

bool CombatBehaviorTreeLinkNode::Validate(const CombatBehaviorTreeNode *apNode) const {
    bool bvalid = true;
    if (apNode->QChildCount())
        bvalid = false;
    if (!BSTSingletonImplicit<CombatBehaviorTreeManager>::QInstance().FindTree(LinkName))
        bvalid = false;
    return bvalid;
}

const BSFixedString &CombatBehaviorTreeWrapperNode::GetName() const {
    return pNode->GetName();
}

void CombatBehaviorTreeWrapperNode::Enter(CombatBehaviorThread *apThread) const {
    pNode->Enter(apThread);
}

void CombatBehaviorTreeWrapperNode::Exit(CombatBehaviorThread *apThread) const {
    pNode->Exit(apThread);
}

void CombatBehaviorTreeWrapperNode::Update(CombatBehaviorThread *apThread) const {
    pNode->Update(apThread);
}

void CombatBehaviorTreeWrapperNode::Abort(CombatBehaviorThread *apThread) const {
    pNode->Abort(apThread);
}

void CombatBehaviorTreeWrapperNode::SaveGame(CombatBehaviorThread *apThread, BGSSaveFormBuffer *apSaveGameBuffer) const {
    pNode->SaveGame(apThread, apSaveGameBuffer);
}

void CombatBehaviorTreeWrapperNode::LoadGame(CombatBehaviorThread *apThread, BGSLoadFormBuffer *apLoadGameBuffer) const {
    pNode->LoadGame(apThread, apLoadGameBuffer);
}

#ifdef BETAVERSION
void CombatBehaviorTreeWrapperNode::DisplayDebugText(const CombatBehaviorThread *apThread, const CombatDebugText &arDebugText) const {
    pNode->DisplayDebugText(apThread, arDebugText);
}
#endif

bool CombatBehaviorTreeWrapperNode::Validate(const CombatBehaviorTreeNode *apNode) const {
    return pNode->Validate(apNode);
}

void CombatBehaviorTreeRootNode::Abort(CombatBehaviorThread *apThread) const {
    Update(apThread);
}
