#pragma once
#include "bsanimation/bshkbanimationgraph.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class BoundAnimationData;
class ClipGeneratorData;
class hkbCharacter;
namespace AnimationSystemUtils { struct GetAnimCharacterFunctor; struct GetMotionStateFunctor; struct GetNameFunctor; struct UtilsClipData; template <class T> struct SetGraphVariableFunctor; }

namespace AnimationSystemUtils {

struct UtilsClipData {
    UtilsClipData(const AnimationSystemUtils::UtilsClipData & arCopy);
    UtilsClipData(const ClipGeneratorData * apClipData, const BoundAnimationData * apAnimData, float afPlaybackSpeed, float afMotionWeight, float afCurrentTime);
    UtilsClipData(const ClipGeneratorData * apClipData, const BoundAnimationData * apAnimData);
    UtilsClipData();
    AnimationSystemUtils::UtilsClipData & operator=(const AnimationSystemUtils::UtilsClipData & arCopy);
    ~UtilsClipData();

    template <class Functor>
    void ForEachEvent(const Functor &arfunctor) const {
        if (pClipData)
            pClipData->ForEachEvent(arfunctor);
        if (pAnimData)
            pAnimData->ForEachEvent(arfunctor);
    }

    const ClipGeneratorData * pClipData;  // 0x0
    const BoundAnimationData * pAnimData;  // 0x8
    float fPlaybackSpeed;  // 0x10
    float fMotionWeight;  // 0x14
    float fCurrentTime;  // 0x18
};

struct ActiveSyncInfo {
    ActiveSyncInfo() : fCurrentTime(0.0f), fTimeMultiplier(1.0f), fDuration(-1.0f) {}
    BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> SyncPointA;  // 0x0
    float fCurrentTime;  // 0x40
    float fTimeMultiplier;  // 0x44
    float fDuration;  // 0x48
};

struct SyncFromTargetFunctor {
    SyncFromTargetFunctor() : bSuccess(false) {}
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
    bool bSuccess;  // 0x0
};

struct GetAnimCharacterFunctor {
private:
    GetAnimCharacterFunctor(const AnimationSystemUtils::GetAnimCharacterFunctor &);
public:
    GetAnimCharacterFunctor() : pCharacterC(0) {}
    BSContainer::ForEachResult operator()(const BShkbAnimationGraph & arGraph);
private:
    AnimationSystemUtils::GetAnimCharacterFunctor & operator=(const AnimationSystemUtils::GetAnimCharacterFunctor &);
public:
    const hkbCharacter * pCharacterC;  // 0x0
};

struct GetMotionStateFunctor {
private:
    GetMotionStateFunctor(const AnimationSystemUtils::GetMotionStateFunctor & arMotionState);
public:
    GetMotionStateFunctor(BSFixedString &arMotionState) : rMotionState(arMotionState), bSuccessful(false) {}
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph) const;
private:
    AnimationSystemUtils::GetMotionStateFunctor & operator=(const AnimationSystemUtils::GetMotionStateFunctor &);
public:
    BSFixedString & rMotionState;  // 0x0
    bool bSuccessful;  // 0x8
};

struct GetNameFunctor {
private:
    GetNameFunctor(const AnimationSystemUtils::GetNameFunctor & arProjectName);
public:
    GetNameFunctor(BSFixedString &arProjectName) : rProjectName(arProjectName) {}
    void operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph) const;
private:
    AnimationSystemUtils::GetNameFunctor & operator=(const AnimationSystemUtils::GetNameFunctor &);
public:
    BSFixedString & rProjectName;  // 0x0
};

template <class T>
struct SetGraphVariableFunctor {
private:
    SetGraphVariableFunctor(const AnimationSystemUtils::SetGraphVariableFunctor<T> &);
public:
    SetGraphVariableFunctor(const BSFixedString &arVariableName, const T &arVariable)
        : VariableName(arVariableName), Variable(arVariable), bSuccessful(true) {}

    BSContainer::ForEachResult operator()(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> &aspGraph) {
        if (aspGraph)
            bSuccessful = aspGraph->SetVariable(VariableName, Variable) || bSuccessful;
        return BSContainer::Continue;
    }
private:
    AnimationSystemUtils::SetGraphVariableFunctor<T> & operator=(const AnimationSystemUtils::SetGraphVariableFunctor<T> &);
public:
    const BSFixedString VariableName;
    T Variable;
    bool bSuccessful;
};

}  // namespace AnimationSystemUtils
