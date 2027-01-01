#include <float.h>
#include <windows.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/animationspeedinformationconcreteclasses.h"
#include "bsanimation/bsanimationdbdata.h"
#include "bsanimation/bsanimationgraphdata.h"
#include "bsanimation/bshkbgraphinspection.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bshkbutils.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bscoreutils.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bsttuple.h"
#include "bscore/win32/bscoreutils_win32.inl"
#include "bshavok/bhkconvert.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bssystem/bsfile.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsjobs.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"
#include "havok/behavior/behavior/generator/blender/hkbblendergenerator.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphdata.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraphstringdata.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/context/hkbcontext.inl"
#include "havok/source/behavior/behavior/event/hkbeventqueue.h"
#include "havok/source/behavior/behavior/generator/clip/hkbclipgenerator.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/project/hkbprojectdata.h"
#include "havok/source/behavior/behavior/statemachine/hkbstatemachine.h"
#include "havok/source/behavior/behavior/variables/hkbvariablebindingset.h"
#include "havok/source/behavior/behavior/variables/hkbvariablevalueset.h"
#include "shared/ai/tesconditionitem.h"
#include "shared/animation/animationbuildprocessdataexportutils.local.h"
#include "shared/animation/bgssynchronizedanimationmanager.h"
#include "shared/animation/dynamicidledatasingleton.h"
#include "shared/misc/globalfunc.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\Animation\\AnimationBuildProcessDataExportUtils.cpp"
namespace { const DEFAULT_OBJECT InteractionsToQueryASC[] = {DO_ACTION_INTERACTION_ENTER, DO_ACTION_INTERACTION_EXIT, DO_ACTION_INTERACTION_EXIT_ALT,     DO_ACTION_INTERACTION_EXIT_QUICK, DO_ACTION_LARGE_MOVEMENT_DELTA, DO_ACTION_ENTER_COVER, DO_ACTION_COVER_SPRINT_START, DO_ACTION_PATH_START,     DO_ACTION_PATH_END, DO_ACTION_MELEE, DO_ACTION_FIREAUTO, DO_ACTION_FIRECHARGE, DO_ACTION_FIRESINGLE, DO_ACTION_THROW, DO_ACTION_RELOAD,     DO_ACTION_BOLT_CHARGE, DO_ACTION_FLY_START, DO_ACTION_FLY_STOP, DO_ACTION_HOVER_START, DO_ACTION_HOVER_STOP, DO_ACTION_DODGE, DO_ACTION_EVADE,     DO_ACTION_SHUFFLE, DO_ACTION_MANTLE, DO_ACTION_ACTIVATE}; }
namespace { const float fGraphTimeStepSC = 1.0f / 30.0f; }
namespace { const float fSpeedPercentageToAdjustWhenSortingForPlaybackMultSC = 0.2f; }
namespace { unsigned int uiDebugOutputLevel = 0; }
namespace { void HandleGraphEvents(hkbContext &arContext, hkbBehaviorGraph &arGraph); }
namespace { void AttachAnimationBindingsToGraph(hkbCharacter &arCharacter, hkbBehaviorGraph &arGraph, const BSTScrapHashMap<BSFixedString, BSTTuple<hkRefPtr<hkbAnimationBindingWithTriggers>, BSFixedString> > &arAnimationBindingMap); }
namespace { bool SendEvent(hkbContext &arContext, const GraphID &arEvent); }
namespace { void DebugVariables(hkbContext &arContext); }
namespace { void DebugActiveNodes(hkbContext &arContext, hkbNode *apNode, const char *apIndent, bool abRoot); }
namespace { bool UpdateGraphForEvent(hkbContext &arContext, float afTime, float afTimeStep, const GraphID &arEvent, hkbEventPayload *&arpEventPayload, hkbGeneratorOutput &arOutput); }
namespace { bool GetUniqueAllChildrenForInfo(const BSScrapArray<SpeedInformation> &arSpeedInfoAC, const UniqueChildInfo &arParentInfoC, const bool abMirroredC, BSScrapArray<UniqueChildInfo> &arChildSetA); }
const float PI = 3.1415927f;
static float TWOPI = 2.0f * 3.1415927f;
namespace FilePathUtilities { bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension); }
namespace DynamicIdleDataSingleton { const BSFixedString &QDefaultArchetype(); }
namespace DynamicIdleDataSingleton { const BSFixedString &QArchetypePrefix(); }
namespace DynamicIdleDataSingleton { const BSFixedString &QFlavorPrefix(); }
namespace DynamicIdleDataSingleton { const BSFixedString &QDefaultFlavorArchetypeName(); }
namespace UniqueBehaviorServer { void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1> &arBehaviorToReturnA); }
namespace FilePathUtilities { bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName); }
namespace BShkbHkxDBUtils { const BSFixedString &QHKTExtension(); }
namespace AnimationEventLookupSingleton { bool GetModifiedTime(const BSFixedString &arRootBehaviorName, _FILETIME &arTime); }
namespace InteractionUtils { bool CollectIdlesForAction(const char *apIdleManagerRootNameC, const char *apProjectBehaviorRootC, const unsigned int auiActionC, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arEventNameA); }
namespace BGSAttackDataUtils { bool IsCombatEvent(const char *apEventName); }
namespace BShkbUtils { bool GetInformationFromTransitionInfo(hkbStateMachine &arStateMachine, const hkbBehaviorGraph &arRootGraph, hkbBehaviorGraph *apLocalBehavior, const hkbStateMachine::TransitionInfo &arTransitionInfo, BShkbUtils::StateMachineActivated &arActivatedData); }
namespace BShkbUtils { bool GraphInspectionFromNode(const BShkbUtils::GraphInspectionConfiguration &arConfig, BShkbUtils::GraphInspectionFunctor &arInspect, hkbContext &arContext, hkbNode &arNode); }
namespace FilePathUtilities { bool Join(const char *apDirPathStart, const char *apDirPathEnd, BSStaticStringT<260> &arsReturnPath); }
namespace FilePathUtilities { bool RelPath(const char *apFilePathToComputeAsRelativeC, const char *apStartPathC, BSStaticStringT<260> &arRelativePath); }
namespace SaveLoadBinaryHelpers { void SaveFixedString(NiBinaryStream &arStream, const BSFixedString &arFixedStringC); }
namespace AnimationEventLookupSingleton { const char *GetDataRelativePathForFiles(); }
namespace BShkbUtils { bool GraphInspection(const BShkbUtils::GraphInspectionConfiguration &arConfig, hkbCharacter &arCharacter, BShkbUtils::GraphInspectionFunctor &arInspect); }
namespace BSSubBehaviorUtils { bool DoesBehaviorWrap(const char *apBehaviorNameC); }
namespace AnimationClipDataSingletonUtils { const char *GetClipGeneratorDataRelativePath(); }
namespace AnimationEventLookupSingleton { void SetInformationForBehavior(const char *apRootBehaviorName, const BSFixedString &arWrappedBehavior, BSTArray<ImportantEventData, BSTArrayHeapAllocator> &arEventDataA); }
namespace DynamicIdleDataSingleton { const char QReplaceSymbol(); }
namespace BShkbUtils { void CreateBehaviorPrependedName(const hkbBehaviorGraph *apUpdateGraph, const hkStringPtr &arStringName, BSStaticStringT<260> &arBehaviorStateString); }
namespace BShkbUtils { bool GetClipsFromProspectiveEvent(hkbCharacter &arhkbCharacter, const BSScrapArray<int> &arEventIDA, BSTObjectArena<AnimationGraphData::WeightedClipData, BSTObjectArenaScrapAlloc, 32> &arAnimationsA); }

SettingT<INISettingCollection> bRunSpeedDataExportS("bRunSpeedDataExport:Animation", false);

SettingT<INISettingCollection> bRunStanceDataExportS("bRunStanceDataExport:Animation", false);

SettingT<INISettingCollection> bForceAllAnimationTextExportsS("bForceAllAnimationTextExports:Animation", false);

