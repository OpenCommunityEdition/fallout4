#include <math.h>
#include <string.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/bsbehaviorgraphextradata.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bssystemdir.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/animation/bgsanimationsystemutils.local.h"
#include "gamebryo/corelibs/nianimation/nicontrollermanager.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/animationsystemutils.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

namespace AnimationSystemUtils { bool GetTimesForClipDataFromEvent(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, const BSFixedString &arEventName, float &arfTime, float &arfCurrentTime, bool abRelativeToCurrent); }
namespace AnimationSystemUtils { bool SumAnimationDataToTime(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, float afTime, NiPoint3 &arTranslate, NiQuaternion &arRotation); }
namespace AnimationSystemUtils { float GetAnimationEndTime(const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData); }
extern SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName;
extern SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition;
namespace FilePathUtilities { bool NormPath(const char *apFilePath, BSStaticStringT<260> &arsNormPath, bool abUseBackslashes); }
namespace FilePathUtilities { bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName, BSStaticStringT<260> &arsFileName); }
namespace AnimationFileLookupSingleton { bool GetProjectRootBehavior(const BSFixedString &arProject, BSFixedString &arRootBehavior); }
namespace FilePathUtilities { bool SplitExt(const char *apFilePath, BSStaticStringT<260> &arsRootName, BSStaticStringT<260> &arsExtension); }
namespace { extern BGSDefaultObject ActionInitializeToBaseStateDO_SC; }
namespace { extern BGSDefaultObject ActionInstantInitializeToBaseStateDO_SC; }
namespace { extern BGSDefaultObject ActionInstantAttackReset_DO; }
namespace { extern BGSDefaultObject ActionIdleFlavorDO_SC; }
namespace { extern BGSDefaultObject ActionChangeAnimArchetypeDO_SC; }
namespace { extern BGSDefaultObject ActionChangeAnimFlavorDO_SC; }
namespace { extern BGSDefaultObject ActionEnterDialogueCameraStateDO_SC; }
namespace { extern BGSDefaultObject ActionDeferredKillDO_SC; }
namespace { extern BGSDefaultObject ActionUnconsciousStateStartDO_SC; }
namespace { extern BGSDefaultObject ActionUnconsciousStateEndDO_SC; }
namespace { extern BGSDefaultObject ActionPerkCannibalDO_SC; }
namespace { extern BGSDefaultObject ActionPerkSandmanDO_SC; }
namespace { extern BGSDefaultObject ActionFlinchStartDO_SC; }
namespace { extern BGSDefaultObject RobotModCameraSwitchDO_SC; }
namespace { extern BGSDefaultObject IdleMaleToFemaleSwitchDO_SC; }
namespace { extern BGSDefaultObject IdleFemaleToMaleSwitchDO_SC; }
namespace { extern BGSDefaultObject IdleFemaleFrontBodyMenuDO_SC; }
namespace { extern BGSDefaultObject IdleMaleFrontBodyMenuDO_SC; }
namespace { extern BGSDefaultObject IdleSurgeryMenuBodyCamStartDO_SC; }
namespace { extern BGSDefaultObject IdleSurgeryMenuBodyCamEndDO_SC; }
namespace { extern BSTSmartPointer<BShkbHkxDB::QueuedHandles, BSTSmartPointerGamebryoRefCount> spQueuedAnimationTextData; }

