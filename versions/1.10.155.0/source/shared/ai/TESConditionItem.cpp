#include "bsmain/bspointerhandle.h"
#include "shared/ai/tescondition.h"
#include "shared/ai/tesconditiondef.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/ai/tesconditionitem.local.h"
#include "shared/ai/tesparameters.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/world/tesobjectrefr.h"

void CONDITION_ITEM_DATA::Copy(const CONDITION_ITEM_DATA &arCopyFrom) {
    pGlobal = arCopyFrom.pGlobal;
    hRunOnRef = arCopyFrom.hRunOnRef;
    uiDataID = arCopyFrom.uiDataID;
    TESParameters::Copy(arCopyFrom.FunctionData, FunctionData);
    iFlags = arCopyFrom.iFlags;
    eObject = arCopyFrom.eObject;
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

TESConditionItem::~TESConditionItem() {}

void TESConditionItem::SetObject(CONDITIONITEMOBJECT aeCheck) {
    Data.SetObject(aeCheck);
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

void TESConditionItem::Copy(const TESConditionItem *apCopy, TESForm *apOwner) {
    Data.pGlobal = apCopy->Data.pGlobal;
    Data.hRunOnRef = apCopy->Data.hRunOnRef;
    Data.uiDataID = apCopy->Data.uiDataID;
    TESParameters::Copy(apCopy->Data.FunctionData, Data.FunctionData);
    Data.SetFlags(apCopy->Data.iFlags);
    Data.SetObject(apCopy->Data.QObject());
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
