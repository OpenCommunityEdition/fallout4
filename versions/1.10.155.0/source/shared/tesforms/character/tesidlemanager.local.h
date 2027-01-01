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
    ConditionItemIsTrueForActivateObjectCheck(const ConditionItemIsTrueForActivateObjectCheck & apFilter);
public:
    ConditionItemIsTrueForActivateObjectCheck(const EVENT_COLLECT_FILTER * apFilter);
    bool operator()(const TESConditionItem & arItem, ConditionCheckParams & arParams) const;
private:
    ConditionItemIsTrueForActivateObjectCheck & operator=(const ConditionItemIsTrueForActivateObjectCheck &);
    const EVENT_COLLECT_FILTER * pFilter;  // 0x0
};

namespace `anonymous-namespace' {

class ObjectEventFinder {
    ObjectEventFinder(const `anonymous-namespace'::ObjectEventFinder &);
public:
    ObjectEventFinder(const TESObjectREFR *, const TESObjectREFR *, BSScrapArray<const TESIdleForm *> &, const EVENT_COLLECT_FILTER *, const bool);
    BSContainer::ForEachResult operator()(const TESIdleForm *) const;
    bool QSuccess() const;
private:
    `anonymous-namespace'::ObjectEventFinder & operator=(const `anonymous-namespace'::ObjectEventFinder &);
    const TESObjectREFR * pTestActionRef;  // 0x0
    const TESObjectREFR * pTestActivatedRef;  // 0x8
    BSScrapArray<const TESIdleForm *> & rOutArray;  // 0x10
    const EVENT_COLLECT_FILTER * pFilter;  // 0x18
    const bool bIgnoreConditionsC;  // 0x20
    bool bSuccess;  // 0x21
};

}  // namespace `anonymous-namespace'
