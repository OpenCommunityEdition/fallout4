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

namespace {

struct FindEvalContext {
    FindEvalContext(Actor &, PackageTarget &, BGSPackageDataObjectList &, bool, bool, const IAIWorldLocation &);
private:
    FindEvalContext & operator=(const FindEvalContext &);
public:
    Actor & rActor;  // 0x0
    PackageTarget & rPackageTarget;  // 0x8
    BGSPackageDataObjectList & rObjectList;  // 0x10
    bool bSearchContainer;  // 0x18
    bool UseOwnedOnly;  // 0x19
    const IAIWorldLocation & rLocation;  // 0x20
};

}  // namespace

class ValidateAndAddToObjectListFunctor {
    ValidateAndAddToObjectListFunctor(const ValidateAndAddToObjectListFunctor & arContext);
public:
    ValidateAndAddToObjectListFunctor(const Actor & arActor, TESObjectREFR * apCandidateRef, PackageTarget & arPackTarget, BGSPackageDataObjectList & arObjectList);
    ValidateAndAddToObjectListFunctor(const FindEvalContext & arContext);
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