namespace {

BGSDefaultObject ActionInitializeToBaseStateDO_SC("ActionInitializeToBaseState_DO", 6,
    "The action to get called to reinitialize the graph into it's current default state.");

BGSDefaultObject ActionInstantInitializeToBaseStateDO_SC("ActionInstantInitializeToBaseState_DO", 6,
    "The action to get called to reinitialize the graph into it's current default state instantly.");

BGSDefaultObject ActionIdleFlavorDO_SC("ActionIdleFlavor_DO", 6, "The action to get called to play a flavor idle.");

BGSDefaultObject ActionChangeAnimArchetypeDO_SC("ActionChangeAnimArchetype_DO", 6,
    "The action to get called to transition to a new anim archetype.");

BGSDefaultObject ActionChangeAnimFlavorDO_SC("ActionChangeAnimFlavor_DO", 6,
    "The action to get called to transition to a new anim flavor type.");

BGSDefaultObject ActionEnterDialogueCameraStateDO_SC("ActionEnterDialogueCameraState_DO", 6,
    "The action to get called when entering the dialogue camera state.");

BGSDefaultObject ActionDeferredKillDO_SC("ActionDeferredKill_DO", 6, "The action to get called when a deferred kill occurs.");

BGSDefaultObject ActionUnconsciousStateStartDO_SC("ActionUnconsciousStateStart_DO", 6,
    "The action that gets called when entering into the unconscious state.");

BGSDefaultObject ActionUnconsciousStateEndDO_SC("ActionUnconsciousStateEnd_DO", 6,
    "he action that gets called when exiting from the unconscious state.");

BGSDefaultObject ActionInstantAttackReset_DO("ActionInstantAttackReset_DO", 6,
    "The action to call when you only want to instant reset the graph's attack state.");

BGSDefaultObject ActionPerkCannibalDO_SC("ActionPerkCannibal_DO", 6, "The action that gets called when beginning the cannibal state.");
BGSDefaultObject ActionPerkSandmanDO_SC("ActionPerkSandman_DO", 6, "The action that gets called when beginning a sandman kill.");

BGSDefaultObject ActionFlinchStartDO_SC("ActionFlinchStart_DO", 6,
    "The action that gets called when an actor has been hit with a basic damaging attack.");

BGSDefaultObject RobotModCameraSwitchDO_SC("RobotModCameraSwitchDO_SC", 6,
    "The action that gets called when the player presses a camera switch button in robot mod menu.");

BGSDefaultObject IdleFemaleToMaleSwitchDO_SC("IdleFemaleToMaleSwitch_DO", 81, "Chargen Only: The idle to change the female to male");
BGSDefaultObject IdleMaleToFemaleSwitchDO_SC("IdleMaleToFemaleSwitch_DO", 81, "Chargen Only: The idle to change the male to female.");

BGSDefaultObject IdleFemaleFrontBodyMenuDO_SC("IdleFemaleFrontBodyMenu_DO", 81,
    "Chargen Only: The idle to change the camera/actor into female body modification mode.");

BGSDefaultObject IdleMaleFrontBodyMenuDO_SC("IdleMaleFrontBodyMenu_DO", 81,
    "Chargen Only: The idle to change the camera/actor into male body modification mode.");

BGSDefaultObject IdleSurgeryMenuBodyCamStartDO_SC("IdleSurgeryMenuBodyCamStart_DO", 81,
    "Plastic Surgery: The idle to change the camera/actor into male body modification mode.");

BGSDefaultObject IdleSurgeryMenuBodyCamEndDO_SC("IdleSurgeryMenuBodyCamEnd_DO", 81,
    "Plastic Surgery: The idle to change the camera/actor out of male body modification mode.");

SettingT<INISettingCollection> bApplyFootSyncVelocityChangeS("bApplyFootSyncVelocityChange:Animation", true);
SettingT<INISettingCollection> fMaxVelocityChangePercentS("fMaxVelocityAdjustPercent:Animation", 0.3f);
BSTSmallArray<BSFixedString, 4> SyncPointEventNames;

float ConvertToClipTime(const AnimationSystemUtils::UtilsClipData &arClipData, float afTime) {
    if (arClipData.fPlaybackSpeed > 0.0f)
        return arClipData.fPlaybackSpeed * afTime + arClipData.pClipData->QCropStartTime();
    return arClipData.fPlaybackSpeed * afTime + arClipData.pAnimData->QDuration() - arClipData.pClipData->QCropStartTime();
}

float ConvertFromClipTime(const AnimationSystemUtils::UtilsClipData &arClipData, float afTime) {
    if (arClipData.fPlaybackSpeed > 0.0f)
        return (afTime - arClipData.pClipData->QCropStartTime()) / arClipData.fPlaybackSpeed;
    return (afTime - arClipData.pAnimData->QDuration() + arClipData.pClipData->QCropStartTime()) / arClipData.fPlaybackSpeed;
}

}  // namespace

SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphPathAddition("strPlayerCharacterBehavior1stPGraphPathAddition:Animation",
    "_1stPerson\\");

SettingT<INISettingCollection> strPlayerCharacterBehavior1stPGraphName("strPlayerCharacterBehavior1stPGraphName:Animation",
    "FirstPersonBase.hkx");

AnimationSystemUtils::UtilsClipData::UtilsClipData() {
    pClipData = 0;
    pAnimData = 0;
    fPlaybackSpeed = 0.0f;
    fMotionWeight = 0.0f;
    fCurrentTime = 0.0f;
}

AnimationSystemUtils::UtilsClipData::UtilsClipData(const ClipGeneratorData *apClipData, const BoundAnimationData *apAnimData) {
    pClipData = apClipData;
    pAnimData = apAnimData;
    fPlaybackSpeed = 1.0f;
    fMotionWeight = 1.0f;
    fCurrentTime = 0.0f;
}