namespace {

SettingT<INISettingCollection> bOutputAnimationFilenamesS("bOutputAnimationFilenames:Animation", false);

SettingT<INISettingCollection> bOutputFilesToLinkS("bOutputFilesToLink:Animation", false);

SettingT<INISettingCollection> bSubgraphAnimationsToLoadS("bSubgraphAnimationsToLoad:Animation", true);

SettingT<INISettingCollection> bTestAllAnimationFramesS("bTestAllAnimationFrame:Animation", false);

SettingT<INISettingCollection> fMaximumAnimationTranslationDistanceErrorS("fMaximumAnimationTranslationDistanceError:Animation", 2.0f);

SettingT<INISettingCollection> fMaximumAnimationRotationErrorDegreesC("fMaximumAnimationRotationErrorDegrees:Animation", 0.3f);

SettingT<INISettingCollection> strMultithreadedBuildThreadPriorities("strMultithreadedBuildThreadPriorities:Animation", "C 8");

SettingT<INISettingCollection> fGraphSampleTimeS("fGraphSampleTime:Animation", 1.0f);

SettingT<INISettingCollection> fSpeedStepSizeS("fSpeedStepSize:Animation", 2e+01f);

SettingT<INISettingCollection> fMaximumAcceptableSpeedCompressionErrorS("fMaximumAcceptableSpeedCompressionError:Animation", 2.0f);

SettingT<INISettingCollection> uiExpectedNoisyInitialSamplesS("uiExpectedNoisyInitialSamples:Animation", 4u);

SettingT<INISettingCollection> fStanceDataProcessEventUpdateTime("fStanceDataProcessEventUpdateTime:Animation", 1e+01f);

SettingT<INISettingCollection> fStanceDataProcessEventUpdateTimeStep("fStanceDataProcessEventUpdateTimeStep:Animation", 5.0f);

SettingT<INISettingCollection> fStanceDataFindEventUpdateTime("fStanceDataFindEventUpdateTime:Animation", 5.0f);

SettingT<INISettingCollection> fStanceDataFindEventUpdateTimeStep("fStanceDataFindEventUpdateTimeStep:Animation", 0.01f);

SettingT<INISettingCollection> fStanceDataDirectAtUpdateTime("fStanceDataDirectAtUpdateTime:Animation", 1.0f);

SettingT<INISettingCollection> fStanceDataDirectAtUpdateTimeStep("fStanceDataDirectAtUpdateTimeStep:Animation", 1.0f);

SettingT<INISettingCollection> fStanceDataDirectAtDistance("fStanceDataDirectAtDistance:Animation", 4096.0f);

SettingT<INISettingCollection> fStanceDataDirectAtHeadingGridSize("fStanceDataDirectAtHeadingGridSize:Animation", 2e+01f);

SettingT<INISettingCollection> iStanceDataDirectAtHeadingGridExtentMax("iStanceDataDirectAtHeadingGridExtentMax:Animation", 9);

SettingT<INISettingCollection> fStanceDataDirectAtLookingGridSize("fStanceDataDirectAtLookingGridSize:Animation", 3e+01f);

SettingT<INISettingCollection> iStanceDataDirectAtLookingGridExtentMax("iStanceDataDirectAtLookingGridExtentMax:Animation", 5);

SettingT<INISettingCollection> sDebugSubgraphBuildProcessList("sDebugSubgraphBuildProcessList:Animation", "");

BSFixedString MoveStartEventNameSC("MoveStart");

BSFixedString MoveStopEventNameSC("MoveStop");

BSFixedString PlaybackSpeedMemberPathNameSC("PlaybackSpeed");

BSFixedString ParametricBlendInputMemberPathNameSC("BlendParameter");

BSFixedString StartStateMemberPathNameSC("StartStateID");

BSFixedString CyclicBlendTransitionBlendParameterNameSC("fBlendParameter");

BSFixedString EventSubstringToConsiderRandomSC("Flavor");

BSFixedString EventSubstringToWritePayloadSC("AnimObj");

BSFixedString EventSubstringToIgnoreEventSC("Sound");

BSFixedString GeneratorPrefixToIgnoreEventDataSC("IGNORE_FROM_QUERY");

BSFixedString SyncAnimObjectNameSC("SyncAnimOffset");

}  // namespace

CollectedAnimation::CollectedAnimation(const BSFixedString &arAnimationName, bool aShouldDoFullBindingOutput)
    : AnimationFilename(arAnimationName), ShouldDoFullBindingOutput(aShouldDoFullBindingOutput) {}

AnimationBindingMovementInfo::AnimationBindingMovementInfo(const char *apAnimationPath, const hkaAnimationBinding &arBinding)
    : AnimationPath(apAnimationPath), rBinding(arBinding), bUsedAsDynamicClip(false), bGeneratedOnlyEndpoint(false) {
    BSASSERT(233, AnimationPath.QLength() > 0, "Precondition: Why would you create this if you had no path?");
}

SyncAnimBuildData::SyncAnimBuildData(const BSFixedString &arEventName, const BSFixedString &arAnimationName, const NiTransform &arOffset)
    : Offset(arOffset), EventName(arEventName), AnimationName(arAnimationName) {}

SpeedInformationChildInfo::SpeedInformationChildInfo(const BSFixedString &arEventToReachNodeC, const int aiStateIDC,
    const unsigned short ausSpeedInfoIndexC)
    : EventToReachNodeC(arEventToReachNodeC), iStateIDC(aiStateIDC), usSpeedInfoIndexC(ausSpeedInfoIndexC) {}

SpeedInformation::SpeedInformation()
    : SpeedInfoChildA(8), MovementVector(NiPoint3::ZERO), eNodeType(HKB_NODE_TYPE_INVALID), iBlenderChildOfInterest(INT_MAX), fDuration(0.0f), bIsARoot(false),
      bRandomStartState(false), bSpeedBlend(false), bDirectionBlend(false), bDirectionBlendBackCentered(false), bIsRedirectNode(false),
      bSpeedSamplingRoot(false), bHasHadSpeedSamplingPerformed(false), bMirrored(false), bPotentialZeroMotionWeight(false) {}

SubgraphInspectionInfo::SubgraphInspectionInfo()
    : uiRaceID(0), SubgraphRole(BGSAnimationSubGraphDataSingleton::SGR_COUNT), HasBeenRun(true), GraphDriven(true), GenerateSpeedContour(false),
      FirstPersonOnly(false), OutputSyncAnimationInfo(false), OutputBehaviorEventInfo(false), OutputClipAndAnimationInfo(false),
      OutputSpeedInfo(false), SyncInfoReadFromFile(false), ClipInfoReadFromFile(false), EventInfoReadFromFile(false) {
    BSmemset(&FileTimeOfClipInfo, 0, sizeof(FileTimeOfClipInfo));
}

SubgraphInspectionInfo::SubgraphInspectionInfo(const SubgraphInspectionInfo &arToCopy)
    : ProjectRootBehavior(arToCopy.ProjectRootBehavior), AnimationPathForNonSubgraph(arToCopy.AnimationPathForNonSubgraph),
      spProjectDataForCharacter(arToCopy.spProjectDataForCharacter), spSetupForCharacter(arToCopy.spSetupForCharacter),
      uiRaceID(arToCopy.uiRaceID), FileTimeOfClipInfo(arToCopy.FileTimeOfClipInfo), SubgraphRole(arToCopy.SubgraphRole),
      HasBeenRun(arToCopy.HasBeenRun), GraphDriven(arToCopy.GraphDriven), GenerateSpeedContour(arToCopy.GenerateSpeedContour),
      FirstPersonOnly(arToCopy.FirstPersonOnly), OutputSyncAnimationInfo(arToCopy.OutputSyncAnimationInfo),
      OutputBehaviorEventInfo(arToCopy.OutputBehaviorEventInfo), OutputClipAndAnimationInfo(arToCopy.OutputClipAndAnimationInfo),
      OutputSpeedInfo(arToCopy.OutputSpeedInfo), SyncInfoReadFromFile(arToCopy.SyncInfoReadFromFile),
      ClipInfoReadFromFile(arToCopy.ClipInfoReadFromFile), EventInfoReadFromFile(arToCopy.EventInfoReadFromFile) {}

SubgraphInspectionInfo &SubgraphInspectionInfo::operator=(const SubgraphInspectionInfo &arAssignFrom) {
    ProjectRootBehavior = arAssignFrom.ProjectRootBehavior;
    AnimationPathForNonSubgraph = arAssignFrom.AnimationPathForNonSubgraph;
    spProjectDataForCharacter = arAssignFrom.spProjectDataForCharacter;
    spSetupForCharacter = arAssignFrom.spSetupForCharacter;
    uiRaceID = arAssignFrom.uiRaceID;
    FileTimeOfClipInfo = arAssignFrom.FileTimeOfClipInfo;
    SubgraphRole = arAssignFrom.SubgraphRole;
    HasBeenRun = arAssignFrom.HasBeenRun;
    GraphDriven = arAssignFrom.GraphDriven;
    GenerateSpeedContour = arAssignFrom.GenerateSpeedContour;
    FirstPersonOnly = arAssignFrom.FirstPersonOnly;
    OutputSyncAnimationInfo = arAssignFrom.OutputSyncAnimationInfo;
    OutputBehaviorEventInfo = arAssignFrom.OutputBehaviorEventInfo;
    OutputClipAndAnimationInfo = arAssignFrom.OutputClipAndAnimationInfo;
    OutputSpeedInfo = arAssignFrom.OutputSpeedInfo;
    SyncInfoReadFromFile = arAssignFrom.SyncInfoReadFromFile;
    ClipInfoReadFromFile = arAssignFrom.ClipInfoReadFromFile;
    EventInfoReadFromFile = arAssignFrom.EventInfoReadFromFile;
    return *this;
}

