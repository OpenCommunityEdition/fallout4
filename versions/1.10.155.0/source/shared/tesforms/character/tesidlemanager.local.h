#pragma once
#include "bscore/bscoretypes.h"

class TESConditionItem;
class TESIdleForm;
class TESObjectREFR;
struct ConditionCheckParams;
struct ConditionItemIsTrueForActivateObjectCheck;
struct EVENT_COLLECT_FILTER;
template <class T> class BSScrapArray;

struct ConditionItemIsTrueForActivateObjectCheck {
private:
    ConditionItemIsTrueForActivateObjectCheck(const ConditionItemIsTrueForActivateObjectCheck &apFilter);
public:
    ConditionItemIsTrueForActivateObjectCheck(const EVENT_COLLECT_FILTER *apFilter);
    bool operator()(const TESConditionItem &arItem, ConditionCheckParams &arParams) const;
private:
    ConditionItemIsTrueForActivateObjectCheck &operator=(const ConditionItemIsTrueForActivateObjectCheck &);
    const EVENT_COLLECT_FILTER *pFilter;
};

namespace {

class ObjectEventFinder {
    ObjectEventFinder(const ObjectEventFinder &);
public:
    ObjectEventFinder(const TESObjectREFR *, const TESObjectREFR *, BSScrapArray<const TESIdleForm *> &, const EVENT_COLLECT_FILTER *,
                      const bool);
    BSContainer::ForEachResult operator()(const TESIdleForm *) const;
    bool QSuccess() const;
private:
    ObjectEventFinder &operator=(const ObjectEventFinder &);
    const TESObjectREFR *pTestActionRef;
    const TESObjectREFR *pTestActivatedRef;
    BSScrapArray<const TESIdleForm *> &rOutArray;
    const EVENT_COLLECT_FILTER *pFilter;
    const bool bIgnoreConditionsC;
    bool bSuccess;
};

}