AnimationSystemUtils::UtilsClipData::UtilsClipData(const ClipGeneratorData *apClipData, const BoundAnimationData *apAnimData,
    float afPlaybackSpeed, float afMotionWeight, float afCurrentTime) {
    pClipData = apClipData;
    pAnimData = apAnimData;
    fPlaybackSpeed = afPlaybackSpeed;
    fMotionWeight = afMotionWeight;
    fCurrentTime = afCurrentTime;
}

AnimationSystemUtils::UtilsClipData::~UtilsClipData() {
    MEM_CONTEXT eValue = etMemContextS;
    pClipData = 0;
    pAnimData = 0;
    etMemContextS = eValue;
}

namespace AnimationSystemUtils {

UtilsClipData::UtilsClipData(const UtilsClipData &arCopy) : pClipData(arCopy.pClipData), pAnimData(arCopy.pAnimData),
                             fPlaybackSpeed(arCopy.fPlaybackSpeed), fMotionWeight(arCopy.fMotionWeight),
                             fCurrentTime(arCopy.fCurrentTime) {}

UtilsClipData &UtilsClipData::operator=(const UtilsClipData &arCopy) {
    pClipData = arCopy.pClipData;
    pAnimData = arCopy.pAnimData;
    fPlaybackSpeed = arCopy.fPlaybackSpeed;
    fMotionWeight = arCopy.fMotionWeight;
    fCurrentTime = arCopy.fCurrentTime;
    return *this;
}

}  // namespace AnimationSystemUtils

namespace {

WillEventChangeStateFunctor::WillEventChangeStateFunctor(const BSFixedString &arEventToCheck, bool &arbWillChangeState) :
                                                         rEventToCheck(arEventToCheck), rbWillChangeState(arbWillChangeState) {
    arbWillChangeState = false;
}

}  // namespace

namespace AnimationSystemUtils {

bool GetEventTimeFromClipData(const BSScrapArray<UtilsClipData> &arClipData, const BSFixedString &arEventName,
    float &arfTime, bool abRelativeToCurrent) {
    float funused;
    return GetTimesForClipDataFromEvent(arClipData, arEventName, arfTime, funused, abRelativeToCurrent);
}

float GetAnimationEndTime(const BSScrapArray<UtilsClipData> &arClipData) {
    float fmaxTime = 0.0f;
    for (unsigned int iclip = 0; iclip < arClipData.QSize(); ++iclip) {
        if ((&arClipData.GetFirst())[iclip].pAnimData && (&arClipData.GetFirst())[iclip].pClipData) {
            float fduration = (&arClipData.GetFirst())[iclip].pAnimData->QDuration() - (&arClipData.GetFirst())[iclip].pClipData->QCropStartTime();
            if (fabsf((&arClipData.GetFirst())[iclip].fPlaybackSpeed) > 1.1920929e-07f)
                fduration /= fabsf((&arClipData.GetFirst())[iclip].fPlaybackSpeed);
            if (fmaxTime <= fduration)
                fmaxTime = fduration;
        }
    }
    return fmaxTime;
}

}  // namespace AnimationSystemUtils

namespace {

GetSyncInfoFunctor::GetSyncInfoFunctor(AnimationSystemUtils::ActiveSyncInfo &arSyncInfo) : SyncInfo(arSyncInfo) {}

}  // namespace

