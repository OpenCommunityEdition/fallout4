#include "bsmain/xinisetting.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/misc/workshop.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesworldspace.h"

namespace Workshop { void ClearItemRecipeMaps(); }
namespace Workshop { extern bool bMenuModeFlag; }
namespace Workshop { extern float BuildTimer; }
namespace Workshop { extern bool bSnapMode; }
namespace Workshop { extern bool bConfirmingExit; }
namespace Workshop { extern bool bCurrentItemFloating; }
namespace Workshop { extern bool bCurrentItemIntersecting; }
namespace Workshop { extern bool bAllAttachedSplinesValid; }
extern BGSDefaultObject WorkshopEditorPowerGridKeywordObject;

SettingT<GameSettingCollection> sWorkshopMenuBuildText("sWorkshopMenuBuildText", "BUILD WITH");
SettingT<GameSettingCollection> sWorkshopMenuRepairText("sWorkshopMenuRepairText", "REPAIR WITH");
SettingT<GameSettingCollection> sWorkshopMenuComponentsText("sWorkshopMenuComponentsText", "COMPONENTS");
SettingT<GameSettingCollection> sWorkshopMenuScrapText("sWorkshopMenuScrapText", "SCRAP FOR");
SettingT<GameSettingCollection> sWorkshopMenuLogicText("sWorkshopMenuLogicText", "LOGIC GATE");
SettingT<GameSettingCollection> sWireDisplayName("sWireDisplayName", "Wire");
SettingT<GameSettingCollection> sIn("sIn", "In");
SettingT<GameSettingCollection> sOut("sOut", "Out");
SettingT<INISettingCollection> fCreatedScrapplePhysicsRadius("fCreatedScrapplePhysicsRadius:Havok", 64.0f);
SettingT<INISettingCollection> uWorkshopLogicGateLoopFailsafe("uWorkshopLogicGateLoopFailsafe:Workshop", 100u);
SettingT<INISettingCollection> uWorkshopSnapTargetOnlyThreshold("uWorkshopSnapTargetOnlyThreshold:Workshop", 75u);

namespace Workshop {

SettingT<GameSettingCollection> fWorkshopRepairComponentMult("fWorkshopRepairComponentMult", 0.1f);

}  // namespace Workshop

namespace {

SettingT<GameSettingCollection> fWorkshopExperienceMult("fWorkshopExperienceMult", 0.5f);
SettingT<GameSettingCollection> fWorkshopExperienceBase("fWorkshopExperienceBase", 0.0f);
SettingT<GameSettingCollection> fWorkshopExperienceMax("fWorkshopExperienceMax", 200.0f);
SettingT<INISettingCollection> fWireConnectEffectColorR("fWireConnectEffectColorR:Workshop", 0.8f);
SettingT<INISettingCollection> fWireConnectEffectColorG("fWireConnectEffectColorG:Workshop", 0.8f);
SettingT<INISettingCollection> fWireConnectEffectColorB("fWireConnectEffectColorB:Workshop", 0.9f);
SettingT<INISettingCollection> bWorkshopForceGreenDefaultShader("bWorkshopForceGreenDefaultShader:Workshop", false);
SettingT<INISettingCollection> bWorkshopShaderOutlineByDefault("bWorkshopShaderOutlineByDefault:Workshop", true);
SettingT<INISettingCollection> fWorkshopShaderOutlineBurstAmount("fWorkshopShaderOutlineBurstAmount:Workshop", -2.0f);
SettingT<INISettingCollection> fWorkshopShaderSolidBurstAmount("fWorkshopShaderSolidBurstAmount:Workshop", 0.0f);
SettingT<INISettingCollection> fWorkshopDropProxyMaxZDelta("fWorkshopDropProxyMaxZDelta:Workshop", 1.0f);
SettingT<INISettingCollection> fWorkshopItemWouldBeSnappedDistance("fWorkshopItemWouldBeSnappedDistance:Workshop", 8.0f);

const char *GetFilterDisplayString(const BGSKeyword *apKeyword) {
    if (apKeyword)
        return TESFullName::GetFullName(apKeyword);
    return "Misc";
}

}  // namespace

SettingT<GameSettingCollection> fWorkshopWireMaxLength("fWorkshopWireMaxLength", 1100.0f);
SettingT<INISettingCollection> fWorkshopSplineMinSlack("fWorkshopSplineMinSlack:Workshop", 0.05f);
SettingT<INISettingCollection> fWorkshopSplineMaxSlack("fWorkshopSplineMaxSlack:Workshop", 0.15f);
SettingT<GameSettingCollection> sTerminalLinkKeywordPrefix("sTerminalLinkKeywordPrefix", "LinkTerminal");

