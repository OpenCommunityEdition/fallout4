#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class BGSInventoryItem;
class BGSPackageDataObjectList;
class IAIWorldLocation;
class PackageTarget;
class TESBoundObject;
class TESObjectREFR;
class ValidateAndAddToObjectListFunctor;

namespace `anonymous-namespace' {

struct FindEvalContext {
    FindEvalContext(Actor &, PackageTarget &, BGSPackageDataObjectList &, bool, bool, const IAIWorldLocation &);
private:
    `anonymous-namespace'::FindEvalContext & operator=(const `anonymous-namespace'::FindEvalContext &);
public:
    Actor & rActor;  // 0x0
    PackageTarget & rPackageTarget;  // 0x8
    BGSPackageDataObjectList & rObjectList;  // 0x10
    bool bSearchContainer;  // 0x18
    bool UseOwnedOnly;  // 0x19
    const IAIWorldLocation & rLocation;  // 0x20
};

}  // namespace `anonymous-namespace'

class ValidateAndAddToObjectListFunctor {
    ValidateAndAddToObjectListFunctor(const ValidateAndAddToObjectListFunctor & arContext);
public:
    ValidateAndAddToObjectListFunctor(const Actor & arActor, TESObjectREFR * apCandidateRef, PackageTarget & arPackTarget, BGSPackageDataObjectList & arObjectList);
    ValidateAndAddToObjectListFunctor(const `anonymous-namespace'::FindEvalContext & arContext);
    BSContainer::ForEachResult operator()(const BGSInventoryItem & arItem);
    bool ValidateAndAddToObjectList(TESBoundObject * apObj, bool abWorn);
    void SetStopAfterFirstFind(bool abSetting);
private:
    ValidateAndAddToObjectListFunctor & operator=(const ValidateAndAddToObjectListFunctor &);
    const Actor & rActor;  // 0x0
    TESObjectREFR * pCandidateRef;  // 0x8
    PackageTarget & rPackTarget;  // 0x10
    BGSPackageDataObjectList & rObjectList;  // 0x18
    bool bStopAfterFirstFind;  // 0x20
};
