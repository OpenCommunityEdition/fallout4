#pragma once
#include "bscore/bscoretypes.h"

class Actor;
class ActorKnowledge;
class IAIWorldLocation;
class PackageTarget;
class TESForm;
class TESObjectREFR;
class TESQuest;
template <class T> class NiPointer;
namespace GuardUtils { struct CheckSuspicionsVsFormList; struct FindActorToWarn; }

namespace GuardUtils {

struct CheckSuspicionsVsFormList {
private:
    CheckSuspicionsVsFormList(const GuardUtils::CheckSuspicionsVsFormList & arActor);
public:
    CheckSuspicionsVsFormList(Actor & arActor);
    BSContainer::ForEachResult operator()(TESForm * apForm);
private:
    GuardUtils::CheckSuspicionsVsFormList & operator=(const GuardUtils::CheckSuspicionsVsFormList &);
public:
    Actor & rActor;  // 0x0
    bool bSuspicious;  // 0x8
};

struct FindActorToWarn {
private:
    FindActorToWarn(const GuardUtils::FindActorToWarn &);
public:
    FindActorToWarn(Actor & arActor, TESQuest * apQuest, TESObjectREFR * apGuardedRef, PackageTarget * apSuspiciousOf, Actor * apActorAlreadyBeingWarned, const IAIWorldLocation * apWarnLocation, const IAIWorldLocation * apWarnAttackLocation, const IAIWorldLocation * apAttackLocation);
    BSContainer::ForEachResult operator()(unsigned int, const NiPointer<ActorKnowledge> &);
    bool CheckSuspicions(Actor * apSuspect);
    Actor * QActorToWarn() const { return pActorToWarn; }
private:
    GuardUtils::FindActorToWarn & operator=(const GuardUtils::FindActorToWarn &);
    TESObjectREFR * pGuardedRef;  // 0x0
    Actor & rActor;  // 0x8
    TESQuest * pQuest;  // 0x10
    Actor * pActorToWarn;  // 0x18
    Actor * pActorAlreadyBeingWarned;  // 0x20
    PackageTarget * pSuspiciousOf;  // 0x28
    bool bOwned;  // 0x30
    float fAlreadyWarningActorRadius2;  // 0x34
    const IAIWorldLocation * pWarnLocation;  // 0x38
    const IAIWorldLocation * pWarnAttackLocation;  // 0x40
    const IAIWorldLocation * pAttackLocation;  // 0x48
};

}  // namespace GuardUtils
