#include "bscore/memorymanager.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tescondition.local.h"
#include "shared/ai/tesconditiondef.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/world/tesobjectrefr.h"

ConditionCheckParams::ConditionCheckParams() : pActionRef(0), pTargetRef(0), pScopeQuest(0), pScopeEvent(0), pScopeActor(0),
                                           pRunningPackageData(0), pObjectTemplateItem(0), bOutDispFailure(false) {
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

TESCondition::TESCondition() : pHead(0) {}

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
    for (TESConditionItem *pHead2 = pHead; pHead2; pHead2 = pHead2->QNext())
        pHead2->InitItem(apOwner);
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

bool TESCondition::IsTrue(ConditionCheckParams &aParamData) const {
    ConditionItemIsTrue kConditionItemIsTrue;
    return IsTrue(aParamData, kConditionItemIsTrue);
}

bool TESCondition::MoveConditionItem(TESConditionItem *apCondItem, bool abDown) {
    bool bResult = false;
    TESConditionItem *pitem = GetConditions();
    TESConditionItem *plastLastItem = 0;
    TESConditionItem *plastItem = 0;
    while (pitem && pitem != apCondItem) {
        plastItem = plastLastItem;
        plastLastItem = pitem;
        pitem = pitem->QNext();
    }
    if (pitem) {
        if (abDown) {
            TESConditionItem *pnext = pitem->QNext();
            if (pnext) {
                TESConditionItem *pAfter = pnext->QNext();
                if (!plastLastItem)
                    pHead = pnext;
                else
                    plastLastItem->SetNext(pnext);
                pitem->QNext()->SetNext(pitem);
                pitem->SetNext(pAfter);
                bResult = true;
            }
        } else if (plastLastItem) {
            if (plastItem)
                plastItem->SetNext(pitem);
            else
                pHead = pitem;
            TESConditionItem *pNext = pitem->QNext();
            pitem->SetNext(plastLastItem);
            plastLastItem->SetNext(pNext);
            bResult = true;
        }
    }
    return bResult;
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
