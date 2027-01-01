#pragma once
#include "bsanimation/bsanimationgraphvisitation.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/physics/physics/extensions/charactercontrol/statemachine/hknpcharacterstate.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/sharedenums.h"

class Actor;
class BGSSynchronizedAnimationInstance;
class BSFixedString;
class BSTArrayHeapAllocator;
class BSTransformDeltaEvent;
class BShkbAnimationGraph;
class SyncData;
class TESObjectREFR;
class hkbContext;
class hkbNode;
struct BGSBehaviorRootData;
struct ChangeRegistrationForTransformDelta;
struct CharacterData;
struct GatherGraphIdentifiersFunctor;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <int T, int U> class BSUntypedPointerHandle;
template <int T> struct BSTObjectArenaHeapAlignAlloc;
template <int T> struct BSTObjectArenaScrapAlignAlloc;
namespace AnimationSystemUtils { struct UtilsClipData; }

struct CharacterData {
    CharacterData();
    NiTransform InitialMarkMS;  // 0x0
    NiTransform CurrentOffsetMS;  // 0x40
    NiTransform CurrentTransWS;  // 0x80
    NiTransform UpdateDelta;  // 0xc0
    BSFixedString sEventName;  // 0x100
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;  // 0x108
    BSTArray<BSTEventSource<BSTransformDeltaEvent> *, BSTArrayHeapAllocator> DeltaTransformSourceA;  // 0x110
    BSFixedString AnimationName;  // 0x128
    float LastFrameZTranslation;  // 0x130
    float LastFrameZDelta;  // 0x134
    unsigned int uiStoredCollisionGroup;  // 0x138
    hknpCharacterState::hknpCharacterStateType CharacterStateType;  // 0x13c
    bool bMarkComputed;  // 0x140
    bool bLead;  // 0x141
    bool bAddedToScene;  // 0x142
    bool bRemovedEarly;  // 0x143
    bool bFlaggedForEarlyRemoval;  // 0x144
    bool bForcedTo3rdPerson;  // 0x145
};

class SyncData {
    SyncData(const SyncData & arEventToSceneDataM);
public:
    SyncData(const BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> & arEventToSceneDataM);
    SyncData();
    bool ContainsEvent(const BSFixedString & arEventName) const;
    bool GetSceneDataForEvent(const BSFixedString & arEventName, BGSSynchronizedAnimationManager::SceneEventData & arSceneDataFound) const;
    bool SetSceneDataForEvent(const BSFixedString &, const BGSSynchronizedAnimationManager::SceneEventData &);
private:
    SyncData & operator=(const SyncData &);
public:
    BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> EventToSceneDataM;  // 0x0
    BSTHashMap<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData &, BSTDefaultScatterTable> EventToSceneDataLookup;  // 0x38
    unsigned int EventToSceneCRC;  // 0x68
};

struct GatherGraphIdentifiersFunctor {
private:
    GatherGraphIdentifiersFunctor(const GatherGraphIdentifiersFunctor &);
public:
    GatherGraphIdentifiersFunctor();
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    GatherGraphIdentifiersFunctor & operator=(const GatherGraphIdentifiersFunctor &);
public:
    BSTSmallArray<unsigned __int64, 2> GraphIdentifiersA;  // 0x0
};

struct FindGraphIdentifierFunctor {
    bool operator()(const BGSBehaviorRootData &, const BGSBehaviorRootData &) const;
};

struct ChangeRegistrationForTransformDelta {
private:
    ChangeRegistrationForTransformDelta(const ChangeRegistrationForTransformDelta &);
public:
    ChangeRegistrationForTransformDelta(Actor & arActor, BGSSynchronizedAnimationInstance & arSyncScene, bool abRegisterScene);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph & arhkbGraph);
private:
    ChangeRegistrationForTransformDelta & operator=(const ChangeRegistrationForTransformDelta &);
    BGSSynchronizedAnimationInstance & rSyncScene;  // 0x0
    Actor & rActor;  // 0x8
    bool bRegisterScene;  // 0x10
};

namespace `anonymous-namespace' {

struct FindUniqueRefFunctor {
    bool operator()(const CharacterData &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &) const;
};

class ClipTimeVisitor : public BSAnimGraphVisit::BShkbVisitor {
    ClipTimeVisitor(const `anonymous-namespace'::ClipTimeVisitor &);
public:
    ClipTimeVisitor(const BSFixedString &, hkbContext &, BSScrapArray<AnimationSystemUtils::UtilsClipData> &, int);
private:
    virtual BSAnimGraphVisit::BSVisitControl Visit(hkbNode *);
    `anonymous-namespace'::ClipTimeVisitor & operator=(const `anonymous-namespace'::ClipTimeVisitor &);
    const BSFixedString & AnimationName;  // 0x18
    hkbContext & Context;  // 0x20
    BSScrapArray<AnimationSystemUtils::UtilsClipData> & ClipData;  // 0x28
};

struct GetAnimTimeFunctor {
private:
    GetAnimTimeFunctor(const `anonymous-namespace'::GetAnimTimeFunctor &);
public:
    GetAnimTimeFunctor(const BSFixedString &, BSScrapArray<AnimationSystemUtils::UtilsClipData> &);
    BSContainer::ForEachResult operator()(const BShkbAnimationGraph &);
private:
    `anonymous-namespace'::GetAnimTimeFunctor & operator=(const `anonymous-namespace'::GetAnimTimeFunctor &);
public:
    const BSFixedString & AnimationName;  // 0x0
    BSScrapArray<AnimationSystemUtils::UtilsClipData> & ClipData;  // 0x8
};

struct IsSynchronizedEventHelperFunctor {
private:
    IsSynchronizedEventHelperFunctor(const `anonymous-namespace'::IsSynchronizedEventHelperFunctor &);
public:
    IsSynchronizedEventHelperFunctor(const BSFixedString &);
    BSContainer::ForEachResult operator()(BShkbAnimationGraph &);
private:
    `anonymous-namespace'::IsSynchronizedEventHelperFunctor & operator=(const `anonymous-namespace'::IsSynchronizedEventHelperFunctor &);
public:
    const BSFixedString & rEventName;  // 0x0
    bool bSuccessful;  // 0x8
};

}  // namespace `anonymous-namespace'
