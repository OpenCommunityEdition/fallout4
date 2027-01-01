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