AnimationSystemFileTimeInfo::AnimationSystemFileTimeInfo() : ForHKT(false) {}

DynamicIdleDataNames::DynamicIdleDataNames() {
    Archetype.Add(DynamicIdleDataSingleton::QDefaultArchetype());
    BGSKeyword::ForEachKeywordOfType(BGSKeyword::AnimArchetype, [this](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
        if (apKeyword && apKeyword->GetFormEditorID()) {
            BSStaticStringT<260> archetypeName(apKeyword->GetFormEditorID());
            const char *pfound = BSstristr(archetypeName, DynamicIdleDataSingleton::QArchetypePrefix());
            if (pfound && BSstrlen(pfound) > DynamicIdleDataSingleton::QArchetypePrefix().QLength())
                archetypeName = pfound + DynamicIdleDataSingleton::QArchetypePrefix().QLength();
            Archetype.Add(archetypeName.QString());
        }
        return BSContainer::Continue;
    });
    Flavor.Add(DynamicIdleDataSingleton::QDefaultFlavorArchetypeName());
    BGSKeyword::ForEachKeywordOfType(BGSKeyword::AnimFlavor, [this](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
        if (apKeyword && apKeyword->GetFormEditorID()) {
            BSStaticStringT<260> flavorName(apKeyword->GetFormEditorID());
            const char *pfound = BSstristr(flavorName, DynamicIdleDataSingleton::QFlavorPrefix());
            if (pfound && BSstrlen(pfound) > DynamicIdleDataSingleton::QFlavorPrefix().QLength())
                flavorName = pfound + DynamicIdleDataSingleton::QFlavorPrefix().QLength();
            Flavor.Add(flavorName.QString());
        }
        return BSContainer::Continue;
    });
}

const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &DynamicIdleDataNames::QArchetype() const {
    return Archetype;
}

const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &DynamicIdleDataNames::QFlavor() const {
    return Flavor;
}

LoadedBehaviorData::LoadedBehaviorData() {}

LoadedBehaviorData::~LoadedBehaviorData() {
    UniqueBehaviorServer::ReturnBehaviors(UniqueBehaviorA);
}

AnimationBuildProcessDirectAtInterface::AnimationBuildProcessDirectAtInterface() : pOriginalInstance(nullptr) {
    pOriginalInstance = BSIDirectAtModifierSingleton::GetInstance();
    BSIDirectAtModifierSingleton::SetInstance(this);
}

AnimationBuildProcessDirectAtInterface::~AnimationBuildProcessDirectAtInterface() {
    BSIDirectAtModifierSingleton::SetInstance(pOriginalInstance);
}

void AnimationBuildProcessDirectAtInterface::GetTargetInfoImpl(const hkbContext &arContext, BSDirectAtModifier::CONTEXT, hkBool &arHasTarget,
    hkVector4f &arLocation, hkQsTransformf &) {
    NiPoint3 directAtLocation;
    if (arContext.m_character && DirectAtLocations.GetAt(arContext.m_character->m_userData, directAtLocation)) {
        NI2HKNS(arLocation, directAtLocation);
        arHasTarget = directAtLocation != NiPoint3::ZERO;
    }
}

void AnimationBuildProcessDirectAtInterface::TransformTargetLocationToCharacterWorldSpaceImpl(const hkbContext &, hkVector4f &) {}

LockedUniqueFileSet::LockedUniqueFileSet() {}

void LockedUniqueFileSet::AddBoundAnimations(const BSTObjectArena<CollectedAnimation, BSTObjectArenaScrapAlloc, 32> &arFileA) {
    BSAutoLock<BSSpinLock> lock(UniqueLock);
    arFileA.ForEach([this](const CollectedAnimation &arCollectedAnimationC) -> BSContainer::ForEachResult {
        BSStaticStringT<260> filepathNoExt, unusedExt;
        FilePathUtilities::SplitExt(arCollectedAnimationC.AnimationFilename, filepathNoExt, unusedExt);
        AllBoundAnimations.AddElementUnique(BSFixedString(filepathNoExt));
        return BSContainer::Continue;
    });
}

void LockedUniqueFileSet::AddBoundAnimations(const BSTScrapSet<BSFixedString> &arFileA) {
    BSAutoLock<BSSpinLock> lock(UniqueLock);
    arFileA.ForEach([this](const BSFixedString &arCollectedAnimationC) -> BSContainer::ForEachResult {
        BSStaticStringT<260> filepathNoExt, unusedExt;
        FilePathUtilities::SplitExt(arCollectedAnimationC, filepathNoExt, unusedExt);
        AllBoundAnimations.AddElementUnique(BSFixedString(filepathNoExt));
        return BSContainer::Continue;
    });
}

SubgraphJobNecessaryGlobalBuildData::SubgraphJobNecessaryGlobalBuildData() {
    Clear();
}

bool SubgraphJobNecessaryGlobalBuildData::QValid() {
    return pUniqueProjectAndSubGraphID && pLooseFileLookup && pDynamicIdleNameReplacements && pLoadedBehaviors && pLipAnimationA &&
        pDirectAtInterface;
}

void SubgraphJobNecessaryGlobalBuildData::Initialize(
    const BSTScrapHashMap<SubgraphIdentifier, SubgraphInspectionInfo> &arUniqueProjectAndSubGraphIDC,
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileLookupC, const DynamicIdleDataNames &arDynamicIdleNameReplacements,
    const BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData> > &arLoadedBehaviors,
    const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &arLipAnimationA, const char *apOutputBasePathC,
    AnimationBuildProcessDirectAtInterface &arDirectAtInterface, LockedUniqueFileSet *apLockedUniqueFileSet) {
    pUniqueProjectAndSubGraphID = &arUniqueProjectAndSubGraphIDC;
    pLooseFileLookup = &arLooseFileLookupC;
    pDynamicIdleNameReplacements = &arDynamicIdleNameReplacements;
    pLoadedBehaviors = &arLoadedBehaviors;
    pLipAnimationA = &arLipAnimationA;
    pOutputBasePath = apOutputBasePathC;
    pDirectAtInterface = &arDirectAtInterface;
    pLockedUniqueFileSet = apLockedUniqueFileSet;
}

void SubgraphJobNecessaryGlobalBuildData::Clear() {
    pUniqueProjectAndSubGraphID = nullptr;
    pLooseFileLookup = nullptr;
    pDynamicIdleNameReplacements = nullptr;
    pLoadedBehaviors = nullptr;
    pLipAnimationA = nullptr;
    pOutputBasePath = nullptr;
    pDirectAtInterface = nullptr;
    pLockedUniqueFileSet = nullptr;
}

UniqueChildInfo::UniqueChildInfo(const BSFixedString &arEventToReachNodeC, const BSFixedString &arStateVariableToSetC, const int aiStateIDC,
    const unsigned short ausChildSpeedInfoIDC, const bool abParentMirroredC)
    : EventToReachNode(arEventToReachNodeC), StateVariableToSet(arStateVariableToSetC), iStateID(aiStateIDC),
      usChildSpeedInfoID(ausChildSpeedInfoIDC), bParentMirrored(abParentMirroredC) {}

UniqueChildInfo::UniqueChildInfo(const UniqueChildInfo &arParentInfoC, const SpeedInformationChildInfo &arChildToCreateFromC, const bool abMirroredC,
    const bool bIsRedirectC)
    : iStateID(-1), usChildSpeedInfoID(arChildToCreateFromC.usSpeedInfoIndexC), bParentMirrored(arParentInfoC.bParentMirrored ^ abMirroredC) {
    EventToReachNode = arChildToCreateFromC.EventToReachNodeC;
    StateVariableToSet = arParentInfoC.StateVariableToSet;
    if (!StateVariableToSet.QEmpty()) {
        if (arChildToCreateFromC.iStateIDC != -1 && !bIsRedirectC)
            iStateID = arChildToCreateFromC.iStateIDC;
        else
            iStateID = arParentInfoC.iStateID;
    }
    if (bIsRedirectC) {
        const bool bnoEvent = EventToReachNode.QEmpty();
        EventToReachNode = arParentInfoC.EventToReachNode;
    }
}

