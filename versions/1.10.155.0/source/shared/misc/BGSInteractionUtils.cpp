#include <math.h>
#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstsmallarray.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/animation/animationsystemutils.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinteractionutils.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/objects/tesfurniture.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fFurnitureUprightAngle;
namespace BSFurnitureMarkerUtils { void InitSDM(); }
namespace { extern float UprightAngleCosine; }
namespace AnimationSystemUtils { bool GetAnimationEndpoint(float afScale, const BSScrapArray<AnimationSystemUtils::UtilsClipData> &arClipData, NiPoint3 &arEndPoint, NiPoint3 &arEndRotation, float &arfEndTime, NiPoint3 &arStartVelocity, NiPoint3 &arEndVelocity, NiPoint3 &arStartRotationSpeed, NiPoint3 &arEndRotationSpeed); }
namespace InteractionUtils { bool CollectInteractionData(const TESRace &arRaceC, SEX aeSexC, bool abFirstC, BGSAnimationSubGraphDataSingleton::Role aeRoleC, unsigned int auiActionC, const TESObjectREFR *apActionRefrC, const TESObjectREFR &arInteractionRefrC, const EVENT_COLLECT_FILTER *apFilterC, BSScrapArray<InteractionUtils::InteractionData> &arEntryDataA); }
namespace { bool CollectQualifyingSubgraphsForRaceHelper(unsigned int, BGSAnimationSubGraphDataSingleton::Role, bool, const IKeywordFormBase *, const BSScrapArray<const IKeywordFormBase *> &, BSScrapArray<SubgraphIdentifier> &); }
namespace { extern BGSDefaultObject PassengerMountKeywordDO_SC; }
namespace { extern BGSDefaultObject GunnerSeatKeywordDO_SC; }
namespace { extern BGSDefaultObject PassengerSeatKeywordDO_SC; }
namespace { extern BGSDefaultObject VehicleLinkedRefKeywordDO_SC; }
namespace { extern BGSDefaultObject FurnitureAllowExitThroughGeometryDO_SC; }
namespace { extern BGSDefaultObject FurnitureAllowEnterThroughGeometryDO_SC; }
namespace { extern BGSDefaultObject CutNavmeshWhenLandedKeywordDO_SC; }
namespace { extern BGSDefaultObject StayInFurnitureOnDeathKeywordDO_SC; }

SettingT<GameSettingCollection> fFurnitureUprightAngle("fFurnitureUprightAngle", 10.0f);
SettingT<GameSettingCollection> fFurnitureCurbHeightPerc("fFurnitureCurbHeightPerc", 0.1f);

CollectQualifyingIdlesHelperData::CollectQualifyingIdlesHelperData(const TESIdleForm &arIdleFormC,
                                                                   const BSFixedString &arGraphForIdentifierC,
                                                                   const BSFixedString &arDynamicAnimationFilenameC,
                                                                   const SubgraphIdentifier &arIdentifierC) : IdentifierC(arIdentifierC),
                                                                   GraphForIdentifierC(arGraphForIdentifierC),
                                                                   DynamicAnimationFilenameC(arDynamicAnimationFilenameC),
                                                                   rIdleFormC(arIdleFormC) {}

namespace {

BGSDefaultObject PassengerMountKeywordDO_SC("PassengerMountKeyword_DO", KYWD_ID, "Keyword used to flag things that can have passengers");

BGSDefaultObject GunnerSeatKeywordDO_SC("GunnerSeatKeyword_DO", KYWD_ID,
                                        "Keyword that should match the attach point on a PassengerMount acctor where the gunner goes");

BGSDefaultObject PassengerSeatKeywordDO_SC("PassengerSeatKeyword_DO", KYWD_ID,
                                           "Keyword that should match the attach point on a PassengerMount actor where the passenger goes");

BGSDefaultObject VehicleLinkedRefKeywordDO_SC("VehicleLinkedRefKeyword_DO", KYWD_ID,
                                              "Keyword used when a linked ref is the vehicle an actor should get onto/into if they desire to ride one");

BGSDefaultObject FurnitureAllowExitThroughGeometryDO_SC("FurnitureAllowExitThroughGeometry_DO", KYWD_ID,
                                                        "Keyword used to indicate that we should not check for the exit anim being blocked.  Mainly for ambush furniture.");

BGSDefaultObject FurnitureAllowEnterThroughGeometryDO_SC("FurnitureAllowEnterThroughGeometry_DO", KYWD_ID,
                                                         "Keyword used to indicate that we should not check for the enter anim being blocked.  Use only for one-off furniture where it is intended that the animations pass through world geometry");

BGSDefaultObject CutNavmeshWhenLandedKeywordDO_SC("CutNavmeshWhenLandedKeyword_DO", KYWD_ID,
                                                  "Keyword used to indicate that a flying actor should cut the navmesh when landed on the ground (not in perches)");

BGSDefaultObject StayInFurnitureOnDeathKeywordDO_SC("StayInFurnitureOnDeathKeyword_DO", KYWD_ID,
                                                    "Keyword used on an actor to indicate that they shouldn't be forced out of their furniture when they die");

void CalculateUprightAngleCosine() {
    float degreesToRadians = 0.017453292f;
    UprightAngleCosine = BSCos((fFurnitureUprightAngle.uValue.f + 0.001f) * degreesToRadians);
}

bool CollectEqualityCheckFunctor(const CollectQualifyingSubgraphsHelperData &arHelperData, const BSTSmallArray<const BGSKeyword *,
    1> &arTestActorKeywordA) {
    return CompareArraysIgnoreOrder<BGSKeyword const *, BSScrapArrayAllocator,
        BSTSmallArrayHeapAllocator<8>>(arHelperData.ActorKeywordA, arTestActorKeywordA);
}

bool CollectQualifyingSubgraphsFunctor::QSuccess() const {
    return bSuccess;
}

}  // namespace

