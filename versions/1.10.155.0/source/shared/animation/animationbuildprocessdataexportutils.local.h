#pragma once
#include <windows.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bshkbgraphinspection.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsdirectatmodifier.h"
#include "havok/source/behavior/custom/modifier/bsdirectat/bsidirectatmodifiersingleton.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "shared/ai/actordefshared.h"
#include "shared/animation/animationeventlookupsingleton.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"

class BGSVoiceType;
class BSAnimationDBData;
class BSFile;
class BSFixedString;
class BSTArrayHeapAllocator;
class ClipGeneratorData;
class LoadedBehaviorData;
class LockedUniqueFileSet;
class NiPoint3;
class TESConditionItem;
class TESForm;
class TESNPC;
class TESRace;
class hkBool;
class hkQsTransformf;
class hkStringPtr;
class hkVector4f;
class hkaAnimationBinding;
class hkaSkeleton;
class hkbAnimationBindingWithTriggers;
class hkbBehaviorGraph;
class hkbBlenderGenerator;
class hkbCharacter;
class hkbCharacterSetup;
class hkbClipGenerator;
class hkbContext;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbModifier;
class hkbNode;
class hkbProjectData;
class hkbStateMachine;
struct AnimationBindingMovementInfo;
struct AnimationBuildProcessDirectAtInterface;
struct AnimationSystemFileTimeInfo;
struct BSSpeedSampleStateData;
struct BSTObjectArenaScrapAlloc;
struct CollectedAnimation;
struct ConditionCheckParams;
struct DynamicIdleDataNames;
struct ImportantEventData;
struct SpeedInformation;
struct SpeedInformationChildInfo;
struct SubGraphData;
struct SubgraphIdentifier;
struct SubgraphInspectionInfo;
struct SyncAnimBuildData;
struct UniqueChildInfo;
namespace BSJobs { class JobList; }
namespace BShkbHkxDB { struct DBTraits; }
namespace BShkbUtils { struct RecursionParameters; struct StateRecursionData; }

struct CollectedAnimation {
    CollectedAnimation(const BSFixedString &arAnimationName, bool aShouldDoFullBindingOutput);
    BSFixedString AnimationFilename;
    bool ShouldDoFullBindingOutput;
};

struct AnimationBindingMovementInfo {
private:
    AnimationBindingMovementInfo(const AnimationBindingMovementInfo &);
public:
    AnimationBindingMovementInfo(const char *apAnimationPath, const hkaAnimationBinding &arBinding);
private:
    AnimationBindingMovementInfo &operator=(const AnimationBindingMovementInfo &);
public:
    BSScrapArray<int> IndexToTranslationA;
    BSScrapArray<int> IndexToRotationA;
    BSFixedString AnimationPath;
    const hkaAnimationBinding &rBinding;
    bool bUsedAsDynamicClip;
    bool bGeneratedOnlyEndpoint;
};

struct SyncAnimBuildData {
    SyncAnimBuildData(const BSFixedString &arEventName, const BSFixedString &arAnimationName, const NiTransform &arOffset);
    SyncAnimBuildData();
    NiTransform Offset;
    BSFixedString EventName;
    BSFixedString AnimationName;
};

struct SpeedInformationChildInfo {
    SpeedInformationChildInfo(const BSFixedString &arEventToReachNodeC, const int aiStateIDC, const unsigned short ausSpeedInfoIndexC);
    SpeedInformationChildInfo();
private:
    SpeedInformationChildInfo &operator=(const SpeedInformationChildInfo &);
public:
    const BSFixedString EventToReachNodeC;
    const int iStateIDC;
    const unsigned short usSpeedInfoIndexC;
};

struct SpeedInformation {
    SpeedInformation(const SpeedInformation &);
    SpeedInformation();
    SpeedInformation &operator=(const SpeedInformation &);
    BSScrapArray<SpeedInformationChildInfo> SpeedInfoChildA;
    BSScrapArray<BSTTuple<int, int> > StateMachineIndexAndStateIndexToActivateA;
    NiPoint3 MovementVector;
    BSFixedString BehaviorPrependedName;
    BSFixedString NodeTypeSpecificVariableName;
    hkbNodeType eNodeType;
    int iBlenderChildOfInterest;
    float fDuration;
    bool bIsARoot;
    bool bRandomStartState;
    bool bSpeedBlend;
    bool bDirectionBlend;
    bool bDirectionBlendBackCentered;
    bool bIsRedirectNode;
    bool bSpeedSamplingRoot;
    bool bHasHadSpeedSamplingPerformed;
    bool bMirrored;
    bool bPotentialZeroMotionWeight;
};

