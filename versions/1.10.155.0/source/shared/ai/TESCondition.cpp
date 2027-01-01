#include "bscore/memorymanager.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tescondition.local.h"
#include "shared/ai/tesconditiondef.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ConditionCheckParams::ConditionCheckParams() {
    pActionRef = 0;
    pTargetRef = 0;
    pScopeQuest = 0;
    pScopeEvent = 0;
    pScopeActor = 0;
    pRunningPackageData = 0;
    pObjectTemplateItem = 0;
    bOutDispFailure = false;
    pExtraForms[0] = 0;
    pExtraForms[1] = 0;
    pExtraForms[2] = 0;
    pExtraForms[3] = 0;
    pExtraForms[4] = 0;
    uiExtraFormCount = 0;
}

ConditionCheckParams::ConditionCheckParams(TESObjectREFR *apActionRef) {
    pActionRef = apActionRef;
    pTargetRef = 0;
    pScopeQuest = 0;
    pScopeEvent = 0;
    pScopeActor = 0;
    pRunningPackageData = 0;
    pObjectTemplateItem = 0;
    bOutDispFailure = false;
    pExtraForms[0] = 0;
    pExtraForms[1] = 0;
    pExtraForms[2] = 0;
    pExtraForms[3] = 0;
    pExtraForms[4] = 0;
    uiExtraFormCount = 0;
}

ConditionCheckParams::ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apScopeForm) {
    pActionRef = apActionRef;
    pTargetRef = apTargetRef;
    pScopeQuest = 0;
    pScopeEvent = 0;
    pScopeActor = 0;
    pRunningPackageData = 0;
    pObjectTemplateItem = 0;
    bOutDispFailure = false;
    pExtraForms[0] = 0;
    pExtraForms[1] = 0;
    pExtraForms[2] = 0;
    pExtraForms[3] = 0;
    pExtraForms[4] = 0;
    uiExtraFormCount = 0;
    InitFromForm(apScopeForm);
}

void ConditionCheckParams::Clear() {
    pActionRef = 0;
    pTargetRef = 0;
    pScopeQuest = 0;
    pScopeEvent = 0;
    pScopeActor = 0;
    bOutDispFailure = false;
    pRunningPackageData = 0;
    pExtraForms[0] = 0;
    pExtraForms[1] = 0;
    pExtraForms[2] = 0;
    pExtraForms[3] = 0;
    pExtraForms[4] = 0;
    uiExtraFormCount = 0;
}

void ConditionCheckParams::ClearExtraForms() {
    pExtraForms[0] = 0;
    pExtraForms[1] = 0;
    pExtraForms[2] = 0;
    pExtraForms[3] = 0;
    pExtraForms[4] = 0;
    uiExtraFormCount = 0;
}

const ConditionCheckParams &ConditionCheckParams::operator=(const ConditionCheckParams &arSource) {
    pActionRef = arSource.pActionRef;
    pTargetRef = arSource.pTargetRef;
    pScopeQuest = arSource.pScopeQuest;
    pScopeEvent = arSource.pScopeEvent;
    pScopeActor = arSource.pScopeActor;
    bOutDispFailure = arSource.bOutDispFailure;
    pRunningPackageData = arSource.pRunningPackageData;
    pObjectTemplateItem = arSource.pObjectTemplateItem;
    pExtraForms[0] = arSource.pExtraForms[0];
    pExtraForms[1] = arSource.pExtraForms[1];
    pExtraForms[2] = arSource.pExtraForms[2];
    pExtraForms[3] = arSource.pExtraForms[3];
    pExtraForms[4] = arSource.pExtraForms[4];
    uiExtraFormCount = arSource.uiExtraFormCount;
    return *this;
}

void ConditionCheckParams::AddExtraForm(const TESForm *apForm) {
    if (!apForm)
        return;
    unsigned int i = uiExtraFormCount;
    if (i >= 5)
        return;
    bool bfound = false;
    unsigned int i2 = 0;
    if (i) {
        do {
            if (bfound)
                return;
            bfound = pExtraForms[i2] == apForm;
            ++i2;
        } while (i2 < i);
        if (bfound)
            return;
    }
    pExtraForms[i] = apForm;
    ++uiExtraFormCount;
}

TESCondition::TESCondition() {
    pHead = 0;
}

TESCondition::~TESCondition() {
    ClearAllConditionItems();
}

void TESCondition::Load(TESFile *apFile) {
    CHUNK_ID conditionDataTag = CIDA_ID;
    if (apFile && apFile->GetTESChunk() == conditionDataTag) {
        TESConditionItem *pCondItem = new TESConditionItem;
        pCondItem->Load(apFile);
        TESCondition *link = this;
        while (link->pHead)
            link = reinterpret_cast<TESCondition *>(link->pHead);
        link->pHead = pCondItem;
    }
}

