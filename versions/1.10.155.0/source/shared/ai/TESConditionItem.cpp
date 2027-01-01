#include "bsmain/bspointerhandle.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/ai/tesconditionitem.local.h"

void TESConditionItem::SetObject(CONDITIONITEMOBJECT aeCheck) {
    Data.SetObject(aeCheck);
}

namespace {

FUNCTION_DATA_SAVE::FUNCTION_DATA_SAVE() : iFunction(0) {
    pParamA[0] = 0;
    pParamA[1] = 0;
}

PersistConditionItem::PersistConditionItem() {}

}  // namespace
