#pragma once
#include "bscore/bsreadwritelock.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/behavior/behavior/generator/clip/isynchronizedanimationsingleton.h"
#ifdef BETAVERSION
class BSFile;
class BSResourceNiBinaryStream;
struct _FILETIME;
#endif

class Actor;
class BGSActionData;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSSynchronizedAnimationInstance;
class BGSSynchronizedAnimationManager;
class BSFixedString;
class BSTArrayHeapAllocator;
class BSTransformDeltaEvent;
class IDebugText;
class SynchronizedAnimationSingleton;
class TESObjectREFR;
class hkbCharacter;
class hkbClipGenerator;
class hkbContext;
struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
struct CharacterData;
struct SubgraphIdentifier;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> class BSTEventSource;
template <class T> class NiPointer;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
template <int T> struct BSTObjectArenaHeapAlignAlloc;
template <int T> struct BSTObjectArenaScrapAlignAlloc;

class BGSSynchronizedAnimationInstance : public BSIntrusiveRefCounted, public BSTEventSink<BSTransformDeltaEvent> {
    BGSSynchronizedAnimationInstance(const BGSSynchronizedAnimationInstance & auiNumCharactersInScene);
public:
    BGSSynchronizedAnimationInstance(unsigned int auiNumCharactersInScene);
    virtual ~BGSSynchronizedAnimationInstance();
    bool AddCharacter(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefr, const BSFixedString & arEventName);
    unsigned int QNumCharactersInScene() const { return uiCurrentNumCharactersInScene; }
    bool AddCharactersToScene();
    bool ContainsCharacterRefr(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefr, bool abRemoveFromScene);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLeadCharacter() const;
    void GetCharacters(BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & arCharacterArray) const;
    void PrintDebugText(IDebugText & arText) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void Revert();
    unsigned __int64 QStartTime() const;
    void MoveActors();
    void MoveActorsPostPhysics();
    bool GetAnimTransformForCharacter(CharacterData * apCharData, NiTransform & arAnimTransform, float & afAnimTime) const;
    void UpdateCurrentWorldSpacePosition();
    void UpdateModelSpace();
    void CalcDesiredWorldSpacePosition();
    void SetTransformDeltaSource(Actor & arActor, BSTEventSource<BSTransformDeltaEvent> * apSource);
    void RevertActorForSyncAnim(Actor & arActor);
    void PrepareActorForSyncAnim(Actor & arActor);
    bool PlayerSwitchedBehaviorGraphs(Actor & arPlayer);
    void SwitchPlayerPerspective(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahPlayerRef);
    void FlagActorForEarlyExit(Actor & arActor);
    bool IsActorFlaggedforEarlyExit(Actor & arActor);
    void removeCharacterFromSceneImpl();
private:
    bool getCharactersInSceneImpl();
    bool getCharactersAtMarksImpl();
    float getLocalSceneTimeOffsetImpl();
    void setLocalSceneTimeOffsetImpl(float afTimeOffset);
    void characterFailedSceneImpl(const hkbCharacter * apCharacter) const;
    virtual BSEventNotifyControl ProcessEvent(const BSTransformDeltaEvent & arEvt, BSTEventSource<BSTransformDeltaEvent> * apSource);
    BGSSynchronizedAnimationInstance & operator=(const BGSSynchronizedAnimationInstance &);
    BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator> CurSceneCharactersA;  // 0x10
    BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 2> AllSceneCharactersA;  // 0x28
    mutable BSReadWriteLock CharacterALock;  // 0x40
    CharacterData * pLeadCharacter;  // 0x48
    NiTransform LeadOffsetMS;  // 0x50
    float fSceneLocalTimeOffset;  // 0x90
    float fTotalSyncTime;  // 0x94
    unsigned int uiFramesSinceProcessed;  // 0x98
    unsigned int uiNumCharactersInScene;  // 0x9c
    unsigned int uiCurrentNumCharactersInScene;  // 0xa0
    unsigned int uiCharacterUpdated;  // 0xa4
    unsigned __int64 uiStartTime;  // 0xa8
    unsigned int uiProcessEventsLockCount;  // 0xb0
};