struct SubgraphInspectionInfo {
    SubgraphInspectionInfo(const SubgraphInspectionInfo &arToCopy);
    SubgraphInspectionInfo();
    SubgraphInspectionInfo &operator=(const SubgraphInspectionInfo &arAssignFrom);
    BSFixedString ProjectRootBehavior;
    BSFixedString AnimationPathForNonSubgraph;
    hkRefPtr<hkbProjectData> spProjectDataForCharacter;
    hkRefPtr<hkbCharacterSetup> spSetupForCharacter;
    unsigned int uiRaceID;
    _FILETIME FileTimeOfClipInfo;
    BGSAnimationSubGraphDataSingleton::Role SubgraphRole;
    bool HasBeenRun;
    bool GraphDriven;
    bool GenerateSpeedContour;
    bool FirstPersonOnly;
    bool OutputSyncAnimationInfo;
    bool OutputBehaviorEventInfo;
    bool OutputClipAndAnimationInfo;
    bool OutputSpeedInfo;
    bool SyncInfoReadFromFile;
    bool ClipInfoReadFromFile;
    bool EventInfoReadFromFile;
};

struct AnimationSystemFileTimeInfo {
    AnimationSystemFileTimeInfo(const _FILETIME &, const bool);
    AnimationSystemFileTimeInfo();
    _FILETIME FileTime;
    bool ForHKT;
};

struct DynamicIdleDataNames {
private:
    DynamicIdleDataNames(const DynamicIdleDataNames &);
public:
    DynamicIdleDataNames();
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &QArchetype() const;
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &QFlavor() const;
private:
    DynamicIdleDataNames &operator=(const DynamicIdleDataNames &);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Archetype;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> Flavor;
};

class LoadedBehaviorData : public BSIntrusiveRefCounted {
public:
    LoadedBehaviorData();
    ~LoadedBehaviorData();
    BSTSmallArray<LoadedBehavior, 1> UniqueBehaviorA;
    BSTSmallArray<BSFixedString, 1> UniqueBehaviorNameA;
    hkRefPtr<hkbBehaviorGraph> spRootBehavior;
    BSTArray<BSFixedString> EventNamesA;
    BSTHashMap<BSFixedString, int> EventNameMap;
    BSTHashMap<BSFixedString, int> VariableMap;
};

struct AnimationBuildProcessDirectAtInterface : public BSIDirectAtModifierSingleton {
    AnimationBuildProcessDirectAtInterface();
    virtual ~AnimationBuildProcessDirectAtInterface();
    virtual void GetTargetInfoImpl(const hkbContext &, BSDirectAtModifier::CONTEXT, hkBool &, hkVector4f &, hkQsTransformf &);
    virtual void TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &, hkVector4f &);
    BSIDirectAtModifierSingleton *pOriginalInstance;
    BSTScrapHashMap<unsigned __int64, NiPoint3> DirectAtLocations;
};

class LockedUniqueFileSet {
    LockedUniqueFileSet(const LockedUniqueFileSet &);
public:
    LockedUniqueFileSet();
    void AddBoundAnimations(const BSTScrapSet<BSFixedString> &arFileA);
    void AddBoundAnimations(const BSTObjectArena<CollectedAnimation, BSTObjectArenaScrapAlloc, 32> &arFileA);
private:
    LockedUniqueFileSet &operator=(const LockedUniqueFileSet &);
    BSTScrapSet<BSFixedString> AllBoundAnimations;
    BSSpinLock UniqueLock;
};

