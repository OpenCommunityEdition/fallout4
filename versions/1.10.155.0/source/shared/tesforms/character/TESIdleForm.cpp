#include "bscore/bsstring.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Character\\TESIdleForm.cpp"
namespace BSRandom { int Int(int, int); }

TESIdleForm::TESIdleForm() {
    SetFormType(IDLE_ID);
    pChildIdles = 0;
    TESIdleForm::InitializeData();
}

bool TESIdleForm::InitParents(bool abForcePrevOnNext) {
    AutoMemContext tempMemContext(MC_GAME_FORMS, true, BS_FILE, 385);
    bool bretval = true;
    TESIdleForm *pparent = GetParentIdle();
    TESIdleForm *pprev = pPrevIdle;
    if (GetLooseIdle()) {
        NiFormArray *parray = TESIdleManager::QInstance().GetLooseIdleArray(this);
        if (!parray) {
            TESIdleManager::QInstance().AddIdleAnimRoot(this);
            parray = TESIdleManager::QInstance().GetLooseIdleArray(this);
        }
        if (parray)
            parray->InsertFormAt(parray->GetSize(), this);
        else
            bretval = false;
        return bretval;
    }
    unsigned int iindex = 0;
    if (pparent) {
        NiFormArray *array = pparent->CreateChildArray();
        if (array) {
            if (pprev) {
                unsigned int iprevindex = array->GetIndexForForm(pprev);
                if (iprevindex != 0xFFFFFFFF)
                    ++iprevindex;
                iindex = iprevindex;
            }
            if (iindex == 0xFFFFFFFF || CheckFormFlags(0x20))
                iindex = array->GetSize() + 1;
            array->InsertFormAt(iindex, this);
            FixNextIdles(array);
            if (abForcePrevOnNext) {
                TESIdleForm *pnextidle = static_cast<TESIdleForm *>(array->GetFormAt(iindex + 1));
                if (pnextidle)
                    pnextidle->SetPrevIdle(this);
            }
        }
    }
    return true;
}

bool TESIdleForm::CheckIdleEvent() const {
    return AnimEventName.QLength() != 0;
}

TESIdleForm *TESIdleForm::GetChildIdleToPlay(ConditionCheckParams &arParamData, BSTSmallArray<IDLE_REPLAY_DELAY, 1> *apReplayDelayA) {
    TESIdleForm *pgoodChild = 0;
    NiFormArray *pFormArray = pChildIdles;
    if (pFormArray) {
        unsigned int i = pFormArray->GetSize();
        if (i) {
            unsigned int uiretval = 0;
            do {
                NiFormArray *pOtherFormArray = pChildIdles;
                if (pOtherFormArray) {
                    TESIdleForm *pretidle = static_cast<TESIdleForm *>(pOtherFormArray->GetFormAt(uiretval));
                    if (pretidle) {
                        pgoodChild = pretidle->GetIdleToPlay(arParamData, apReplayDelayA);
                        if (pgoodChild)
                            break;
                    }
                }
                ++uiretval;
            } while (uiretval < i);
        }
    }
    return pgoodChild;
}

unsigned int TESIdleForm::GetChildCount() const {
    if (pChildIdles)
        return pChildIdles->GetSize();
    return 0;
}

TESIdleForm *TESIdleForm::GetChildByIndex(unsigned int auiIndex) {
    if (pChildIdles)
        return static_cast<TESIdleForm *>(pChildIdles->GetFormAt(auiIndex));
    return 0;
}

const TESIdleForm *TESIdleForm::GetChildByIndex(unsigned int auiIndex) const {
    if (pChildIdles)
        return static_cast<const TESIdleForm *>(pChildIdles->GetFormAt(auiIndex));
    return 0;
}

unsigned int TESIdleForm::GetIndexForChild(TESIdleForm *apChild) {
    if (pChildIdles)
        return pChildIdles->GetIndexForForm(apChild);
    return 0xFFFFFFFF;
}

void TESIdleForm::InsertChildAtIndex(unsigned int aiIndex, TESIdleForm *apNewChild) {
    if (apNewChild) {
        if (!pChildIdles)
            pChildIdles = new NiFormArray;
        if (aiIndex == 0xFFFFFFFF)
            aiIndex = pChildIdles->GetSize() + 1;
        apNewChild->SetParentIdle(this);
        apNewChild->SetPrevIdle(static_cast<TESIdleForm *>(aiIndex ? pChildIdles ? pChildIdles->GetFormAt(aiIndex - 1) : 0 : 0));
        TESIdleForm *pretidle = static_cast<TESIdleForm *>(pChildIdles ? pChildIdles->GetFormAt(aiIndex) : 0);
        if (pretidle)
            pretidle->SetPrevIdle(apNewChild);
        pChildIdles->InsertFormAt(aiIndex, apNewChild);
    }
}

void TESIdleForm::RemoveChild(TESIdleForm *apChild) {
    if (apChild && pChildIdles)
        RemoveChildAtIndex(pChildIdles->GetIndexForForm(apChild));
}

bool TESIdleForm::ContainsChild(TESIdleForm *apChild) {
    if (apChild) {
        if (apChild == this)
            return true;
        unsigned int i = 0;
        if (pChildIdles)
            i = pChildIdles->GetSize();
        for (unsigned int uiretval = 0; uiretval < i; ++uiretval) {
            if (pChildIdles) {
                TESIdleForm *pretidle = static_cast<TESIdleForm *>(pChildIdles->GetFormAt(uiretval));
                if (pretidle && pretidle->ContainsChild(apChild))
                    return true;
            }
        }
        return false;
    }
    return false;
}

unsigned char TESIdleForm::GetLoops() const {
    if (data.cLoopMin != 0 && data.cLoopMax != 0) {
        if (data.cLoopMin == 255)
            return 255;
        if (data.cLoopMax > data.cLoopMin)
            return BSRandom::Int(data.cLoopMin, data.cLoopMax);
        return data.cLoopMax;
    }
    return 0;
}