namespace Workshop {

SettingT<INISettingCollection> fWorkshopItemConnectPointQueryRadius("fWorkshopItemConnectPointQueryRadius:Workshop", 48.0f);
SettingT<INISettingCollection> fWorkshopSnapIntersectTolerance("fWorkshopSnapIntersectTolerance:Workshop", 15.0f);
SettingT<INISettingCollection> fWorkshopSnapIntersectOffset("fWorkshopSnapIntersectOffset:Workshop", 32.0f);
SettingT<INISettingCollection> fMinIntersectToleranceMult("fMinIntersectToleranceMult:Workshop", 0.5f);
SettingT<INISettingCollection> fPointInFrustumRadius("fPointInFrustumRadius:Workshop", 32.0f);
SettingT<GameSettingCollection> fMaxPushAwayDistance("fMaxPushAwayDistance", 1024.0f);
SettingT<GameSettingCollection> fWorkshopBuildBaseTimer("fWorkshopBuildBaseTimer", 0.1f);
SettingT<GameSettingCollection> fWorkshopBuildResourceTimer("fWorkshopBuildResourceTimer", 0.4f);

bool CheckBuildTimer() {
    return BuildTimer <= 0.0f;
}

SettingT<INISettingCollection> fItemRotationSpeed("fItemRotationSpeed:Workshop", 5.0f);
SettingT<INISettingCollection> fItemHoldDistantSpeed("fItemHoldDistantSpeed:Workshop", 10.0f);
SettingT<INISettingCollection> fSnapVerticalUnits("fSnapVerticalUnits:Workshop", 32.0f);
SettingT<INISettingCollection> fSnapHorizontalUnits("fSnapHorizontalUnits:Workshop", 32.0f);
SettingT<INISettingCollection> fSnapRotationDegrees("fSnapRotationDegrees:Workshop", 45.0f);
SettingT<INISettingCollection> bUseDropProxy("bUseDropProxy:Workshop", true);
SettingT<INISettingCollection> fDropModeCastDist("fDropModeCastDist:Workshop", 1.0f);
SettingT<INISettingCollection> bUseAutoDrop("bUseAutoDrop:Workshop", true);
SettingT<INISettingCollection> fItemPlacementRadius("fItemPlacementRadius:Workshop", 5000.0f);
SettingT<INISettingCollection> bInfiniteItems("bInfiniteItems:Workshop", false);
SettingT<GameSettingCollection> fWorkshopRestrictedBuildMaxFloraRadius("fWorkshopRestrictedBuildMaxFloraRadius", 50.0f);
SettingT<GameSettingCollection> fWorkshopRestrictedBuildMaxTurretRadius("fWorkshopRestrictedBuildMaxTurretRadius", 70.0f);
SettingT<GameSettingCollection> fWorkshopRestrictedBuildMaxKeywordRadius("fWorkshopRestrictedBuildMaxKeywordRadius", 50.0f);
SettingT<GameSettingCollection> fWorkshopRestrictedBuildSpacing("fWorkshopRestrictedBuildSpacing", 32.0f);
SettingT<GameSettingCollection> sWorkshopRatingFood("sWorkshopRatingFood", "Food");
SettingT<GameSettingCollection> sWorkshopRatingHappiness("sWorkshopRatingHappiness", "Happiness");
SettingT<GameSettingCollection> sWorkshopRatingPopulation("sWorkshopRatingPopulation", "Population");
SettingT<GameSettingCollection> sWorkshopRatingSafety("sWorkshopRatingSafety", "Safety");
SettingT<GameSettingCollection> sWorkshopRatingWater("sWorkshopRatingWater", "Water");
SettingT<GameSettingCollection> sWorkshopRatingPower("sWorkshopRatingPower", "Power");
SettingT<GameSettingCollection> sWorkshopRatingBeds("sWorkshopRatingBeds", "Beds");

SettingT<GameSettingCollection> sWorkshopContainerContentsTransferred("sWorkshopContainerContentsTransferred",
    "Contents transferred to the Workbench.");

SettingT<GameSettingCollection> sWorkshopItemStored("sWorkshopItemStored", "Item stored in the Workbench.");
SettingT<GameSettingCollection> sWorkshopWallItemsStored("sWorkshopWallItemsStored", "Clamped items were stored in the Workbench.");
SettingT<GameSettingCollection> sWorkshopItemsUsed("sWorkshopItemsUsed", "Workshop Items Used:");
SettingT<GameSettingCollection> sWorkshopRedundantWiresRemoved("sWorkshopRedundantWiresRemoved", "Redundant wires removed.");
SettingT<INISettingCollection> uWorkshopBudgetTriangleCount("uWorkshopBudgetTriangleCount:Workshop", 10000000u);
SettingT<INISettingCollection> uWorkshopBudgetDrawCount("uWorkshopBudgetDrawCount:Workshop", 10000u);

}  // namespace Workshop