struct SubgraphJobNecessaryGlobalBuildData {
    SubgraphJobNecessaryGlobalBuildData();
    bool QValid();
    void Initialize(const BSTScrapHashMap<SubgraphIdentifier, SubgraphInspectionInfo> &arUniqueProjectAndSubGraphIDC, const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileLookupC, const DynamicIdleDataNames &arDynamicIdleNameReplacements, const BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData> > &arLoadedBehaviors, const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &arLipAnimationA, const char *apOutputBasePathC, AnimationBuildProcessDirectAtInterface &arDirectAtInterface, LockedUniqueFileSet *apLockedUniqueFileSet);
    void Clear();
    const BSTScrapHashMap<SubgraphIdentifier, SubgraphInspectionInfo> *pUniqueProjectAndSubGraphID;
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> *pLooseFileLookup;
    const DynamicIdleDataNames *pDynamicIdleNameReplacements;
    const BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData> > *pLoadedBehaviors;
    const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > *pLipAnimationA;
    const char *pOutputBasePath;
    AnimationBuildProcessDirectAtInterface *pDirectAtInterface;
    LockedUniqueFileSet *pLockedUniqueFileSet;
};

struct UniqueChildInfo {
    UniqueChildInfo(const UniqueChildInfo &arCopy);
    UniqueChildInfo(const UniqueChildInfo &arParentInfoC, const SpeedInformationChildInfo &arChildToCreateFromC, const bool abMirroredC, const bool bIsRedirectC);
    UniqueChildInfo(const BSFixedString &arEventToReachNodeC, const BSFixedString &arStateVariableToSetC, const int aiStateIDC, const unsigned short ausChildSpeedInfoIDC, const bool abParentMirroredC);
    void ClearEventVariableInfo();
    BSFixedString EventToReachNode;
    BSFixedString StateVariableToSet;
    int iStateID;
    unsigned short usChildSpeedInfoID;
    bool bParentMirrored;
};

namespace {

class CheckAnimationTime : public AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor {
public:
    CheckAnimationTime(const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &, const _FILETIME &);
    bool QFoundNewerFile() const;
protected:
    virtual BSContainer::ForEachResult SubgraphClipDataOperator(const BSFixedString &, const BSFixedString &) const;
    const _FILETIME &rFileTimeToCompare;
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &rLooseFileToTimeLookup;
    mutable bool bFoundNewerFile;
};

class MatchEventToClipGeneratorsFunctor : public BShkbUtils::GraphInspectionFunctor {
protected:
    MatchEventToClipGeneratorsFunctor(const MatchEventToClipGeneratorsFunctor &);
public:
    MatchEventToClipGeneratorsFunctor(const char *, const BSTArray<BSFixedString> &, BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> *);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
    virtual bool operator()(const hkbContext &, float, hkbClipGenerator &, BShkbUtils::RecursionParameters &);
    const ImportantEventData &QImportantEventData() const;
    bool QSuccess() const;
protected:
    bool ShouldIncludeBasedOnGeneratorName(const hkStringPtr &);
    MatchEventToClipGeneratorsFunctor &operator=(const MatchEventToClipGeneratorsFunctor &);
    ImportantEventData EventData;
    const BSTArray<BSFixedString> &rEventNamesA;
    BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> *pOutputClipGeneratorInfoA;
};

class FindEventClipGeneratorsFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    FindEventClipGeneratorsFunctor(const FindEventClipGeneratorsFunctor &);
public:
    FindEventClipGeneratorsFunctor(const BSScrapArray<int> &, const BSTArray<BSFixedString> &, const bool, BSTArray<ImportantEventData> &, BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> &);
    virtual ~FindEventClipGeneratorsFunctor();
private:
    FindEventClipGeneratorsFunctor &operator=(const FindEventClipGeneratorsFunctor &);
    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
    virtual bool operator()(const hkbContext &, float, hkbClipGenerator &, BShkbUtils::RecursionParameters &);
    const BSScrapArray<int> &rEventsToCheckA;
    const BSTArray<BSFixedString> &rEventNamesA;
    BSTArray<ImportantEventData> &rInterestDataA;
    BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> &rOutputClipGeneratorInfoA;
    const bool GraphDrivenC;
};