namespace InteractionUtils {

InteractionData::InteractionData(const TESIdleForm &arIdleToPlayC, const BSFixedString &arDynamicAnimationFilenameC,
                                 const SubgraphIdentifier &arIdentifierC) : Identifier(arIdentifierC),
                                 DynamicAnimationFilename(arDynamicAnimationFilenameC), rIdleToPlay(arIdleToPlayC) {}

}  // namespace InteractionUtils

InteractionCombatDataCollectFunctor::InteractionCombatDataCollectFunctor(const SubgraphIdentifier &arIdentifier,
                                                                         BSScrapArray<InteractionUtils::InteractionCombatData> &arCombatData) : Identifier(arIdentifier), rCombatData(arCombatData), bSuccess(false) {}

bool InteractionCombatDataCollectFunctor::QSuccess() const {
    return bSuccess;
}

namespace InteractionUtils {

InteractionCombatData::InteractionCombatData(const AnimationClipDataSingleton::AnimationClipData &arClipData,
                                             const SubgraphIdentifier &arIdentifier, const BSFixedString &arEventName,
                                             bool abMotionDriven) : ClipData(arClipData), Identifier(arIdentifier), EventName(arEventName),
                                             bMotionDriven(abMotionDriven) {}

bool GetFurnitureExitTranslation(const TESObjectREFR &arInteractingRef, const TESRace &arInteractingRace, SEX aInteractingSex,
    bool abForPlayer, TESObjectREFR &arInteractionRef, NiPoint3 &arTranslationOUT) {
    bool bsuccess = false;
    BSScrapArray<InteractionData> exitData(9);
    TESBoundObject *furniture = arInteractionRef.IsFurniture() ? arInteractionRef.GetObjectReference() : 0;
    if (furniture) {
        EVENT_COLLECT_FILTER filter;
        CollectInteractionData(arInteractingRace, aInteractingSex, abForPlayer && furniture
            && TESFurniture::IsFirstOnly(arInteractionRef), BGSAnimationSubGraphDataSingleton::SGR_FURNITURE, 139, &arInteractingRef,
            arInteractionRef, &filter, exitData);
        if (exitData.QSize()) {
            NiPoint3 endRotation(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
            NiPoint3 startVelocity(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
            NiPoint3 endVelocity(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
            NiPoint3 startRotationSpeed(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
            NiPoint3 endRotationSpeed(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
            float fendTime = 0.0f;
            if (AnimationSystemUtils::GetAnimationEndpoint(arInteractingRef.GetScale(), exitData.GetFirst().ClipData, arTranslationOUT,
                endRotation, fendTime, startVelocity, endVelocity, startRotationSpeed, endRotationSpeed))
                bsuccess = true;
        }
    }
    return bsuccess;
}

bool CollectQualifyingSubgraphsForRace(const TESRace &arRace, BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFirst,
                                       const IKeywordFormBase *apActor, const BSScrapArray<const IKeywordFormBase *> &arTargetA,
                                       BSScrapArray<SubgraphIdentifier> &arSubGraphA) {
    return CollectQualifyingSubgraphsForRaceHelper(arRace.GetFormID(), aeRole, abFirst, apActor, arTargetA, arSubGraphA);
}

const BGSKeyword *GetPassengerMountKeyword() {
    return static_cast<const BGSKeyword *>(PassengerMountKeywordDO_SC.QForm());
}

const BGSKeyword *GetGunnerSeatKeyword() {
    return static_cast<const BGSKeyword *>(GunnerSeatKeywordDO_SC.QForm());
}

const BGSKeyword *GetPassengerSeatKeyword() {
    return static_cast<const BGSKeyword *>(PassengerSeatKeywordDO_SC.QForm());
}

BGSKeyword *GetVehicleLinkedRefKeyword() {
    return static_cast<BGSKeyword *>(VehicleLinkedRefKeywordDO_SC.QForm());
}

const BGSKeyword *GetFurnitureAllowExitThroughGeometryKeyword() {
    return static_cast<const BGSKeyword *>(FurnitureAllowExitThroughGeometryDO_SC.QForm());
}

const BGSKeyword *GetFurnitureAllowEnterThroughGeometryKeyword() {
    if (FurnitureAllowEnterThroughGeometryDO_SC.QForm() && FurnitureAllowEnterThroughGeometryDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<const BGSKeyword *>(FurnitureAllowEnterThroughGeometryDO_SC.QForm());
    return 0;
}

const BGSKeyword *GetCutNavmeshWhenLandedKeyword() {
    return static_cast<const BGSKeyword *>(CutNavmeshWhenLandedKeywordDO_SC.QForm());
}

const BGSKeyword *GetStayInFurnitureOnDeathKeyword() {
    if (StayInFurnitureOnDeathKeywordDO_SC.QForm() && StayInFurnitureOnDeathKeywordDO_SC.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<const BGSKeyword *>(StayInFurnitureOnDeathKeywordDO_SC.QForm());
    return 0;
}

float QUprightAngleCosine() {
    return UprightAngleCosine;
}

void InitSDM() {
    float degreesToRadians = 0.017453292f;
    UprightAngleCosine = BSCos((fFurnitureUprightAngle.uValue.f + 0.001f) * degreesToRadians);
    BSFurnitureMarkerUtils::InitSDM();
}

void KillSDM() {}

}  // namespace InteractionUtils