void TESCondition::InitItem(TESForm *apOwner) {
    TESConditionItem *pitem = pHead;
    while (pitem) {
        pitem->InitItem(apOwner);
        pitem = pitem->QNext();
    }
}

void TESCondition::LoadCompact(TESFile *apFile) {
    unsigned int uicount = 0;
    apFile->GetChunkData(&uicount, 4);
    while (uicount) {
        --uicount;
        if (!apFile->NextChunk())
            break;
        if (apFile && apFile->GetTESChunk() == CIDA_ID) {
            TESConditionItem *pCondItem = new TESConditionItem;
            pCondItem->Load(apFile);
            TESCondition *link = this;
            while (link->pHead)
                link = reinterpret_cast<TESCondition *>(link->pHead);
            link->pHead = pCondItem;
        }
    }
}

void TESCondition::Copy(const TESCondition *apCopy, TESForm *apOwner) {
    ClearAllConditionItems();
    if (apCopy && apCopy->pHead) {
        TESConditionItem *pCondItem = apCopy->pHead;
        TESCondition *slot = this;
        while (pCondItem) {
            TESConditionItem *pCopyList = new TESConditionItem;
            pCopyList->Copy(pCondItem, apOwner);
            slot->pHead = pCopyList;
            pCondItem = pCondItem->QNext();
            slot = reinterpret_cast<TESCondition *>(pCopyList);
        }
    }
}

bool TESCondition::Compare(const TESCondition *apCompare) const {
    TESConditionItem *pcompitem = pHead;
    TESConditionItem *pitem = apCompare->pHead;
    bool bcompfailed = false;
    while (pitem && !bcompfailed) {
        bcompfailed = !pcompitem || pitem->Compare(pcompitem);
        if (pcompitem)
            pcompitem = pcompitem->QNext();
        pitem = pitem->QNext();
    }
    return bcompfailed || pcompitem;
}

bool ConditionItemIsTrue::operator()(const TESConditionItem &arItem, ConditionCheckParams &arParams) const {
    return arItem.IsTrue(arParams);
}

void TESCondition::RemoveConditionItem(TESConditionItem *apCondItem) {
    TESConditionItem *pitem = pHead;
    if (!pitem)
        return;
    TESCondition *previous = this;
    do {
        if (pitem == apCondItem) {
            previous->pHead = pitem->QNext();
            pitem->~TESConditionItem();
            MemoryManager::Instance().Deallocate(pitem);
            return;
        }
        previous = reinterpret_cast<TESCondition *>(pitem);
        pitem = pitem->QNext();
    } while (pitem);
}

void TESCondition::RemoveConditionItem(int aiIndex) {
    TESCondition *previous = this;
    int iindex = 0;
    for (TESConditionItem *pitem = pHead; pitem; pitem = pitem->QNext(), ++iindex) {
        if (iindex == aiIndex) {
            previous->pHead = pitem->QNext();
            pitem->~TESConditionItem();
            MemoryManager::Instance().Deallocate(pitem);
            return;
        }
        if (iindex >= aiIndex)
            return;
        previous = reinterpret_cast<TESCondition *>(pitem);
    }
}

void TESCondition::ClearAllConditionItems() {
    TESConditionItem *pitem = pHead;
    if (pitem) {
        do {
            TESConditionItem *pdel = pitem;
            pitem = pitem->QNext();
            pdel->~TESConditionItem();
            MemoryManager::Instance().Deallocate(pdel);
        } while (pitem);
        pHead = pitem;
    } else {
        pHead = 0;
    }
}

const char *TESCondition::GetComparisonConditionSymbol(ENUM_COMPARISON_CONDITION aiComp) {
    if (static_cast<unsigned int>(aiComp) <= 5)
        return ComparisonConditionSymbols[aiComp];
    return "";
}

bool TESCondition::CheckValue(ENUM_COMPARISON_CONDITION aiCondition, float afVal1, float afVal2) {
    bool bresult = true;
    switch (aiCondition) {
    case CC_EQUAL:
        bresult = afVal1 == afVal2;
        break;
    case CC_NOT_EQUAL:
        bresult = afVal1 != afVal2;
        break;
    case CC_GREATER_THAN:
        bresult = afVal1 > afVal2;
        break;
    case CC_GREATER_THAN_EQUAL:
        bresult = afVal1 >= afVal2;
        break;
    case CC_LESS_THAN:
        bresult = afVal1 < afVal2;
        break;
    case CC_LESS_THAN_EQUAL:
        bresult = afVal1 <= afVal2;
        break;
    }
    return bresult;
}
