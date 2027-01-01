#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstobjectarena.h"
#include "bssystem/bsfixedstring.h"

class BSFixedString;
class BShkbAnimationGraph;
class BoundAnimationData;
class ClipGeneratorData;
class hkbCharacter;
struct BSTObjectArenaScrapAlloc;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationSystemUtils { struct GetAnimCharacterFunctor; struct GetMotionStateFunctor; struct GetNameFunctor; struct UtilsClipData; template <class T> struct SetGraphVariableFunctor; }

namespace AnimationSystemUtils {

struct UtilsClipData {
    UtilsClipData(const AnimationSystemUtils::UtilsClipData & arCopy);
    UtilsClipData(const ClipGeneratorData * apClipData, const BoundAnimationData * apAnimData, float afPlaybackSpeed, float afMotionWeight, float afCurrentTime);
    UtilsClipData(const ClipGeneratorData * apClipData, const BoundAnimationData * apAnimData);
    UtilsClipData();
    AnimationSystemUtils::UtilsClipData & operator=(const AnimationSystemUtils::UtilsClipData & arCopy);
    ~UtilsClipData();
    const ClipGeneratorData * pClipData;  // 0x0
    const BoundAnimationData * pAnimData;  // 0x8
    float fPlaybackSpeed;  // 0x10
    float fMotionWeight;  // 0x14
    float fCurrentTime;  // 0x18
};

struct ActiveSyncInfo {
    ActiveSyncInfo();
    BSTObjectArena<BSTTuple<BSFixedString, float>, BSTObjectArenaScrapAlloc, 32> SyncPointA;  // 0x0
    float fCurrentTime;  // 0x40
    float fTimeMultiplier;  // 0x44
    float fDuration;  // 0x48
};

struct SyncFromTargetFunctor {
    SyncFromTargetFunctor();
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
    bool bSuccess;  // 0x0
};

struct GetAnimCharacterFunctor {
private:
    GetAnimCharacterFunctor(const AnimationSystemUtils::GetAnimCharacterFunctor &);
public:
    GetAnimCharacterFunctor();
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
    GetMotionStateFunctor(BSFixedString & arMotionState);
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
    GetNameFunctor(BSFixedString & arProjectName);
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
    SetGraphVariableFunctor(const BSFixedString & arVariableName, const T & arVariable);
    BSContainer::ForEachResult operator()(BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> & aspGraph);
private:
    AnimationSystemUtils::SetGraphVariableFunctor<T> & operator=(const AnimationSystemUtils::SetGraphVariableFunctor<T> &);
public:
    const BSFixedString VariableName;
    T Variable;
    bool bSuccessful;
};

}  // namespace AnimationSystemUtils
