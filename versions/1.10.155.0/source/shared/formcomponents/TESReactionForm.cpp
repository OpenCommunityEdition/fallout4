#include "bscore/bssimplelist.h"
#include "bscore/memorycontexttracker.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadstructs.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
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

void TESReactionForm::SetFightReaction(TESForm *apForm, int aiFightReaction) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, "..\\Shared\\FormComponents\\TESReactionForm.cpp", 1319);
    if (apForm) {
        bool bfound = false;
        for (BSSimpleList<GROUP_REACTION *> *plist = GetReactionList(); plist && plist->GetItem(); plist = plist->GetNext()) {
            GROUP_REACTION *preaction = plist->GetItem();
            if (preaction->pForm == apForm) {
                preaction->iFightReaction = aiFightReaction;
                bfound = true;
                break;
            }
        }
        if (!bfound && aiFightReaction) {
            GROUP_REACTION *preaction = new GROUP_REACTION;
            preaction->pForm = apForm;
            preaction->iReaction = 0;
            preaction->iFightReaction = aiFightReaction;
            m_reactionList.AddTail(preaction);
        }
    }
}

void TESReactionForm::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(4)) {
        unsigned int isaveGameBufferPos = 0;
        unsigned int isaveGameCount = apSaveGameBuffer->StartVariableSizedValue();
        for (BSSimpleList<GROUP_REACTION *> *plist = &m_reactionList; plist; plist = plist->GetNext()) {
            GROUP_REACTION *preaction = plist->GetItem();
            if (preaction) {
                apSaveGameBuffer->SaveFormID(preaction->pForm, 0);
                apSaveGameBuffer->SaveData(&preaction->iReaction, 4, 0);
                apSaveGameBuffer->SaveData(&preaction->iFightReaction, 4, 0);
                ++isaveGameBufferPos;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(isaveGameBufferPos, isaveGameCount);
    }
}