void UniqueChildInfo::ClearEventVariableInfo() {
    EventToReachNode = BSFixedString::QEmptyString();
    StateVariableToSet = BSFixedString::QEmptyString();
}

UniqueChildInfo::UniqueChildInfo(const UniqueChildInfo &arCopy)
    : EventToReachNode(arCopy.EventToReachNode), StateVariableToSet(arCopy.StateVariableToSet), iStateID(arCopy.iStateID),
      usChildSpeedInfoID(arCopy.usChildSpeedInfoID), bParentMirrored(arCopy.bParentMirrored) {}

namespace {

bool GetFileTime(const char *apFilePath, const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup,
    _FILETIME &arFileTime) {
    bool breturnVal = false;
    BSStaticStringT<260> filePath, ext;
    AnimationSystemFileTimeInfo timeInfo;
    if (FilePathUtilities::SplitExt(apFilePath, filePath, ext) && arLooseFileToTimeLookup.GetAt(BSFixedString(filePath), timeInfo)) {
        arFileTime = timeInfo.FileTime;
        breturnVal = true;
    }
    return breturnVal;
}

bool IsFileNewer(const char *apFilePath, const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup,
    const _FILETIME &arFileTime) {
    _FILETIME fileModifyTime;
    return GetFileTime(apFilePath, arLooseFileToTimeLookup, fileModifyTime) && arFileTime < fileModifyTime;
}

bool ShouldExportBehaviorRelatedInfo(const char *apBehaviorFilename,
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup, const _FILETIME &arFileTime) {
    return bForceAllAnimationTextExportsS.Bool() || IsFileNewer(apBehaviorFilename, arLooseFileToTimeLookup, arFileTime);
}

CheckAnimationTime::CheckAnimationTime(const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup,
    const _FILETIME &arFileTimeToCompare)
    : rFileTimeToCompare(arFileTimeToCompare), rLooseFileToTimeLookup(arLooseFileToTimeLookup), bFoundNewerFile(false) {}

bool CheckAnimationTime::QFoundNewerFile() const {
    return bFoundNewerFile;
}

BSContainer::ForEachResult CheckAnimationTime::SubgraphClipDataOperator(const BSFixedString &, const BSFixedString &arAnimationFilePathC) const {
    if (!arAnimationFilePathC.QEmpty()) {
        BSStaticStringT<260> fileToCheck(arAnimationFilePathC);
        fileToCheck += BShkbHkxDBUtils::QHKTExtension();
        bFoundNewerFile = IsFileNewer(fileToCheck, rLooseFileToTimeLookup, rFileTimeToCompare);
    }
    return bFoundNewerFile ? BSContainer::Stop : BSContainer::Continue;
}

bool ShouldExportBoundAnimationInfo(const SubgraphIdentifier &arGraphIdentifier,
    const BSTObjectArena<CollectedAnimation, BSTObjectArenaScrapAlloc, 32> &arAnimationInIdleA,
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup) {
    bool breturnVal = true;
    _FILETIME storedDataModifiedTime;
    if (!bForceAllAnimationTextExportsS.Bool() &&
        AnimationClipDataSingleton::QInstance().GetSubgraphDataModifiedTime(arGraphIdentifier, storedDataModifiedTime))
        breturnVal = ShouldExportAnimationRelatedInfo(arGraphIdentifier, arAnimationInIdleA, arLooseFileToTimeLookup, storedDataModifiedTime);
    return breturnVal;
}

bool ShouldExportSyncAnimationInfo(const char *apBehaviorFilename, const SubgraphIdentifier &arGraphIdentifier,
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup) {
    _FILETIME storedDataModifiedTime;
    bool breturnVal = !BGSSynchronizedAnimationManager::QInstance().GetDataModifiedTime(arGraphIdentifier, storedDataModifiedTime);
    if (!breturnVal)
        breturnVal = ShouldExportBehaviorRelatedInfo(apBehaviorFilename, arLooseFileToTimeLookup, storedDataModifiedTime);
    return breturnVal;
}

bool ShouldExportDynamicIdleData(const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arWildcardAnimationA,
    const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup) {
    bool breturnVal = bForceAllAnimationTextExportsS.Bool();
    for (BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>::Iterator anim = arWildcardAnimationA.Begin();
         !breturnVal && anim != arWildcardAnimationA.End(); ++anim)
        breturnVal = arLooseFileToTimeLookup.QContainsKey(*anim);
    return breturnVal;
}

int GetBoundVariableFromNodeForPath(const hkbNode &arNode, const BSFixedString &arMemberPath, const hkbContext &arContext,
    BSFixedString &arVariableName) {
    int ivariableIndex = -1;
    arVariableName = BSFixedString::QEmptyString();
    hkbBehaviorGraph *plocalBehavior = arContext.getBehavior();
    hkbBehaviorGraphData *pgraphData = arContext.getRootBehavior() ? arContext.getRootBehavior()->getData() : nullptr;
    hkbBehaviorGraphStringData *pstringData = pgraphData ? pgraphData->getStringData() : nullptr;
    hkbVariableBindingSet *pbindings = arNode.getVariableBindings();
    for (int i = 0; pstringData && arVariableName.QEmpty() && pbindings && i < pbindings->numBindings(); ++i) {
        const hkbVariableBindingSet::Binding &binding = pbindings->getBinding(i);
        if (binding.m_bindingType == hkbVariableBindingSet::Binding::BINDING_TYPE_VARIABLE && arMemberPath == binding.m_memberPath &&
            binding.m_variableIndex >= 0 && binding.m_variableIndex < pstringData->m_variableNames.getSize()) {
            ivariableIndex = binding.m_variableIndex;
            if (plocalBehavior && plocalBehavior->getVariableIdMap())
                ivariableIndex = plocalBehavior->getVariableIdMap()->getExternal(ivariableIndex);
            if (ivariableIndex != -1)
                arVariableName << pstringData->m_variableNames[ivariableIndex].cString();
        }
    }
    return ivariableIndex;
}

bool CollectSyncEvents(const BSTArray<BSFixedString> &arEventNameA, BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSyncEventNameA) {
    bool breturnVal = false;
    for (const BSFixedString &eventName : arEventNameA) {
        static char SyncEventPrefixS[] = "pa_";
        static const unsigned __int64 uiSyncEventPrefixLengthS = BSstrlen(SyncEventPrefixS);
        int compareVal = BSstrnicmp(eventName, SyncEventPrefixS, uiSyncEventPrefixLengthS);
        if (compareVal == 0 && eventName.QLength() > uiSyncEventPrefixLengthS)
            breturnVal = AddUnique(arSyncEventNameA, eventName) != 0xFFFFFFFF || breturnVal;
    }
    return breturnVal;
}

bool CollectImportantEvents(const char *apBehaviorFilename, const char *apBaseProjectBehaviorFilepath, const BSTArray<BSFixedString> &arEventNameA,
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arImportantEventNameA) {
    bool breturnVal = CollectSyncEvents(arEventNameA, arImportantEventNameA);
    for (unsigned int uiaction = 0; uiaction < sizeof(InteractionsToQueryASC) / sizeof(InteractionsToQueryASC[0]); ++uiaction) {
        breturnVal = InteractionUtils::CollectIdlesForAction(apBehaviorFilename, apBaseProjectBehaviorFilepath, InteractionsToQueryASC[uiaction],
            arImportantEventNameA) || breturnVal;
    }
    for (unsigned int uievent = 0; uievent < arEventNameA.QSize(); ++uievent) {
        if (BGSAttackDataUtils::IsCombatEvent(arEventNameA[uievent]))
            breturnVal = AddUnique(arImportantEventNameA, arEventNameA[uievent]) != 0xFFFFFFFF || breturnVal;
    }
    return breturnVal;
}

bool IsValidEventToStore(const BSFixedString &arEvent) {
    return !strchr(arEvent, '\r') && !strchr(arEvent, '\n') && !BSstristr(arEvent.QString(), EventSubstringToIgnoreEventSC.QString());
}

MatchEventToClipGeneratorsFunctor::MatchEventToClipGeneratorsFunctor(const char *apEventName, const BSTArray<BSFixedString> &arEventNamesA,
    BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> *apOutputClipGeneratorInfoA)
    : EventData(apEventName), rEventNamesA(arEventNamesA), pOutputClipGeneratorInfoA(apOutputClipGeneratorInfoA) {}

bool MatchEventToClipGeneratorsFunctor::operator()(const hkbContext &arContext, float, hkbClipGenerator &arClipGenerator,
    BShkbUtils::RecursionParameters &arRecursionParams) {
    if (arRecursionParams.usUserData == 0 && ShouldIncludeBasedOnGeneratorName(arClipGenerator.m_name)) {
        EventData.ClipGeneratorNameA.Add(arClipGenerator.m_name.cString());
        if (pOutputClipGeneratorInfoA)
            AddClipGeneratorDataToArena(arContext, rEventNamesA, arClipGenerator, arClipGenerator.m_userData == 8, *pOutputClipGeneratorInfoA);
    }
    return true;
}

bool MatchEventToClipGeneratorsFunctor::operator()(const hkbContext &arContext, hkbStateMachine &arStateMachine, BShkbUtils::RecursionParameters &,
    BSScrapArray<BShkbUtils::StateRecursionData> &) {
    if (arStateMachine.m_startStateMode == hkbStateMachine::START_STATE_MODE_DEFAULT ||
        arStateMachine.m_startStateMode == hkbStateMachine::START_STATE_MODE_SYNC) {
        BSFixedString startStateVariableName;
        GetBoundVariableFromNodeForPath(arStateMachine, StartStateMemberPathNameSC, arContext, startStateVariableName);
        if (startStateVariableName == FixedStrings::strSyncLocomotionState)
            EventData.bMotionDriven = true;
    }
    return false;
}

const ImportantEventData &MatchEventToClipGeneratorsFunctor::QImportantEventData() const {
    return EventData;
}

bool MatchEventToClipGeneratorsFunctor::QSuccess() const {
    return !EventData.ClipGeneratorNameA.QEmpty();
}

bool MatchEventToClipGeneratorsFunctor::ShouldIncludeBasedOnGeneratorName(const hkStringPtr &arGeneratorNameC) {
    return static_cast<unsigned int>(arGeneratorNameC.getLength()) <= GeneratorPrefixToIgnoreEventDataSC.QLength() ||
        BSstrnicmp(arGeneratorNameC.cString(), GeneratorPrefixToIgnoreEventDataSC.QString(), GeneratorPrefixToIgnoreEventDataSC.QLength()) != 0;
}

void GetMatchDataFromTransition(const hkbContext &arContext, hkbStateMachine &arStateMachine, const BSFixedString &arEvent,
    const hkbStateMachine::TransitionInfo &arTransitionInfo, const BSTArray<BSFixedString> &arEventNamesA, BSTArray<ImportantEventData> &arInterestDataA,
    BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> *apOutputClipGeneratorInfoA) {
    BShkbUtils::StateMachineActivated activatedGeneratorData;
    if (!arTransitionInfo.m_flags.anyIsSet(hkbStateMachine::TransitionInfo::FLAG_DISABLED) && arContext.getRootBehavior() &&
        BShkbUtils::GetInformationFromTransitionInfo(arStateMachine, *arContext.getRootBehavior(), arContext.m_behavior, arTransitionInfo,
            activatedGeneratorData)) {
        hkbBehaviorGraphData *pgraphData = arContext.getRootBehavior()->getData();
        if (pgraphData && pgraphData->getStringData() && activatedGeneratorData.pGeneratorActivated) {
            BShkbUtils::GraphInspectionConfiguration findConfiguration(true, true, true, 0.0f);
            findConfiguration.bRecurseAllBlenderChildren = true;
            findConfiguration.bInitiallyInactive = true;
            findConfiguration.bCheckAllMSGChildren = true;
            MatchEventToClipGeneratorsFunctor clipAddingFunctor(arEvent, arEventNamesA, apOutputClipGeneratorInfoA);
            hkbContext tempContext(arContext);
            tempContext.m_behavior = activatedGeneratorData.pLocalRoot ? activatedGeneratorData.pLocalRoot : tempContext.m_behavior;
            if (BShkbUtils::GraphInspectionFromNode(findConfiguration, clipAddingFunctor, tempContext, *activatedGeneratorData.pGeneratorActivated) &&
                clipAddingFunctor.QSuccess())
                AddUnique(arInterestDataA, clipAddingFunctor.QImportantEventData());
        }
    }
}

FindEventClipGeneratorsFunctor::FindEventClipGeneratorsFunctor(const BSScrapArray<int> &arEventsToCheckA, const BSTArray<BSFixedString> &arEventNamesA,
    const bool aGraphDrivenC, BSTArray<ImportantEventData> &arInterestDataA,
    BSTObjectArena<AnimationClipDataSingleton::ClipGeneratorOutputData, BSTObjectArenaScrapAlloc, 32> &arOutputClipGeneratorInfoA)
    : rEventsToCheckA(arEventsToCheckA), rEventNamesA(arEventNamesA), rInterestDataA(arInterestDataA),
      rOutputClipGeneratorInfoA(arOutputClipGeneratorInfoA), GraphDrivenC(aGraphDrivenC) {}

FindEventClipGeneratorsFunctor::~FindEventClipGeneratorsFunctor() {}

bool FindEventClipGeneratorsFunctor::operator()(const hkbContext &arContextC, float, hkbClipGenerator &arClipGeneratorC,
    BShkbUtils::RecursionParameters &) {
    if (!GraphDrivenC)
        AddClipGeneratorDataToArena(arContextC, rEventNamesA, arClipGeneratorC, arClipGeneratorC.m_userData == 8, rOutputClipGeneratorInfoA);
    return true;
}

template <class T>
BSFile &OutputNumber(BSFile &arFile, T aNum, const char *apFormat) {
    char numberString[512];
    BSsprintf(numberString, sizeof(numberString), apFormat, aNum);
    unsigned __int64 uilen = BSstrlen(numberString);
    if (uilen)
        arFile.Write(numberString, uilen);
    return arFile;
}

void WriteBehaviorEventDataHelper(const char *apBehaviorFilepath, const char *apOutputFilepath, const BSFixedString &arWrappedBehavior,
    const BSTArray<ImportantEventData> &arFoundClipData) {
    BSStaticStringT<260> outputFile;
    BSStaticStringT<260> rootBehaviorName(apBehaviorFilepath);
    rootBehaviorName.MakeLower();
    unsigned int uicrc = 0;
    BSCRC32::GenerateCRC(uicrc, rootBehaviorName.QString(), rootBehaviorName.QLength(), BSCRC32::FORCE_CASE_NONE);
    outputFile.SPrintF("%u.txt", uicrc);
    WriteBehaviorEventData(apOutputFilepath, AnimationEventLookupSingleton::GetDataRelativePathForFiles(), outputFile, apBehaviorFilepath,
        arWrappedBehavior, arFoundClipData);
}

template <class T>
void WriteIndividualClipGeneratorInformation(BSFile &arOutputFile, const BSFixedString &arClipGeneratorName, const T &arClipGeneratorInfo) {
    SaveLoadBinaryHelpers::SaveFixedString(arOutputFile, arClipGeneratorName);
    SaveLoadBinaryHelpers::SaveFixedString(arOutputFile, arClipGeneratorInfo.QBoundAnimation());
    NiStreamSaveBinary<const float>(arOutputFile, arClipGeneratorInfo.QSpeed());
    NiStreamSaveBinary<const float>(arOutputFile, arClipGeneratorInfo.QCropStartTime());
    NiStreamSaveBinary<const float>(arOutputFile, arClipGeneratorInfo.QCropEndTime());
    NiStreamSaveBinary<const bool>(arOutputFile, arClipGeneratorInfo.QMirrored());
    NiStreamSaveBinary<const bool>(arOutputFile, arClipGeneratorInfo.QDynamicallyLoadedClip());
    NiStreamSaveBinary<const unsigned int>(arOutputFile, arClipGeneratorInfo.QNumEvents());
    arClipGeneratorInfo.ForEachEvent([&arOutputFile](const BSFixedString &arEventName, const BSTTuple<float, bool> &arEventInfoC) -> BSContainer::ForEachResult {
        SaveLoadBinaryHelpers::SaveFixedString(arOutputFile, arEventName);
        NiStreamSaveBinary(arOutputFile, arEventInfoC.First);
        NiStreamSaveBinary(arOutputFile, arEventInfoC.Second);
        return BSContainer::Continue;
    });
}

BSFixedString DefaultDataDirectoryPrefixSC("Data\\Meshes");

BSFixedString ToLinkBehaviorFileSuffixSC("_ToLink.txt");

void OutputBehaviorFilesToLink(const char *apBehaviorFilenameC, const char *apRootFilepathC,
    const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arUniqueGraphNameAC) {
    if (arUniqueGraphNameAC.QSize() > 1) {
        BSStaticStringT<260> behaviorsToLinkFileToWrite, behaviorPath, unused;
        FilePathUtilities::SplitPath(apBehaviorFilenameC, behaviorPath, unused);
        FilePathUtilities::SplitExt(apBehaviorFilenameC, behaviorsToLinkFileToWrite, unused);
        FilePathUtilities::Join(DefaultDataDirectoryPrefixSC, behaviorsToLinkFileToWrite, behaviorsToLinkFileToWrite);
        if (apRootFilepathC)
            FilePathUtilities::Join(apRootFilepathC, behaviorsToLinkFileToWrite, behaviorsToLinkFileToWrite);
        behaviorsToLinkFileToWrite += ToLinkBehaviorFileSuffixSC;
        BSResource::LooseFileLocation outputPath(".\\");
        outputPath.DeleteFile(behaviorsToLinkFileToWrite);
        BSFile outBehaviorsToLink(behaviorsToLinkFileToWrite, NiFile::WRITE_ONLY, 0x2800, true);
        bool bfirst = true;
        arUniqueGraphNameAC.ForEach([&bfirst, &outBehaviorsToLink, &behaviorPath](const BSFixedString &arFileToLinkC) -> BSContainer::ForEachResult {
            BSStaticStringT<260> relativePath;
            if (!bfirst && !arFileToLinkC.QEmpty() && FilePathUtilities::RelPath(arFileToLinkC, behaviorPath, relativePath))
                outBehaviorsToLink << relativePath << "\n";
            bfirst = false;
            return BSContainer::Continue;
        });
        outBehaviorsToLink.Close();
    }
}

bool ShouldAddAnimationPathFromIdle(const char *apAnimationFilename, bool aOnlyAllowReplacementSymbolIdles) {
    return !aOnlyAllowReplacementSymbolIdles || strchr(apAnimationFilename, DynamicIdleDataSingleton::QReplaceSymbol());
}

void CollectLipAnimationsSubgraph(const SubgraphIdentifier &arIdentifierC,
    const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &arLipAnimationA,
    BSTObjectArena<CollectedAnimation, BSTObjectArenaScrapAlloc, 32> &arAnimationNameA) {
    for (const BSTTuple<BSFixedString, SubgraphIdentifier> &lipAnimation : arLipAnimationA) {
        if (arIdentifierC == lipAnimation.Second)
            AddUniqueBindingInfo(arAnimationNameA, lipAnimation.First, false);
    }
}

float CalculateDistanceBetweenPointAndLine(const hkVector4f &arvPoint, const BSTTuple<const hkVector4f, const hkVector4f> &arvLine, float afPercent) {
    hkVector4f linePoint;
    linePoint.setSub4(arvLine.Second, arvLine.First);
    linePoint.mul4(hkSimdFloat32(afPercent));
    linePoint.add3clobberW(arvLine.First);
    linePoint.sub3clobberW(arvPoint);
    return linePoint.length3();
}

float FindMaxErrorBetweenLineAndPoints(const float afTimePerFrameC, int aiStart, int aiEnd, const hkaAnimation &arAnimation) {
    float fmaxError = 0.0f;
    const float fstartTime = aiStart * afTimePerFrameC;
    const float fendTime = aiEnd * afTimePerFrameC;
    hkQsTransformf extractedTransform;
    arAnimation.getExtractedMotionReferenceFrame(fstartTime, extractedTransform);
    hkVector4f vstartTranslation(extractedTransform.m_translation);
    arAnimation.getExtractedMotionReferenceFrame(fendTime, extractedTransform);
    const float ftimeDiff = fendTime - fstartTime;
    BSTTuple<const hkVector4f, const hkVector4f> line(vstartTranslation, extractedTransform.m_translation);
    for (int i = aiStart + 1; i < aiEnd; ++i) {
        const float fnow = i * afTimePerFrameC;
        arAnimation.getExtractedMotionReferenceFrame(fnow, extractedTransform);
        const float fcurrentError = CalculateDistanceBetweenPointAndLine(extractedTransform.m_translation, line, (fnow - fstartTime) / ftimeDiff);
        if (fcurrentError > fmaxError)
            fmaxError = fcurrentError;
    }
    return fmaxError;
}

void FindTranslationIndexes(const hkaAnimation &arAnimation, const float afTimePerFrameC, BSScrapArray<int> &arConstantVelocityTranslationA) {
    int istartPoint = 0;
    for (int i = istartPoint + 2; i < arAnimation.getNumOriginalFrames(); ++i) {
        const float fcurrentDistanceError = FindMaxErrorBetweenLineAndPoints(afTimePerFrameC, istartPoint, i, arAnimation);
        if (fcurrentDistanceError > fMaximumAnimationTranslationDistanceErrorS.Float()) {
            arConstantVelocityTranslationA.Add(i - 1);
            istartPoint = i - 1;
        }
    }
    arConstantVelocityTranslationA.Add(arAnimation.getNumOriginalFrames() - 1);
}

void CalculateAnimationBindingMovement(AnimationBindingMovementInfo &arInfo) {
    const hkaAnimation *panimation = arInfo.rBinding.m_animation;
    if (panimation && panimation->getNumOriginalFrames() > 1) {
        const float ftimePerFrame = panimation->m_duration / (panimation->getNumOriginalFrames() - 1);
        if (panimation->hasExtractedMotion()) {
            FindTranslationIndexes(*panimation, ftimePerFrame, arInfo.IndexToTranslationA);
            FindRotationIndexes(*panimation, ftimePerFrame, arInfo.IndexToRotationA);
        }
    }
}

CollectAnimationsBindingsForSubgraph::~CollectAnimationsBindingsForSubgraph() {}

CollectImportantClipGenerators::CollectImportantClipGenerators(BSTScrapSet<BSFixedString> &arClipGeneratorSet) : rClipGeneratorSet(arClipGeneratorSet) {}

BSContainer::ForEachResult CollectImportantClipGenerators::AnimationEventDataOperator(const ImportantEventData &arEventData) {
    for (const BSFixedString &clipGeneratorName : arEventData.ClipGeneratorNameA)
        rClipGeneratorSet.AddElementUnique(clipGeneratorName);
    return BSContainer::Continue;
}

void ClearEventQueue(hkbContext &arContext) {
    hkbEventQueue *peventQueue = arContext.getEventQueue();
    if (peventQueue)
        peventQueue->clear();
}

void DeactivateGraph(hkbCharacter &arCharacter, hkRefPtr<hkbBehaviorGraph> &aspShallowClone) {
    BSASSERT(2446, aspShallowClone == arCharacter.getBehavior(), "Precondition: The character & smart pointer should point to the same behavior.");
    if (aspShallowClone) {
        hkbContext context(&arCharacter, static_cast<hkbPhysicsInterface *>(nullptr), nullptr);
        aspShallowClone->deactivate(context);
        ClearEventQueue(context);
        aspShallowClone = nullptr;
        arCharacter.setBehavior(nullptr);
        arCharacter.setAnimationBindingSet(nullptr);
        if (arCharacter.accessSetup())
            arCharacter.accessSetup()->m_animationBindingSet = nullptr;
    }
}

void SettleGraph(hkbContext &arContext, hkbBehaviorGraph &arRootGraph) {
    for (unsigned int ui = 0; ui < 8; ++ui)
        arRootGraph.update(arContext, fGraphTimeStepSC);
}

GenerateSpeedInformationFunctor::~GenerateSpeedInformationFunctor() {}

bool GenerateSpeedInformationFunctor::QSuccess() const {
    return bSuccess;
}

bool GenerateSpeedInformationFunctor::operator()(const hkbContext &, hkbModifier &arModifier, BShkbUtils::RecursionParameters &arRecursionParams) {
    if (arModifier.getType() == HKB_NODE_TYPE_MIRROR_MODIFIER && arRecursionParams.usUserData > 0 && arRecursionParams.usUserData < rSpeedInfoA.QSize())
        rSpeedInfoA[arRecursionParams.usUserData].bMirrored = !rSpeedInfoA[arRecursionParams.usUserData].bMirrored;
    return true;
}

bool GenerateSpeedInformationFunctor::GetOrCreateChildIndex(const hkbContext &arContext, const hkbNode &arNode, unsigned short &arsID) {
    bool breturnVal = false;
    BSStaticStringT<260> behaviorPrependedName;
    BShkbUtils::CreateBehaviorPrependedName(arContext.m_behavior, arNode.m_name, behaviorPrependedName);
    BSFixedString lookupName(behaviorPrependedName);
    if (!StateToInfoMap.GetAt(lookupName, arsID)) {
        arsID = usNextInfoID++;
        StateToInfoMap.SetAt(lookupName, arsID);
        rSpeedInfoA.Add();
        BSASSERT(3216, rSpeedInfoA.QSize() - 1 == arsID, "Postcondition: The speed info and IDs have gotten out of sync!");
        breturnVal = true;
    }
    return breturnVal;
}

bool GetSpeedSampleDataForSpeedInformationIndex(const unsigned short ausIndexC,
    const BSScrapArray<BSTTuple<BSSpeedSampleStateData, bool> > &arSpeedSampleDataC, const BSTTuple<BSSpeedSampleStateData, bool> *&arpStateData) {
    unsigned int uiindex = Find(arSpeedSampleDataC, ausIndexC, 0,
        [](const BSTTuple<BSSpeedSampleStateData, bool> &arSpeedSample, const unsigned short ausValueC) -> bool {
            return arSpeedSample.First.iState == ausValueC;
        });
    BSASSERT(3234, uiindex != 0xFFFFFFFF, "Precondition: Speed sampling was performed but unable to find it?");
    if (uiindex < arSpeedSampleDataC.QSize()) {
        arpStateData = &arSpeedSampleDataC[uiindex];
        return true;
    }
    return false;
}

bool AddUniqueChildToSet(BSScrapArray<UniqueChildInfo> &arChildSetA, const UniqueChildInfo &arChildInfoC) {
    bool breturnVal = false;
    unsigned int uiindex = Find(arChildSetA, arChildInfoC, 0, [](const UniqueChildInfo &arInfoInArrayC, const UniqueChildInfo &arInfoToCompareC) -> bool {
        return arInfoInArrayC.usChildSpeedInfoID == arInfoToCompareC.usChildSpeedInfoID &&
            arInfoInArrayC.bParentMirrored == arInfoToCompareC.bParentMirrored;
    });
    if (uiindex == 0xFFFFFFFF) {
        arChildSetA.Add(arChildInfoC);
        breturnVal = true;
    } else {
        if (!arChildInfoC.EventToReachNode.QEmpty() && arChildSetA[uiindex].EventToReachNode != arChildInfoC.EventToReachNode)
            BSWARNING(WARN_ANIMATION, "The same child with two different events to reach them was found.");
        if (!arChildInfoC.StateVariableToSet.QEmpty() && arChildSetA[uiindex].StateVariableToSet != arChildInfoC.StateVariableToSet)
            BSWARNING(WARN_ANIMATION, "The same child with two different state variables to reach them was found.");
        if (!arChildInfoC.StateVariableToSet.QEmpty() && arChildSetA[uiindex].iStateID != arChildInfoC.iStateID)
            BSWARNING(WARN_ANIMATION, "The same child with two different state IDs to reach them was found.");
    }
    return breturnVal;
}

void GenerateUniqueChildrenSet(const BSScrapArray<SpeedInformationChildInfo> &arChildA, const UniqueChildInfo &arParentInfoC,
    const BSFixedString &arStateVariableToSetC, const bool abMirroredC, BSScrapArray<UniqueChildInfo> &arChildSetA) {
    UniqueChildInfo parentInfo(arParentInfoC);
    if (!arStateVariableToSetC.QEmpty())
        parentInfo.StateVariableToSet = arStateVariableToSetC;
    arChildA.ForEach([&arChildSetA, &parentInfo, &abMirroredC](const SpeedInformationChildInfo &arSpeedInfoChildC) -> BSContainer::ForEachResult {
        UniqueChildInfo newInfo(parentInfo, arSpeedInfoChildC, abMirroredC, false);
        AddUniqueChildToSet(arChildSetA, newInfo);
        return BSContainer::Continue;
    });
}

bool MakeCollectionAnimationSpeedContour(const UniqueChildInfo &arChildInfoC,
    const BSScrapArray<BSTSmartPointer<AnimationSpeedContour> > &arContourCollectionAC, const bool abDirectionCollectionC,
    BSTSmartPointer<AnimationSpeedContour> &aspSpeedContour) {
    bool breturnVal = false;
    if (!arContourCollectionAC.QEmpty()) {
        aspSpeedContour =
            BSTCreateFactoryManager<BSFixedString, AnimationSpeedContour, 32>::Create(CollectionAnimationSpeedContour::GetContourClassName());
        CollectionAnimationSpeedContour *pcollectionAnimationSpeedContour = static_cast<CollectionAnimationSpeedContour *>(GetPtr(aspSpeedContour));
        breturnVal = pcollectionAnimationSpeedContour && pcollectionAnimationSpeedContour->InitializeContour(arChildInfoC.EventToReachNode,
            arChildInfoC.StateVariableToSet, arChildInfoC.iStateID, arContourCollectionAC, abDirectionCollectionC);
    }
    return breturnVal;
}

bool GetDirectionAndSpeedForSpeedInformation(const BSScrapArray<SpeedInformation> &arSpeedInfoAC,
    const BSScrapArray<BSTTuple<BSSpeedSampleStateData, bool> > &arSpeedSampleDataC, const unsigned short ausIndexC, bool abMirrored, float &arfSpeed,
    float &arfDirection) {
    bool breturnVal = false;
    if (ausIndexC < arSpeedInfoAC.QSize()) {
        const SpeedInformation &rspeedInfoC = arSpeedInfoAC[ausIndexC];
        abMirrored = abMirrored ^ rspeedInfoC.bMirrored;
        if (rspeedInfoC.eNodeType == HKB_NODE_TYPE_CLIP_GENERATOR) {
            if ((rspeedInfoC.MovementVector.x != 0.0f || rspeedInfoC.MovementVector.y != 0.0f) && rspeedInfoC.fDuration > fGraphTimeStepSC) {
                arfDirection = rspeedInfoC.MovementVector.GetZAngleFromVector();
                BSWrap(arfDirection, -PI, PI);
                arfDirection = abMirrored ? -arfDirection : arfDirection;
                arfSpeed = rspeedInfoC.MovementVector.Length() / rspeedInfoC.fDuration;
                if (!rspeedInfoC.NodeTypeSpecificVariableName.QEmpty())
                    arfSpeed *= 1.0f - fSpeedPercentageToAdjustWhenSortingForPlaybackMultSC;
                breturnVal = true;
            }
        } else if (rspeedInfoC.bSpeedSamplingRoot) {
            const BSTTuple<BSSpeedSampleStateData, bool> *pstateData = nullptr;
            if (GetSpeedSampleDataForSpeedInformationIndex(ausIndexC, arSpeedSampleDataC, pstateData) &&
                pstateData->First.fDirectionMin == pstateData->First.fDirectionMax) {
                arfDirection = pstateData->First.fDirectionMin;
                arfSpeed = (pstateData->First.fInputSpeedMin + pstateData->First.fInputSpeedMax) * 0.5f;
                breturnVal = true;
            }
        }
    }
    return breturnVal;
}

void WriteSpeedInformation(const char *apOutputFilebase, const char *apOutputRelativePath, const unsigned __int64 aulIdentifierC,
    const AnimationSpeedInformation &arAnimationSpeedInfo) {
    BSStaticStringT<260> outputFilepath, outputFilename;
    outputFilename.SPrintF("%llu.txt", aulIdentifierC);
    FilePathUtilities::Join(apOutputFilebase, apOutputRelativePath, outputFilepath);
    BSResource::LooseFileLocation outputPath(outputFilepath);
    outputPath.DeleteFile(outputFilename);
    FilePathUtilities::Join(outputFilepath, outputFilename, outputFilepath);
    BSFile outFile(outputFilepath, NiFile::WRITE_ONLY, 0x2800, true);
    if (outFile)
        arAnimationSpeedInfo.SaveBinary(outFile);
}

StanceDataConditionFunctor::StanceDataConditionFunctor(const TESRace *apRace, ACTOR_STANCE aeStance, bool abWeaponDrawn, unsigned int auiEquipIndex)
    : pContext(nullptr), pRace(apRace), eStance(aeStance), bWeaponDrawn(abWeaponDrawn), uiEquipIndex(auiEquipIndex) {}

StanceDataConditionFunctor::StanceDataConditionFunctor(const hkbContext &arContext, const TESRace *apRace, ACTOR_STANCE aeStance, bool abWeaponDrawn,
    unsigned int auiEquipIndex)
    : pContext(&arContext), pRace(apRace), eStance(aeStance), bWeaponDrawn(abWeaponDrawn), uiEquipIndex(auiEquipIndex) {}

GraphID::GraphID() : iID(INT_MAX) {}

GraphID::GraphID(const BSFixedString &arName, int aiID) : Name(arName), iID(aiID) {}

GraphID::GraphID(const BSFixedString &arName, const BSTHashMap<BSFixedString, int> &arIDMap) : Name(arName), iID(INT_MAX) {
    if (!QEmpty())
        arIDMap.GetAt(arName, iID);
}

bool GraphID::QValid() const {
    return iID != INT_MAX;
}

bool GraphID::QEmpty() const {
    return Name.QEmpty();
}

bool GraphID::operator==(const BSFixedString &arName) const {
    return Name == arName;
}

StanceModifierData::StanceModifierData(ACTOR_STANCE_MODIFIER aeStanceModifier, const GraphID &arEnterEvent)
    : eStanceModifier(aeStanceModifier), EnterEvent(arEnterEvent) {}

AttackEventData::AttackEventData(unsigned int auiAttackType, unsigned int auiEquipIndex, const GraphID &arStartEvent, const GraphID &arStopEvent)
    : uiAttackType(auiAttackType), uiEquipIndex(auiEquipIndex), StartEvent(arStartEvent), StopEvent(arStopEvent) {}

StanceEventData::StanceEventData(ACTOR_STANCE aeStance, const GraphID &arEnterEvent) : eStance(aeStance), EnterEvent(arEnterEvent) {}

bool SendEvent(hkbContext &arContext, const GraphID &arEvent) {
    bool bresult = false;
    if (arEvent.QValid() && CheckEvent(arContext, arEvent)) {
        if (uiDebugOutputLevel >= 3) {
            BSCoreMessage::DebugString("Sending event '%s':", arEvent.Name.QString());
            DebugActiveNodes(arContext, nullptr, nullptr, true);
            if (uiDebugOutputLevel >= 4)
                DebugVariables(arContext);
        }
        arContext.m_eventTriggeredTransition = false;
        arContext.getCharacter()->getBehavior()->handleEvent(arContext, hkbEvent(arEvent.iID, nullptr, nullptr));
        bresult = arContext.m_eventTriggeredTransition;
        if (!bresult)
            BSWARNING(WARN_ANIMATION, "Event '%s' failed during stance data generation for graph: %s", arEvent.Name.QString(),
                arContext.getCharacter()->getBehavior()->m_name.cString());
    } else if (arEvent.QEmpty())
        bresult = true;
    return bresult;
}

void UpdateGraphStep(hkbContext &arContext, hkbBehaviorGraph &arGraph, float afTime) {
    arGraph.update(arContext, afTime);
    if (uiDebugOutputLevel >= 5) {
        BSCoreMessage::DebugString("---Updating Graph:");
        DebugActiveNodes(arContext, nullptr, nullptr, true);
        if (uiDebugOutputLevel >= 6)
            DebugVariables(arContext);
        BSCoreMessage::DebugString("---Finished Updating Graph");
    }
}

void UpdateGraph(hkbContext &arContext, float afTime, float afTimeStep, hkbGeneratorOutput &arOutput) {
    hkbBehaviorGraph *pgraph = arContext.getCharacter()->getBehavior();
    float ftime = 0.0f;
    while (ftime < afTime) {
        UpdateGraphStep(arContext, *pgraph, afTimeStep);
        HandleGraphEvents(arContext, *pgraph);
        ftime += afTimeStep;
        pgraph->generate(arContext, arOutput, false, 0.0f, false);
    }
}

bool FindAnimationEvent(hkbContext &arContext, const GraphID &arEvent, const GraphID &arFindEvent, hkbEventPayload *&arpEventPayload,
    hkbGeneratorOutput &arOutput) {
    bool bresult = false;
    if (SendEvent(arContext, arEvent)) {
        bresult = UpdateGraphForEvent(arContext, fStanceDataFindEventUpdateTime.Float(), fStanceDataFindEventUpdateTimeStep.Float(), arFindEvent,
            arpEventPayload, arOutput);
        if (!bresult)
            BSWARNING(WARN_ANIMATION, "Failed to find event '%s' when triggering event '%s' for behavior '%s'", arFindEvent.Name.QString(),
                arEvent.Name.QString(), arContext.getCharacter()->getBehavior()->m_name.cString());
        else if (uiDebugOutputLevel >= 1) {
            BSCoreMessage::DebugString("Found animation event '%s' for event '%s':", arFindEvent.Name.QString(), arEvent.Name.QString());
            DebugActiveNodes(arContext, nullptr, nullptr, true);
        }
    }
    return bresult;
}

RaceSubGraphAnimationTextDataExportFunctor::RaceSubGraphAnimationTextDataExportFunctor(BSTScrapHashMap<SubgraphIdentifier,
                                                                                       SubgraphInspectionInfo> &arUniqueProjectAndSubGraphID, BSTScrapSet<BSFixedString> &arUniqueBehaviorName, const BSTScrapHashMap<BSFixedString, AnimationSystemFileTimeInfo> &arLooseFileToTimeLookup, const DynamicIdleDataNames &arDynamicIdleNameReplacements, const BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &arLipAnimationA, const char *apOutputFilepath, const char *apLooseFilePathC, bool abGenerateSpeedContourC, BSJobs::JobList &arJobList, BSTObjectArena<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *, BSResource::EntryDBTraits<BShkbHkxDB::DBTraits, BSResource::EntryDB<BShkbHkxDB::DBTraits> >::CArgs>, BSResource::EntryDB<BShkbHkxDB::DBTraits> >, BSTObjectArenaScrapAlloc, 32> &arProjectCharacterAndBehaviorHandles, BSTScrapHashMap<BSFixedString, BSTSmartPointer<LoadedBehaviorData, BSTSmartPointerIntrusiveRefCount> > &arLoadedBehaviorMap, AnimationBuildProcessDirectAtInterface &arDirectAtInterface, LockedUniqueFileSet &arLockedUniqueFileSet) : rUniqueProjectAndSubGraphID(arUniqueProjectAndSubGraphID), rUniqueBehaviorName(arUniqueBehaviorName), rLooseFileToTimeLookup(arLooseFileToTimeLookup), rDyanmicIdleNameReplacements(arDynamicIdleNameReplacements), rLipAnimationA(arLipAnimationA), rJobList(arJobList), rProjectCharacterAndBehaviorHandles(arProjectCharacterAndBehaviorHandles), rLoadedBehaviorMap(arLoadedBehaviorMap), rDirectAtInterface(arDirectAtInterface), rLockedUniqueFileSet(arLockedUniqueFileSet), pCurrentRace(0), pCharacter(0), pOutputFilepath(apOutputFilepath), pLooseFilepathC(apLooseFilePathC), bFirstOnly(false), bGraphDriven(false), bGenerateSpeedContourC(abGenerateSpeedContourC), AnyDataChanged(false) {}

RaceSubGraphAnimationTextDataExportFunctor::~RaceSubGraphAnimationTextDataExportFunctor() {}

void RaceSubGraphAnimationTextDataExportFunctor::SetCharacterSpecificData(const TESRace &arRace, hkbCharacter *apCharacter,
                                                                          bool abFirstOnly, bool abGraphDriven,
                                                                          BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc,
                                                                          32> &arUniqueGraphNameA) {
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> *pTObjectArena;
    if (apCharacter) {
        pCurrentRace = &arRace;
        pTObjectArena = &arUniqueGraphNameA;
    } else {
        pCurrentRace = 0;
        pTObjectArena = 0;
    }
    pUniqueGraphNameA = pTObjectArena;
    pCharacter = apCharacter;
    bGraphDriven = abGraphDriven;
    bFirstOnly = abFirstOnly;
}

bool RaceSubGraphAnimationTextDataExportFunctor::QAnyDataChanged() const {
    return AnyDataChanged;
}

AnimationTextDataExport::~AnimationTextDataExport() {}

BSFixedString LipAnimGenDir("Data\\Sound\\Voice\\Fallout4.esm\\");

BSFixedString LipDirFromMesh("Sound\\Voice\\Fallout4.esm");

FindUniqueNPCForVoiceType::FindUniqueNPCForVoiceType(const BGSVoiceType &arVoiceType) : rVoiceType(arVoiceType), pNPC(0), pRace(0) {}

TESNPC *FindUniqueNPCForVoiceType::QNPC() const {
    return pNPC;
}

DirWalkForEachLooseAnim::DirWalkForEachLooseAnim(BSScrapArray<BSTTuple<BSFixedString, SubgraphIdentifier> > &arCollectionA) :
                                                 rCollectionA(arCollectionA) {}

int FixedStringSortFunctor(const BSFixedString &arArg1, const BSFixedString &arArg2) {
    return _stricmp(arArg1.QString(), arArg2.QString());
}

bool IsErrorCodeSuccess(const BSResource::ErrorCode &arErrorCodeC) {
    return arErrorCodeC == BSResource::EC_BUSY || arErrorCodeC == BSResource::EC_NONE;
}

}  // namespace