namespace AnimationSystemUtils {

bool GetPotentialFirstPersonProject(const char *apRaceFormProject, BSFixedString &arFirstPersonProject) {
    const char *pfirstGraphStr = strPlayerCharacterBehavior1stPGraphName.String();
    BSStaticStringT<260> filepath;
    BSStaticStringT<260> thirdPersonFilename;
    BSStaticStringT<260> temp;
    BSStaticStringT<260> graphName;
    bool breturnVal = false;
    if (BSstrlen(apRaceFormProject) && pfirstGraphStr && BSstrlen(pfirstGraphStr) && FilePathUtilities::SplitPath(apRaceFormProject,
        filepath, thirdPersonFilename)) {
        if (FilePathUtilities::SplitPath(filepath.QString(), temp, filepath)) {
            graphName.SPrintF("%s_%s", filepath.QString(), pfirstGraphStr);
            if (FilePathUtilities::Join(temp.QString(), filepath.QString(), filepath) && FilePathUtilities::Join(filepath.QString(),
                strPlayerCharacterBehavior1stPGraphPathAddition.String(), filepath) && FilePathUtilities::Join(filepath.QString(),
                graphName.QString(), filepath) && FilePathUtilities::NormPath(filepath.QString(), filepath, true)) {
                arFirstPersonProject = BSFixedString(filepath.QString());
                breturnVal = true;
            }
        }
    }
    return breturnVal;
}

bool ActivateGamebryoSequence(NiAVObject *apAVObject, const BSFixedString &arSequenceNameC) {
    NiControllerManager *pmanager = NiControllerManager::GetNiControllerManager(apAVObject);
    if (pmanager) {
        NiControllerSequence *pkSequence = pmanager->GetSequenceByName(arSequenceNameC);
        if (pkSequence) {
            if (pkSequence->Activate('\0', true, 1.0f, 0.0f, 0, false))
                return true;
        }
    }
    return false;
}

bool GetRootBehaviorFilenameFromProject(const char *apRootDir, const char *apProjectFilename, BSStaticStringT<260> &arsFilePath) {
    BSStaticStringT<260> projectName;
    BSStaticStringT<260> extention;
    bool breturnVal = false;
    FilePathUtilities::SplitExt(apProjectFilename, projectName, extention);
    BSFixedString projectNameFixed(projectName.QString());
    BSFixedString rootBehaviorName;
    if (AnimationFileLookupSingleton::GetProjectRootBehavior(projectNameFixed, rootBehaviorName)) {
        FilePathUtilities::Join(apRootDir, rootBehaviorName.QString(), arsFilePath);
        breturnVal = true;
    }
    return breturnVal;
}

bool RetrieveBehaviorGraphDataFrom3D(const NiAVObject &ar3D, const char *apModelName, BSFixedString &arGraphPath) {
    BSBehaviorGraphExtraData *pgraphExtraData = static_cast<BSBehaviorGraphExtraData *>(ar3D.GetExtraData(BSBehaviorGraphExtraData::QTag()));
    if (pgraphExtraData) {
        arGraphPath = pgraphExtraData->QGraphPath();
        return true;
    }
    return false;
}

}  // namespace AnimationSystemUtils

namespace {

GraphInTransitionFunctor::GraphInTransitionFunctor() : bInTransition(false) {}

}  // namespace