class CollectAnimationsBindingsForSubgraph : public AnimationClipDataSingleton::IClipGeneratorForEachFunctor {
public:
    CollectAnimationsBindingsForSubgraph(const BSTScrapHashMap<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> > &, const BSTObjectArena<CollectedAnimation, BSTObjectArenaScrapAlloc, 32> &, const hkaSkeleton &, hkbGeneratorOutput &, BSScrapArray<AnimationBindingMovementInfo> &, BSTHashMap<BSFixedString, BSFixedString> &, BSTObjectArena<SyncAnimBuildData, BSTObjectArenaScrapAlignAlloc<16>, 32> &);
    virtual ~CollectAnimationsBindingsForSubgraph();
private:
    virtual BSContainer::ForEachResult ClipGeneratorDataOperator(const BSFixedString &, const ClipGeneratorData &) const;
    BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTObjectArenaScrapAlloc, 32> DynamicAnimationHandleA;
    BSTScrapSet<BSFixedString> UniqueAnimations;
    const BSTScrapHashMap<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> > &rAnimationBindingMapC;
    BSScrapArray<AnimationBindingMovementInfo> &rOutputMovementInfoA;
    BSTHashMap<BSFixedString, BSFixedString> &rOutputSubgraphFileToFilepath;
};

class CollectImportantClipGenerators : public IAnimationEventDataForEachFunctor {
    CollectImportantClipGenerators(const CollectImportantClipGenerators &);
public:
    CollectImportantClipGenerators(BSTScrapSet<BSFixedString> &);
private:
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData &);
    CollectImportantClipGenerators &operator=(const CollectImportantClipGenerators &);
    BSTScrapSet<BSFixedString> &rClipGeneratorSet;
};

class GenerateSpeedInformationFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
    GenerateSpeedInformationFunctor(const GenerateSpeedInformationFunctor &);
public:
    GenerateSpeedInformationFunctor(const BSTHashMap<BSFixedString, int> &, const BSScrapArray<int> &, const BSTScrapHashMap<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> > &, BSScrapArray<SpeedInformation> &, BSScrapArray<BSTTuple<BSSpeedSampleStateData, bool> > &);
    virtual ~GenerateSpeedInformationFunctor();
    bool QSuccess() const;
private:
    GenerateSpeedInformationFunctor &operator=(const GenerateSpeedInformationFunctor &);
    virtual void operator()(const hkbContext &, hkbGenerator &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, hkbStateMachine &, BShkbUtils::RecursionParameters &, BSScrapArray<BShkbUtils::StateRecursionData> &);
    virtual bool operator()(const hkbContext &, hkbModifier &, BShkbUtils::RecursionParameters &);
    virtual bool operator()(const hkbContext &, float, hkbClipGenerator &, BShkbUtils::RecursionParameters &);
    virtual void ActivateBlenderGeneratorChild(const hkbContext &, hkbBlenderGenerator &, const BShkbUtils::RecursionParameters &, int, BShkbUtils::RecursionParameters &);
    bool GetOrCreateChildIndex(const hkbContext &, const hkbNode &, unsigned short &);
    BSTScrapHashMap<BSFixedString, unsigned short> StateToInfoMap;
    const BSTHashMap<BSFixedString, int> &rNameToVariableID;
    const BSScrapArray<int> &rEventsToCheckA;
    const BSTScrapHashMap<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> > &rAnimationBindingMap;
    BSScrapArray<SpeedInformation> &rSpeedInfoA;
    BSScrapArray<BSTTuple<BSSpeedSampleStateData, bool> > &rSpeedSampleData;
    unsigned short usNextInfoID;
    bool bSuccess;
};

struct StanceDataConditionFunctor {
    StanceDataConditionFunctor(const hkbContext &, const TESRace *, ACTOR_STANCE, bool, unsigned int);
    StanceDataConditionFunctor(const TESRace *, ACTOR_STANCE, bool, unsigned int);
    bool operator()(const TESConditionItem &, ConditionCheckParams &) const;
    const hkbContext *pContext;
    const TESRace *pRace;
    ACTOR_STANCE eStance;
    bool bWeaponDrawn;
    unsigned int uiEquipIndex;
};

struct GraphID {
    GraphID(const BSFixedString &, const BSTHashMap<BSFixedString, int> &);
    GraphID(const BSFixedString &, int);
    GraphID();
    bool QValid() const;
    bool QEmpty() const;
    bool operator==(const BSFixedString &) const;
    BSFixedString Name;
    int iID;
};