namespace Workshop { namespace Budget {

SettingT<INISettingCollection> fEffectShaderDrawCountPerGeometry("fEffectShaderDrawCountPerGeometry:Workshop", 0.75f);

}}  // namespace Workshop::Budget

namespace Workshop {

bool QCurrentItemFloating() {
    return bCurrentItemFloating;
}

bool QCurrentItemIntersecting() {
    return bCurrentItemIntersecting;
}

bool QAllAttachedSplinesValid() {
    return bAllAttachedSplinesValid;
}

SettingT<INISettingCollection> fRecalculateResourcesMaxTime("fRecalculateResourcesMaxTime:Workshop", 0.5f);
SettingT<INISettingCollection> fWorkshopShelterCheckHeight("fWorkshopShelterCheckHeight:Workshop", 500.0f);

AutoItemRecipeMaps::~AutoItemRecipeMaps() {
    ClearItemRecipeMaps();
}

SettingT<GameSettingCollection> sWorkshopScrapItemPrompt("sWorkshopScrapItemPrompt", "Scrap %s?");
SettingT<GameSettingCollection> sWorkshopScrapPrompt("sWorkshopScrapPrompt", "Scrap?");
SettingT<GameSettingCollection> sWorkshopStoreItemPrompt("sWorkshopStoreItemPrompt", "Store %s in the Workshop?");
SettingT<GameSettingCollection> sWorkshopWire("sWorkshopWire", "Wire");
SettingT<INISettingCollection> bWorkshopShowItemsUsedMessage("bWorkshopShowItemsUsedMessage:Workshop", false);
SettingT<GameSettingCollection> sWorkshopRepairItemPrompt("sWorkshopRepairItemPrompt", "Repair %s for:");

SettingT<GameSettingCollection> sWorkshopCannotRepairItemPrompt("sWorkshopCannotRepairItemPrompt",
    "You do not have components to repair %s:");

SettingT<INISettingCollection> fWorkshopShapeCastMinNormal("fWorkshopShapeCastMinNormal:Workshop", 0.8f);

void ToggleSnapMode() {
    bSnapMode = !bSnapMode;
}

SettingT<INISettingCollection> fWorkshopForwardCastMaxXYBound("fWorkshopForwardCastMaxXYBound:Workshop", 0.75f);
SettingT<INISettingCollection> fWorkshopSupportedItemRayCastStart("fWorkshopSupportedItemRayCastStart:Workshop", 16.0f);
SettingT<INISettingCollection> fWorkshopSupportedItemRayCastLength("fWorkshopSupportedItemRayCastLength:Workshop", 64.0f);
SettingT<INISettingCollection> fWorkshopSupportedItemBoundsMult("fWorkshopSupportedItemBoundsMult:Workshop", 0.9f);
SettingT<INISettingCollection> fWorkshopThinItemCeilingCheckHeight("fWorkshopThinItemCeilingCheckHeight:Workshop", 16.0f);
SettingT<GameSettingCollection> fPlayerOutsideBuildAreaTimerDuration("fPlayerOutsideBuildAreaTimerDuration", 5.0f);

bool QConfirmingExit() {
    return bConfirmingExit;
}

void IncrementSelectedNodeFormListSelection() {}

ContextData::ContextData(const NiPoint3 &arLookPos, const NiPoint3 &arLookDir, float afZAngle, TESObjectCELL *apParentCell, TESWorldSpace *apWorldSpace) : LookPos(arLookPos), LookDir(arLookDir), fZAngle(afZAngle), pParentCell(apParentCell), pWorldSpace(apWorldSpace) {}

ContextData::ContextData(const ContextData &arActor) : LookPos(arActor.LookPos), LookDir(arActor.LookDir), fZAngle(arActor.fZAngle), pParentCell(arActor.pParentCell), pWorldSpace(arActor.pWorldSpace) {}

}  // namespace Workshop

SettingT<INISettingCollection> bWorkshopItemCastSphere("bWorkshopItemCastSphere:Workshop", false);
SettingT<INISettingCollection> bWorkshopEnableGridBasedSnapping("bWorkshopEnableGridBasedSnapping:Workshop", false);
SettingT<INISettingCollection> fWorkshopSnapIntersectAdjust("fWorkshopSnapIntersectAdjust:Workshop", 8.0f);

namespace Workshop {

bool QIsInEditMode() {
    return bMenuModeFlag;
}

}  // namespace Workshop

namespace {

BGSKeyword *GetEditorPowerGridKeyword() {
    return static_cast<BGSKeyword *>(WorkshopEditorPowerGridKeywordObject.QForm());
}

}  // namespace
