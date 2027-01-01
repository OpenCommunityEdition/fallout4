#include "bsanimation/animationclipdatasingleton.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinteractionutils.local.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"

namespace { bool CollectQualifyingSubgraphsForRaceHelper(unsigned int, BGSAnimationSubGraphDataSingleton::Role, bool, const IKeywordFormBase *, const BSScrapArray<const IKeywordFormBase *> &, BSScrapArray<SubgraphIdentifier> &); }
namespace { extern BGSDefaultObject PassengerMountKeywordDO_SC; }
namespace { extern BGSDefaultObject GunnerSeatKeywordDO_SC; }
namespace { extern BGSDefaultObject PassengerSeatKeywordDO_SC; }
namespace { extern BGSDefaultObject VehicleLinkedRefKeywordDO_SC; }
namespace { extern BGSDefaultObject FurnitureAllowExitThroughGeometryDO_SC; }
namespace { extern BGSDefaultObject FurnitureAllowEnterThroughGeometryDO_SC; }
namespace { extern BGSDefaultObject CutNavmeshWhenLandedKeywordDO_SC; }
namespace { extern BGSDefaultObject StayInFurnitureOnDeathKeywordDO_SC; }
namespace { extern float UprightAngleCosine; }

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

bool CollectQualifyingSubgraphsFunctor::QSuccess() const {
    return bSuccess;
}

}  // namespace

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

void KillSDM() {}

}  // namespace InteractionUtils