struct StanceModifierData {
    StanceModifierData(ACTOR_STANCE_MODIFIER, const GraphID &);
    ACTOR_STANCE_MODIFIER eStanceModifier;
    GraphID EnterEvent;
};

struct AttackEventData {
    AttackEventData(unsigned int, unsigned int, const GraphID &, const GraphID &);
    unsigned int uiAttackType;
    unsigned int uiEquipIndex;
    GraphID StartEvent;
    GraphID StopEvent;
};

struct StanceEventData {
    StanceEventData(ACTOR_STANCE, const GraphID &);
    ACTOR_STANCE eStance;
    GraphID EnterEvent;
    BSTSmallArray<StanceModifierData, 8> StanceModifierArray;
    BSTSmallArray<AttackEventData, 16> AttackArray;
};

class RaceSubGraphAnimationTextDataExportFunctor : public IRaceSubGraphDataFunctor {
public:
    virtual ~RaceSubGraphAnimationTextDataExportFunctor();
private:
    RaceSubGraphAnimationTextDataExportFunctor(const RaceSubGraphAnimationTextDataExportFunctor &);
public:
    RaceSubGraphAnimationTextDataExportFunctor(BSTScrapHashMap<SubgraphIdentifier, SubgraphInspectionInfo> &, BSTScrapSet<BSFixedString> &, const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &, const DynamicIdleDataNames &, const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &, const char *, const char *, const bool, BSJobs::JobList &, BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTObjectArenaScrapAlloc, 32> &, BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData> > &, AnimationBuildProcessDirectAtInterface &, LockedUniqueFileSet &);
    void SetCharacterSpecificData(const TESRace &, hkbCharacter *, bool, bool, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &);
    bool QAnyDataChanged() const;
private:
    virtual BSContainer::ForEachResult ForEachOperator(const SubGraphData &);
    RaceSubGraphAnimationTextDataExportFunctor &operator=(const RaceSubGraphAnimationTextDataExportFunctor &);
    BSTScrapHashMap<SubgraphIdentifier, SubgraphInspectionInfo> &rUniqueProjectAndSubGraphID;
    BSTScrapSet<BSFixedString> &rUniqueBehaviorName;
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &rLooseFileToTimeLookup;
    const DynamicIdleDataNames &rDyanmicIdleNameReplacements;
    const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &rLipAnimationA;
    BSJobs::JobList &rJobList;
    BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTObjectArenaScrapAlloc, 32> &rProjectCharacterAndBehaviorHandles;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData> > &rLoadedBehaviorMap;
    AnimationBuildProcessDirectAtInterface &rDirectAtInterface;
    LockedUniqueFileSet &rLockedUniqueFileSet;
    const TESRace *pCurrentRace;
    hkbCharacter *pCharacter;
    const char *pOutputFilepath;
    const char *pLooseFilepathC;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> *pUniqueGraphNameA;
    bool bFirstOnly;
    bool bGraphDriven;
    const bool bGenerateSpeedContourC;
    bool AnyDataChanged;
};

class AnimationTextDataExport {
    AnimationTextDataExport(const AnimationTextDataExport &);
public:
    AnimationTextDataExport(const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &, const DynamicIdleDataNames &, const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &, const char *, const char *, BSTScrapHashMap<SubgraphIdentifier, SubgraphInspectionInfo> &, const bool, BSJobs::JobList &, BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTObjectArenaScrapAlloc, 32> &, BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData> > &, AnimationBuildProcessDirectAtInterface &, LockedUniqueFileSet &);
    ~AnimationTextDataExport();
    BSContainer::ForEachResult operator()(TESForm *);
    bool QAnyDataChanged() const;
private:
    void RunSubgraphFunctor(const TESRace &, hkbCharacter &, bool, bool, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &);
    AnimationTextDataExport &operator=(const AnimationTextDataExport &);
    BSTScrapSet<BSFixedString> UniqueBehaviorName;
    BSTScrapHashMap<SubgraphIdentifier, SubgraphInspectionInfo> &rUniqueProjectAndSubGraphID;
    RaceSubGraphAnimationTextDataExportFunctor SubGraphDataExportFunctor;
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &rLooseFileToTimeLookup;
    const DynamicIdleDataNames &rDyanmicIdleNameReplacements;
    const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &rLipAnimationA;
    BSJobs::JobList &rJobList;
    BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTObjectArenaScrapAlloc, 32> &rProjectCharacterAndBehaviorHandles;
    BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData> > &rLoadedBehaviorMap;
    AnimationBuildProcessDirectAtInterface &rDirectAtInterface;
    LockedUniqueFileSet &rLockedUniqueFileSet;
    const char *pOutputFilepath;
    const char *pLooseFilepathC;
    const bool bGenerateSpeedContourC;
    bool bAnyDataChanged;
};

