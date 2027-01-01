#include "shared/ai/tescondition.h"
#include "shared/ai/tescondition.local.h"
#include "shared/ai/tesconditiondef.h"
#include "shared/ai/tesconditionitem.h"

bool ConditionItemIsTrue::operator()(const TESConditionItem &arItem, ConditionCheckParams &arParams) const {
    return arItem.IsTrue(arParams);
}

const char *TESCondition::GetComparisonConditionSymbol(ENUM_COMPARISON_CONDITION aiComp) {
    if (static_cast<unsigned int>(aiComp) <= 5)
        return ComparisonConditionSymbols[aiComp];
    return "";
}
