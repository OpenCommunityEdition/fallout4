#include "bscore/memorymanager.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tesconditiondef.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/ai/tesconditionitem.local.h"
#include "shared/ai/tesparameters.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/world/tesobjectrefr.h"

FUNCTION_DATA::~FUNCTION_DATA() {
    unsigned int uiparams = TESParameters::GetParamCount(*this);
    if (uiparams > 2)
        uiparams = 2;
    unsigned int i = 0;
    if (uiparams) {
        void **pData = &pParam[0];
        do {
            if (*pData && TESParameters::GetParamIsString(*this, i)) {
                BSFixedString *pstring = static_cast<BSFixedString *>(*pData);
                if (pstring) {
                    pstring->~BSFixedString();
                    MemoryManager::Instance().Deallocate(pstring);
                }
                *pData = 0;
            }
            ++i;
            ++pData;
        } while (i < uiparams);
    }
}

bool CONDITION_ITEM_DATA::Compare(const CONDITION_ITEM_DATA &arCompare) const {
    bool different = false;
    if (iFlags != arCompare.iFlags || pGlobal != arCompare.pGlobal || eObject != arCompare.eObject || hRunOnRef != arCompare.hRunOnRef
        || uiDataID != arCompare.uiDataID || TESParameters::Compare(arCompare.FunctionData, FunctionData))
        different = true;
    return different;
}

BGSKeyword *CONDITION_ITEM_DATA::GetLinkedKeyword() const {
    BGSKeyword *pkey = 0;
    if (eObject == 4) {
        TESForm *pform = TESForm::GetFormByNumericID(uiDataID);
        if (pform && pform->GetFormTypeAsChar() == 4)
            pkey = static_cast<BGSKeyword *>(pform);
    }
    return pkey;
}

TESConditionItem::~TESConditionItem() {
}

void TESConditionItem::SetObject(CONDITIONITEMOBJECT aeCheck) {
    Data.SetObject(aeCheck);
}

float TESConditionItem::GetComparisonValue() const {
    int f = Data.iFlags;
    if (static_cast<unsigned char>(static_cast<unsigned int>(static_cast<unsigned int>(f) >> 2)) & 1) {
        TESGlobal *pGlobal = Data.pGlobal;
        if (pGlobal)
            return pGlobal->GetValue();
        return 0.0f;
    }
    return Data.fValue;
}

void TESConditionItem::SetComparisonCondition(ENUM_COMPARISON_CONDITION aiCond) {
    ENUM_COMPARISON_CONDITION val = CC_EQUAL;
    ENUM_COMPARISON_CONDITION check = aiCond;
    if (static_cast<unsigned int>(check) > 5)
        check = val;
    unsigned char mask = check & 0x1F;
    unsigned char shifted = mask << 5;
    Data.SetFlags(Data.iFlags & 0x1F | shifted);
}

bool TESConditionItem::IsTrue(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef) const {
    ConditionCheckParams paramdata(apActionRef, apTargetRef, 0);
    return const_cast<TESConditionItem *>(this)->IsTrue(paramdata);
}

namespace {

FUNCTION_DATA_SAVE::FUNCTION_DATA_SAVE() : iFunction(0) {
    pParamA[0] = 0;
    pParamA[1] = 0;
}

PersistConditionItem::PersistConditionItem() {}

}  // namespace