struct FindUniqueNPCForVoiceType {
private:
    FindUniqueNPCForVoiceType(const FindUniqueNPCForVoiceType &);
public:
    FindUniqueNPCForVoiceType(const BGSVoiceType &);
    BSContainer::ForEachResult operator()(TESForm *);
    TESNPC *QNPC() const;
private:
    FindUniqueNPCForVoiceType &operator=(const FindUniqueNPCForVoiceType &);
    const BGSVoiceType &rVoiceType;
    TESNPC *pNPC;
    TESRace *pRace;
};

struct DirWalkForEachLooseAnim {
private:
    DirWalkForEachLooseAnim(const DirWalkForEachLooseAnim &);
public:
    DirWalkForEachLooseAnim(BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &);
    BSContainer::ForEachResult operator()(const char *) const;
private:
    DirWalkForEachLooseAnim &operator=(const DirWalkForEachLooseAnim &);
    BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &rCollectionA;
};

class WriteOutTemporaryClipDataFile : public AnimationClipDataSingleton::ISubgraphClipDataForEachFunctor {
protected:
    WriteOutTemporaryClipDataFile(const WriteOutTemporaryClipDataFile &);
public:
    WriteOutTemporaryClipDataFile(BSFile &, const DynamicIdleDataNames &);
    BSContainer::ForEachResult operator()(const SubgraphIdentifier &, const SubgraphInspectionInfo &);
protected:
    void OutputBoundAnimationData(const BSFixedString &);
    virtual BSContainer::ForEachResult SubgraphClipDataOperator(const BSFixedString &, const BSFixedString &) const;
    WriteOutTemporaryClipDataFile &operator=(const WriteOutTemporaryClipDataFile &);
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> BoundAnimationA;
    BSTObjectArena<BSTTuple<BSFixedString, BSFixedString>, BSTObjectArenaScrapAlloc, 32> SubgraphMappingA;
    BSFile &rFileToWriteTo;
    const DynamicIdleDataNames &rDynamicIdleNameReplacements;
};

class WriteOutTemporaryBehaviorEventFile : public IAnimationEventDataForEachFunctor, public AnimationClipDataSingleton::IClipGeneratorForEachFunctor {
    WriteOutTemporaryBehaviorEventFile(const WriteOutTemporaryBehaviorEventFile &);
public:
    WriteOutTemporaryBehaviorEventFile(BSFile &);
    BSContainer::ForEachResult operator()(const SubgraphIdentifier &, const SubgraphInspectionInfo &);
private:
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData &);
    virtual BSContainer::ForEachResult ClipGeneratorDataOperator(const BSFixedString &, const ClipGeneratorData &) const;
    WriteOutTemporaryBehaviorEventFile &operator=(const WriteOutTemporaryBehaviorEventFile &);
    BSTObjectArena<BSTTuple<BSFixedString, const ClipGeneratorData *>, BSTObjectArenaScrapAlloc, 32> ClipGeneratorA;
    BSTObjectArena<const ImportantEventData *, BSTObjectArenaScrapAlloc, 32> ImportantEventDataA;
    BSFile &rFileToWriteTo;
};

class WriteOutTemporarySyncAnimDataFile {
    WriteOutTemporarySyncAnimDataFile(const WriteOutTemporarySyncAnimDataFile &);
public:
    WriteOutTemporarySyncAnimDataFile(BSFile &);
    BSContainer::ForEachResult operator()(const SubgraphIdentifier &, const SubgraphInspectionInfo &);
private:
    WriteOutTemporarySyncAnimDataFile &operator=(const WriteOutTemporarySyncAnimDataFile &);
    BSFile &rFileToWriteTo;
};

}  // namespace