class BGSSynchronizedAnimationManager : public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent> {
public:
    struct SceneEventData {
        SceneEventData();
        SceneEventData(const NiTransform & arOffset, unsigned int auiLinkCRC, const BSFixedString & arBehaviorGraphName);
        NiTransform Offset;  // 0x0
        unsigned int uiLinkCRC;  // 0x40
        BSFixedString BehaviorGraphName;  // 0x48
    };
    typedef BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> SceneDataScrapArena;
    typedef BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> EventToSceneDataScrapArena;
    typedef BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> EventToSceneDataArena;
    BGSSynchronizedAnimationManager();
    virtual ~BGSSynchronizedAnimationManager();
    void CreateSynchronizedAnimationInstance(BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> & arspAnimationInstance, unsigned int auiNumCharactersInScene);
    bool HasLineOfSight(const NiPointer<TESObjectREFR> & arRef, const NiPointer<TESObjectREFR> & arTargetRef);
    bool InspectAction(BGSActionData & arData);
    bool EvaluateAction(BGSActionData & arData, bool & arStartedSyncSync);
    void PostEvaluateAction(BGSActionData & arData, bool aTargetEventSucceeded);
    void ProcessesScenes();
    bool IsSynchronizedEvent(TESObjectREFR * apRef, const BSFixedString & arEventName);
    bool FindSceneCharacters(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSScrapArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > & arCharacterArray) const;
    void PrintDebugText(IDebugText & arText, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    bool IsReferenceInSynchronizedScene(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    bool PlayerSwitchedBehaviorGraphs(Actor & arPlayer);
    void FlagActorForEarlyExit(Actor & arActor);
    bool AreReferencesInSameScene(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef1, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef2) const;
    void RemoveScenesContainingReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    bool DisableSynchronizationForReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetLeadForSceneContaining(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
    bool GetScenesForReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, BSScrapArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> > & arCurSceneA) const;
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer);
    void SaveGame(BGSSaveGameBuffer * apSaveGameBuffer) const;
    void Revert();
    unsigned int AddSyncAnimData(const SubgraphIdentifier & arGraphIdentifier, const BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaScrapAlignAlloc<16>, 32> & arEventToSceneDataM, unsigned int aSceneDataCRC);
    void ClearAllSyncAnimData();
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataCleanupEvent &, BSTEventSource<AnimationDataCleanupEvent> *);
    virtual BSEventNotifyControl ProcessEvent(const AnimationDataSetupEvent &, BSTEventSource<AnimationDataSetupEvent> *);
private:
    BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CurrentSynchAnimA;  // 0x18
    mutable BSReadWriteLock SynchAnimALock;  // 0x30
    int AtomicSyncLock;  // 0x38
    BSSpinLock InternalsLock;  // 0x3c
#ifdef BETAVERSION
public:
    bool WriteResolvedSyncAnimEntries(const char *apOutputFilebase, const char *apInputESM);
    void WriteResolvedSyncAnimEntriesForSubgraph(BSFile &arFile, const SubgraphIdentifier &arIdentifier);
    bool ReadInformationForSubgraph(BSResourceNiBinaryStream &arFileToReadFrom, const SubgraphIdentifier &arIdentifier, const _FILETIME &arSavedTime, const bool abShouldStoreC, const unsigned int auiVersion);
    bool GetDataModifiedTime(const SubgraphIdentifier &arGraphIdentifier, _FILETIME &arOut) const;
#endif
};

class SynchronizedAnimationSingleton : public ISynchronizedAnimationSingleton, public BSTSingletonSDM<SynchronizedAnimationSingleton, BSTSingletonSDMOpStaticBuffer> {
    SynchronizedAnimationSingleton(const SynchronizedAnimationSingleton &);
public:
    SynchronizedAnimationSingleton();
    virtual ~SynchronizedAnimationSingleton();
    static void InitSDM();
    static void KillSDM();
private:
    virtual void SynchronizedAnimationCallbackImpl(hkbClipGenerator &, const hkbContext &);
    SynchronizedAnimationSingleton & operator=(const SynchronizedAnimationSingleton &);
};
