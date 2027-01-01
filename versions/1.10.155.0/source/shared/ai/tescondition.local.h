#pragma once

class TESConditionItem;
struct ConditionCheckParams;

struct ConditionItemIsTrue {
    bool operator()(const TESConditionItem & arItem, ConditionCheckParams & arParams) const;
};