namespace AnimationSystemUtils {

BGSAction *GetDefaultObjectForActionInitializeToBaseState() {
    if (ActionInitializeToBaseStateDO_SC.QForm() && ActionInitializeToBaseStateDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionInitializeToBaseStateDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionInstantInitializeToBaseState() {
    if (ActionInstantInitializeToBaseStateDO_SC.QForm() && ActionInstantInitializeToBaseStateDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionInstantInitializeToBaseStateDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionInstantAttackReset() {
    if (ActionInstantAttackReset_DO.QForm() && ActionInstantAttackReset_DO.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionInstantAttackReset_DO.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionIdleFlavor() {
    if (ActionIdleFlavorDO_SC.QForm() && ActionIdleFlavorDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionIdleFlavorDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionChangeAnimArchetype() {
    if (ActionChangeAnimArchetypeDO_SC.QForm() && ActionChangeAnimArchetypeDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionChangeAnimArchetypeDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionChangeAnimFlavor() {
    if (ActionChangeAnimFlavorDO_SC.QForm() && ActionChangeAnimFlavorDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionChangeAnimFlavorDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionEnterDialogueCameraState() {
    if (ActionEnterDialogueCameraStateDO_SC.QForm() && ActionEnterDialogueCameraStateDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionEnterDialogueCameraStateDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionDeferredKill() {
    if (ActionDeferredKillDO_SC.QForm() && ActionDeferredKillDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionDeferredKillDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForUnconsciousStateStart() {
    if (ActionUnconsciousStateStartDO_SC.QForm() && ActionUnconsciousStateStartDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionUnconsciousStateStartDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForUnconsciousStateEnd() {
    if (ActionUnconsciousStateEndDO_SC.QForm() && ActionUnconsciousStateEndDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionUnconsciousStateEndDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionPerkCannibal() {
    if (ActionPerkCannibalDO_SC.QForm() && ActionPerkCannibalDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionPerkCannibalDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionPerkSandman() {
    if (ActionPerkSandmanDO_SC.QForm() && ActionPerkSandmanDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionPerkSandmanDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForActionFlinchStart() {
    if (ActionFlinchStartDO_SC.QForm() && ActionFlinchStartDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(ActionFlinchStartDO_SC.QForm());
    return 0;
}

BGSAction *GetDefaultObjectForRobotModCameraSwitch() {
    if (RobotModCameraSwitchDO_SC.QForm() && RobotModCameraSwitchDO_SC.QForm()->GetFormTypeAsChar() == 6)
        return static_cast<BGSAction *>(RobotModCameraSwitchDO_SC.QForm());
    return 0;
}

TESIdleForm *GetFemaleToMirrorFrontIdle() {
    if (IdleMaleToFemaleSwitchDO_SC.QForm() && IdleMaleToFemaleSwitchDO_SC.QForm()->GetFormTypeAsChar() == 81)
        return static_cast<TESIdleForm *>(IdleMaleToFemaleSwitchDO_SC.QForm());
    return 0;
}

TESIdleForm *GetMaleToMirrorFrontIdle() {
    if (IdleFemaleToMaleSwitchDO_SC.QForm() && IdleFemaleToMaleSwitchDO_SC.QForm()->GetFormTypeAsChar() == 81)
        return static_cast<TESIdleForm *>(IdleFemaleToMaleSwitchDO_SC.QForm());
    return 0;
}

TESIdleForm *GetFemaleFrontBodyMenuIdle() {
    if (IdleFemaleFrontBodyMenuDO_SC.QForm() && IdleFemaleFrontBodyMenuDO_SC.QForm()->GetFormTypeAsChar() == 81)
        return static_cast<TESIdleForm *>(IdleFemaleFrontBodyMenuDO_SC.QForm());
    return 0;
}

TESIdleForm *GetMaleFrontBodyMenuIdle() {
    if (IdleMaleFrontBodyMenuDO_SC.QForm() && IdleMaleFrontBodyMenuDO_SC.QForm()->GetFormTypeAsChar() == 81)
        return static_cast<TESIdleForm *>(IdleMaleFrontBodyMenuDO_SC.QForm());
    return 0;
}

TESIdleForm *GetSurgeryMenuBodyCamStartIdle() {
    if (IdleSurgeryMenuBodyCamStartDO_SC.QForm() && IdleSurgeryMenuBodyCamStartDO_SC.QForm()->GetFormTypeAsChar() == 81)
        return static_cast<TESIdleForm *>(IdleSurgeryMenuBodyCamStartDO_SC.QForm());
    return 0;
}

TESIdleForm *GetSurgeryMenuBodyCamEndIdle() {
    if (IdleSurgeryMenuBodyCamEndDO_SC.QForm() && IdleSurgeryMenuBodyCamEndDO_SC.QForm()->GetFormTypeAsChar() == 81)
        return static_cast<TESIdleForm *>(IdleSurgeryMenuBodyCamEndDO_SC.QForm());
    return 0;
}

void ClearPreloadedAnimationData() {
    spQueuedAnimationTextData = 0;
}

}  // namespace AnimationSystemUtils

BSContainer::ForEachResult AnimationSystemUtils::SyncFromTargetFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) {
    if (aspGraph.GetPtr()) {
        aspGraph->SyncFromTarget();
        bSuccess = true;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult AnimationSystemUtils::GetAnimCharacterFunctor::operator()(const BShkbAnimationGraph &arGraph) {
    hkbCharacter *member = &arGraph.QCharacter();
    pCharacterC = member;
    return static_cast<BSContainer::ForEachResult>(!member);
}

void AnimationSystemUtils::GetNameFunctor::operator()(const BSTSmartPointer<BShkbAnimationGraph> &aspGraph) const {
    if (aspGraph.GetPtr())
        rProjectName = aspGraph->GetProjectName();
}

namespace AnimationSystemUtils {

bool GetAnimationEndpoint(float afScale, const BSScrapArray<UtilsClipData> &arClipData, NiPoint3 &arEndPoint,
    NiQuaternion &arEndRotation, float &arfEndTime) {
    float measured = GetAnimationEndTime(arClipData);
    arfEndTime = measured;
    if (SumAnimationDataToTime(arClipData, measured, arEndPoint, arEndRotation)) {
        arEndPoint *= afScale;
        return true;
    }
    return false;
}

}  // namespace AnimationSystemUtils

namespace {

bool SubBehaviorLoadedQueryFunctor::QLoaded() {
    return bLoaded;
}

SubBehaviorReleaseFunctor::SubBehaviorReleaseFunctor(BSTSmallArray<SubgraphHandle, 2> &arHandleContainer) :
                                                     rHandleContainer(arHandleContainer) {}

}  // namespace
