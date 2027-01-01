#include "bscore/bssimplelist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesreactionform.h"
#include "shared/sharedenums.h"

TESReactionForm::TESReactionForm() : m_cGroupFormType(14) {}

TESReactionForm::~TESReactionForm() {
    FreeReactionList();
}

void TESReactionForm::InitializeDataComponent() {
    m_cGroupFormType = 14;
}

void TESReactionForm::ClearDataComponent() {
    FreeReactionList();
}

int TESReactionForm::GetLowestReaction(TESForm **retForm, bool (*apfnFilter)(TESForm *, __int64), __int64 aiFilterData) {
    int retVal = 0x7FFFFFFF;
    for (BSSimpleList<GROUP_REACTION *> *pList = GetReactionList(); pList; pList = pList->GetNext()) {
        GROUP_REACTION *fr = pList->GetItem();
        if (!fr)
            break;
        if (!apfnFilter || apfnFilter(fr->pForm, aiFilterData)) {
            if (fr->iReaction < retVal) {
                retVal = fr->iReaction;
                if (retForm)
                    *retForm = fr->pForm;
            }
        }
    }
    if (retVal == 0x7FFFFFFF)
        return 0;
    return retVal;
}

int TESReactionForm::GetHighestReaction(TESForm **retForm, bool (*apfnFilter)(TESForm *, __int64), __int64 aiFilterData) {
    int retVal = -2147483648;
    for (BSSimpleList<GROUP_REACTION *> *pList = GetReactionList(); pList; pList = pList->GetNext()) {
        GROUP_REACTION *fr = pList->GetItem();
        if (!fr)
            break;
        if (!apfnFilter || apfnFilter(fr->pForm, aiFilterData)) {
            if (fr->iReaction > retVal) {
                retVal = fr->iReaction;
                if (retForm)
                    *retForm = fr->pForm;
            }
        }
    }
    if (retVal != -2147483648)
        return retVal;
    return 0;
}

int TESReactionForm::GetReaction(TESForm *apForm) {
    if (apForm) {
        BSSimpleList<GROUP_REACTION *> *pSimpleList = &m_reactionList;
        for (BSSimpleList<GROUP_REACTION *> *pSimpleList2 = pSimpleList; pSimpleList2; pSimpleList2 = pSimpleList2->GetNext()) {
            if (!pSimpleList2->GetItem())
                break;
            if (pSimpleList2->GetItem()->pForm == apForm)
                return pSimpleList2->GetItem()->iReaction;
        }
    }
    return 0;
}

FIGHT_REACTION TESReactionForm::GetFactionCombatRelation(TESForm *apForm) {
    if (apForm) {
        BSSimpleList<GROUP_REACTION *> *pSimpleList = &m_reactionList;
        for (BSSimpleList<GROUP_REACTION *> *pSimpleList2 = pSimpleList; pSimpleList2; pSimpleList2 = pSimpleList2->GetNext()) {
            if (!pSimpleList2->GetItem())
                break;
            if (pSimpleList2->GetItem()->pForm == apForm)
                return static_cast<FIGHT_REACTION>(pSimpleList2->GetItem()->iFightReaction);
        }
    }
    return FIGHT_REACTION_NEUTRAL;
}
