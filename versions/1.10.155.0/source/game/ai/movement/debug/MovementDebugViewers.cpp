#include "bscore/bsassert.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bsttuple.h"
#include "bsdiag/idebugvariablecollection.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/ibstextwidget.h"
#include "bsmenu/interfacestrings.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentpathfollowerflight.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleragentstandard.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bspathfinding/movementnode.h"
#include "bspathfinding/movementnodeavoidance.h"
#include "bspathfinding/movementnodegoal.h"
#include "bspathfinding/movementpathmanageragentstaticavoider.h"
#include "bspathfinding/movementpathmanagerarbiter.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/movement/debug/movementdebugtypes.h"
#include "game/ai/movement/debug/movementdebugviewers.local.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"
#include "game/debug/overlay/debugvariableviewer.h"
#include "game/debug/overlay/debugvariableviewert.h"
#include "game/debug/overlay/idebugoverlay.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/pathfinding/movement/movementhandleragentplayercontrols.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestclosepoint.h"
#include "shared/pathfinding/searches/pathingrequestclosestgoal.h"
#include "shared/pathfinding/searches/pathingrequestcover.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/pathfinding/searches/pathingrequestflyhover.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"
#include "shared/pathfinding/searches/pathingrequestflytakeoff.h"
#include "shared/pathfinding/searches/pathingrequesthide.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"
#include "shared/pathfinding/searches/pathingrequestoptimallocation.h"
#include "shared/pathfinding/searches/pathingrequestrotate.h"
#include "shared/pathfinding/searches/pathingrequestsafestraightline.h"
#include "shared/pathfinding/searches/pathingrequeststopmoving.h"

namespace Movement { extern const char *pMovementSpeedDirectionNames[7]; }
namespace Movement { extern const char *pMovementSpeedTypeNames[4]; }
namespace MovementUtils { float ComputeHeadingFromVector(const NiPoint3 &aVector); }
namespace MovementUtils { float ComputePitchFromVector(const NiPoint3 &aVector); }
#undef BS_FILE
#define BS_FILE "AI\\Movement\\Debug\\MovementDebugViewers.cpp"
static float RAD_TO_DEG = 57.295776f;
static const char *MovementHandlerAgentStandardStateStrings[9] = {"Smoothing",
                                                                  "Smoothing Turn in Place",
                                                                  "Playing Anim",
                                                                  "Waiting For Anim",
                                                                  "Looking To Goal",
                                                                  "Waiting To Stop",
                                                                  "Smoothing, Updating Last Frame Delta",
                                                                  "Smoothing Turn in Place, Updating Last Frame Delta",
                                                                  "Playing other anim"};
const unsigned int DebugVariableViewerPathingRequestArray::iMaxMessageLines = 8;
const float fPathManagerReturnTypeDisplayDelayC = 3.0f;
const unsigned int DebugVariableViewerPathBuilderInfos::iMaxMessageLines = 50;
const unsigned int DebugVariableViewerPathingSolution::iMaxMessageLines = 25;

namespace {

const BSFixedString AgentStateStringC("State");

}  // namespace

namespace MovementDebugViewers {

const BSFixedString NPCControllerStateType("MovementControllerNPC State");

const BSFixedString PathManagerStateType("Path Manager State");

const BSFixedString PathManagerViewerType("Path Manager Arbiter Type");

const BSFixedString PlannerViewerType("Planner Arbiter Type");

const BSFixedString PathFollowerViewerType("Path Follower Type");

const BSFixedString PathFollowerFlightViewerType("Path Follower Flight Type");

const BSFixedString StaticAvoiderViewerType("Static Avoider Type");

const BSFixedString ActorAvoiderViewerType("Actor Avoider Type");

const BSFixedString PathManagerAgentOutputType("PathManager Agent Output Type");

const BSFixedString PlannerAgentOutputType("Planner Agent Output Type");

const BSFixedString HandlerAgentOutputType("Handler Agent Output Type");

const BSFixedString TweenerAgentOutputType("Tweener Agent Output Type");

const BSFixedString NodeQueueViewerType("Node Queue Type");

const BSFixedString PathingRequestType("Pathing Request Type");

const BSFixedString PathingRequestInfoType("Pathing Request Info");

const BSFixedString MaxSpeedViewerType("Movement Max Speeds Type");

const BSFixedString PathBuilderMessagesType("Path Builder Messages Type");

const BSFixedString PlayerControlsType("Player Controls Agent");

const BSFixedString PathingRequestArrayType("Pathing Request Array");

const BSFixedString SprintActionAgentOutputType("Sprint Action Trigger Agent");

const BSFixedString PathingSolutionType("Pathing Solution");

}  // namespace MovementDebugViewers

DebugVariableViewerNPCControllerState::DebugVariableViewerNPCControllerState(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerFormattedString<BSTSmartPointer<MovementControllerNPC> >(arOverlay, arName) {
}

void DebugVariableViewerNPCControllerState::PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTSmartPointer<MovementControllerNPC> &aspController) {
    BSsprintf(apBuffer, aiMaxSize, "%s (%s)", GetCurrentControllerStateString(aspController->QCurrentControllerState()),
              aspController->GetGraphDriven() ? "Graph" : "Game");
}

DebugVariableViewerPathManagerState::DebugVariableViewerPathManagerState(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerFormattedString<BSTSmartPointer<MovementPathManagerArbiter> >(arOverlay, arName) {
}

void DebugVariableViewerPathManagerState::PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTSmartPointer<MovementPathManagerArbiter> &aspManager) {
    BSsprintf(apBuffer, aiMaxSize, "%s", GetCurrentStateString(aspManager->QCurrentState()));
}

const char *DebugVariableViewerPathManagerState::GetCurrentStateString(MovementPathManagerArbiter::PATH_MANAGER_STATE aeState) const {
    const char *pret = "<Unknown State>";
    switch (aeState) {
    case MovementPathManagerArbiter::PATH_MANAGER_STATE_IDLE:
        pret = "Idle";
        break;
    case MovementPathManagerArbiter::PATH_MANAGER_STATE_BUILDING_PATH:
        pret = "Building Path";
        break;
    case MovementPathManagerArbiter::PATH_MANAGER_STATE_PROCESSING_PATH:
        pret = "Processing Path";
        break;
    case MovementPathManagerArbiter::PATH_MANAGER_STATE_COMPLETE:
        pret = "Path Complete";
        break;
    }
    return pret;
}

DebugVariableViewerPlannerAgent::DebugVariableViewerPlannerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaPlannerOutputData> >(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s:", VariableName.QString());
    pName->SetText(buffer, false);

    position.x += 5;
    position.y += dimensions.y;
    pTranslation = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
    position.y += dimensions.y;
    pAngle = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
}

// A part without a weight is gray.
bool DebugVariableViewerPlannerAgent::Update(const BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaPlannerOutputData> &arData) {
    char buffer[260];
    if (arData.Second.Translation.fWeight != 0.0f) {
        NiPoint3 euler = arData.Second.Translation.Value.QEulerAngles();
        euler *= RAD_TO_DEG;
        BSsprintf(buffer, sizeof(buffer), "Translation: W: %.2f, E: (%.2f, %.2f, %.2f), S: %.2f", arData.Second.Translation.fWeight, euler.x, euler.y, euler.z,
                  arData.Second.Translation.Value.QSpeed());
        pTranslation->SetColor(0xFFFFFFFF);
    } else {
        BSsprintf(buffer, sizeof(buffer), "Translation: W: %.2f", arData.Second.Translation.fWeight);
        pTranslation->SetColor(0xFF808080);
    }
    pTranslation->SetText(buffer, false);

    if (arData.Second.Angle.fWeight != 0.0f) {
        NiPoint3 euler = arData.Second.Angle.Value;
        euler *= RAD_TO_DEG;
        BSsprintf(buffer, sizeof(buffer), "Facing: W: %.2f, E: (%.2f, %.2f, %.2f)", arData.Second.Angle.fWeight, euler.x, euler.y, euler.z);
        pAngle->SetColor(0xFFFFFFFF);
    } else {
        BSsprintf(buffer, sizeof(buffer), "Facing: W: %.2f", arData.Second.Angle.fWeight);
        pAngle->SetColor(0xFF808080);
    }
    pAngle->SetText(buffer, false);
    return true;
}

DebugVariableViewerPlannerAgent::~DebugVariableViewerPlannerAgent() {
    rOverlay.RemoveWidget(pName);
    rOverlay.RemoveWidget(pTranslation);
    rOverlay.RemoveWidget(pAngle);
}

void DebugVariableViewerPlannerAgent::DoSetEnabled(bool abEnabled) {
    pName->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    pTranslation->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    pAngle->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

DebugVariableViewerHandlerAgent::DebugVariableViewerHandlerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerExpandable<BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> >>(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    dimensions.x -= 20;
    pName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s:", VariableName.QString());
    pName->SetText(buffer, false);

    position.x += 5;
    dimensions.x -= 5;
    position.y += dimensions.y;
    pOutTranslation = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
    position.y += dimensions.y;
    pOutRotation = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
}

void DebugVariableViewerHandlerAgent::OnButtonBarClick(unsigned int) {
    if (!spCollection) {
        if (IDebugVariableCollectionManager::QInstance().AddCollection(spCollection)) {
            spCollection->SetName(VariableName);
            spCollection->AddVariable(InTranslationRotationString, DebugViewers::NiPoint3EulerType);
            spCollection->AddVariable(InTranslationSpeedString, DebugViewers::FloatSpeedType);
            spCollection->AddVariable(InAngleString, DebugViewers::NiPoint3EulerType);
            if (VariableName == MovementHandlerAgentStandard::QClassAgentType())
                spCollection->AddVariable(CurrentHandlerStateString, DebugViewers::TextType);
            spCollection->AddVariable(OutTranslationRotationString, DebugViewers::NiPoint3EulerType);
            spCollection->AddVariable(OutTranslationSpeedString, DebugViewers::FloatSpeedType);
            spCollection->AddVariable(OutRotationSpeedString, DebugViewers::NiPoint3EulerSpeedType);
        }
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

bool DebugVariableViewerHandlerAgent::Update(const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &arData) {
    char buffer[260];
    NiPoint3 euler = NiPoint3::ZERO;
    if (spCollection) {
        euler = arData.Second.First.Translation.QEulerAngles();
        spCollection->UpdateVariable(InTranslationRotationString, euler);
        spCollection->UpdateVariable(InTranslationSpeedString, arData.Second.First.Translation.QSpeed());
        euler = arData.Second.First.Angle;
        spCollection->UpdateVariable(InAngleString, euler);
        if (arData.First && arData.First->GetHandlerAgentType() == MovementHandlerAgentStandard::QClassAgentType()) {
            const MovementHandlerAgentStandard *pstandard = static_cast<const MovementHandlerAgentStandard *>(arData.First);
            spCollection->UpdateVariable(CurrentHandlerStateString, MovementHandlerAgentStandardStateStrings[pstandard->QStateEnum()]);
        }
    }

    euler = arData.Second.Second.MovementRotation;
    if (spCollection) {
        spCollection->UpdateVariable(OutTranslationRotationString, euler);
        spCollection->UpdateVariable(OutTranslationSpeedString, arData.Second.Second.fMovementSpeed);
    }
    euler *= RAD_TO_DEG;
    BSsprintf(buffer, sizeof(buffer), "Out Translation: E: (%.2f, %.2f, %.2f), S: %.2f", euler.x, euler.y, euler.z, arData.Second.Second.fMovementSpeed);
    pOutTranslation->SetText(buffer, false);

    euler = arData.Second.Second.RotationSpeed;
    if (spCollection)
        spCollection->UpdateVariable(OutRotationSpeedString, euler);
    euler *= RAD_TO_DEG;
    BSsprintf(buffer, sizeof(buffer), "Out Rotation: E: (%.2f, %.2f, %.2f)", euler.x, euler.y, euler.z);
    pOutRotation->SetText(buffer, false);
    return true;
}

void DebugVariableViewerHandlerAgent::PrintText(char *, unsigned int, const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &) {
}

DebugVariableViewerHandlerAgent::~DebugVariableViewerHandlerAgent() {
    rOverlay.RemoveWidget(pName);
    rOverlay.RemoveWidget(pOutTranslation);
    rOverlay.RemoveWidget(pOutRotation);
}

void DebugVariableViewerHandlerAgent::DoSetEnabled(bool abEnabled) {
    pName->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    pOutTranslation->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    pOutRotation->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

const BSFixedString DebugVariableViewerHandlerAgent::InTranslationRotationString("In Translation Angle");

const BSFixedString DebugVariableViewerHandlerAgent::InTranslationSpeedString("In Translation Speed");

const BSFixedString DebugVariableViewerHandlerAgent::InAngleString("In Angle");

const BSFixedString DebugVariableViewerHandlerAgent::CurrentHandlerStateString("Handler State");

const BSFixedString DebugVariableViewerHandlerAgent::OutTranslationRotationString("Out Translation Angle");

const BSFixedString DebugVariableViewerHandlerAgent::OutTranslationSpeedString("Out Translation Speed");

const BSFixedString DebugVariableViewerHandlerAgent::OutRotationSpeedString("Out Rotation Speed");

SprintActionAgentViewer::SprintActionAgentViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerHandlerAgent(arOverlay, arName) {
}

void SprintActionAgentViewer::OnButtonBarClick(unsigned int aiButtonIndex) {
    if (!spCollection) {
        DebugVariableViewerHandlerAgent::OnButtonBarClick(aiButtonIndex);
        if (spCollection) {
            spCollection->AddVariable(WantSprintingString, DebugViewers::TextType);
            spCollection->AddVariable(IsSprintingString, DebugViewers::TextType);
        } else {
            BSWARNING(WARN_PATHFINDING, "Collection wasn't created");
        }
    } else {
        DebugVariableViewerHandlerAgent::OnButtonBarClick(aiButtonIndex);
    }
}

bool SprintActionAgentViewer::Update(const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &arData) {
    bool bret = DebugVariableViewerHandlerAgent::Update(arData);
    if (bret && spCollection) {
        const MovementHandlerAgentSprintActionTrigger *psprintActionTrigger = static_cast<const MovementHandlerAgentSprintActionTrigger *>(arData.First);
        BSASSERT(599, psprintActionTrigger, "DebugOverlay: nullptr Sprint action trigger agent?");
        if (psprintActionTrigger) {
            spCollection->UpdateVariable(WantSprintingString, psprintActionTrigger->GetWantSprinting() ? "TRUE" : "FALSE");
            spCollection->UpdateVariable(IsSprintingString, psprintActionTrigger->GetIsSprinting() ? "TRUE" : "FALSE");
        }
    }
    return bret;
}

SprintActionAgentViewer::~SprintActionAgentViewer() {
}

const BSFixedString SprintActionAgentViewer::WantSprintingString("Wants Sprinting");

const BSFixedString SprintActionAgentViewer::IsSprintingString("Is Sprinting");

DebugVariableViewerPlayerControlsHandlerAgent::DebugVariableViewerPlayerControlsHandlerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerHandlerAgent(arOverlay, arName) {
}

void DebugVariableViewerPlayerControlsHandlerAgent::OnButtonBarClick(unsigned int aiButtonIndex) {
    if (!spCollection) {
        DebugVariableViewerHandlerAgent::OnButtonBarClick(aiButtonIndex);
        if (spCollection) {
            spCollection->AddVariable(ControlsIdleString, DebugViewers::TextType);
            spCollection->AddVariable(BufferedTargetAngleInputString, DebugViewers::FloatAngleStaticGraphType);
            spCollection->AddVariable(BufferedMovementAngleInputString, DebugViewers::FloatAngleStaticGraphType);
            spCollection->AddVariable(BufferedSpeedInputString, DebugViewers::FloatSpeedStaticGraphType);
        } else {
            BSWARNING(WARN_PATHFINDING, "Collection wasn't created");
        }
    } else {
        DebugVariableViewerHandlerAgent::OnButtonBarClick(aiButtonIndex);
    }
}

bool DebugVariableViewerPlayerControlsHandlerAgent::Update(const BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> > &arData) {
    bool bret = DebugVariableViewerHandlerAgent::Update(arData);
    if (bret && spCollection) {
        const MovementHandlerAgentPlayerControls *pplayerControls = static_cast<const MovementHandlerAgentPlayerControls *>(arData.First);
        BSASSERT(680, pplayerControls, "DebugOverlay: nullptr Player controls?");
        if (pplayerControls) {
            BSFixedString idleInfo;
            pplayerControls->GetPathControlledIdleAnimationInfo(idleInfo);
            spCollection->UpdateVariable(ControlsIdleString, idleInfo.QString());
        }
    }
    return bret;
}

DebugVariableViewerPlayerControlsHandlerAgent::~DebugVariableViewerPlayerControlsHandlerAgent() {
}

const BSFixedString DebugVariableViewerPlayerControlsHandlerAgent::BufferedTargetAngleInputString("Target Angle Input Buffer");

const BSFixedString DebugVariableViewerPlayerControlsHandlerAgent::BufferedMovementAngleInputString("Movement Angle Input Buffer");

const BSFixedString DebugVariableViewerPlayerControlsHandlerAgent::BufferedSpeedInputString("Speed Input Buffer");

const BSFixedString DebugVariableViewerPlayerControlsHandlerAgent::CurrentlyFrozenString("Currently Frozen");

const BSFixedString DebugVariableViewerPlayerControlsHandlerAgent::ControlsIdleString("Controls Idle");

DebugVariableViewerMovementNodeQueue::DebugVariableViewerMovementNodeQueue(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<MovementPlannerPredictedNodes>(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s:", VariableName.QString());
    pName->SetText(buffer, false);

    position.x += 5;
    for (unsigned int i = 0; i < 4; ++i) {
        position.y += dimensions.y;
        pNodes[i] = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
    }
}

DebugVariableViewerMovementNodeQueue::~DebugVariableViewerMovementNodeQueue() {
    rOverlay.RemoveWidget(pName);
    for (unsigned int i = 0; i < 4; ++i)
        rOverlay.RemoveWidget(pNodes[i]);
}

DebugVariableViewerPathingRequest::DebugVariableViewerPathingRequest(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<BSTSmartPointer<BSPathingRequest> >(arOverlay, arName) {
    CurrentPosition = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s:", VariableName.QString());
    pName->SetText(buffer, false);

    CurrentPosition.x += 5;
    CurrentPosition.y += dimensions.y;
    pStart = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pGoal = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pAllowIncomplete = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pRadius = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pFaceTarget = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pActorRadius = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pActorHeight = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pSpeed = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pAcc = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pDec = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pTurnSpeed = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pAngleAcc = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
    pSpeedAtGoal = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
}

DebugVariableViewerPathingRequest::~DebugVariableViewerPathingRequest() {
    rOverlay.RemoveWidget(pName);
    rOverlay.RemoveWidget(pStart);
    rOverlay.RemoveWidget(pGoal);
    rOverlay.RemoveWidget(pAllowIncomplete);
    rOverlay.RemoveWidget(pRadius);
    rOverlay.RemoveWidget(pFaceTarget);
    rOverlay.RemoveWidget(pActorRadius);
    rOverlay.RemoveWidget(pActorHeight);
    rOverlay.RemoveWidget(pSpeed);
    rOverlay.RemoveWidget(pAcc);
    rOverlay.RemoveWidget(pDec);
    rOverlay.RemoveWidget(pTurnSpeed);
    rOverlay.RemoveWidget(pAngleAcc);
    rOverlay.RemoveWidget(pSpeedAtGoal);
}

DebugVariableViewerPathingRequestData::DebugVariableViewerPathingRequestData(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerPathingRequest(arOverlay, arName) {
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pRequestStatus = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), CurrentPosition, dimensions));
    CurrentPosition.y += dimensions.y;
}

DebugVariableViewerPathingRequestData::~DebugVariableViewerPathingRequestData() {
    rOverlay.RemoveWidget(pRequestStatus);
}

DebugVariableViewerPathingRequestArray::DebugVariableViewerPathingRequestArray(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<BSScrapArray<PathingRequestData> >(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s:", VariableName.QString());
    pName->SetText(buffer, false);

    for (unsigned int i = 0; i < iMaxMessageLines; ++i) {
        position.y += dimensions.y;
        pLines[i] = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
    }
}

// The newest request is the first line.
bool DebugVariableViewerPathingRequestArray::Update(const BSScrapArray<PathingRequestData> &arData) {
    unsigned int i;
    for (i = 0; i < BSMIN(arData.QSize(), 8u); ++i) {
        unsigned int uirequestIndex = arData.QSize() - i - 1;
        unsigned int color = 0xFFFFFFFF;
        char requestTypeBuffer[260];
        if (arData[uirequestIndex].spRequest)
            PrintRequestType(*arData[uirequestIndex].spRequest, requestTypeBuffer, sizeof(requestTypeBuffer));
        else
            BSsprintf(requestTypeBuffer, sizeof(requestTypeBuffer), "<nullptr Request>");

        char resultBuffer[260];
        switch (arData[uirequestIndex].eState) {
        case PathingRequestData::BUILDING:
            BSsprintf(resultBuffer, sizeof(resultBuffer), "Building");
            color = 0xFFFFFF00;
            break;
        case PathingRequestData::SUCCESS:
            BSsprintf(resultBuffer, sizeof(resultBuffer), "Success");
            color = 0xFFFFFFFF;
            break;
        case PathingRequestData::FAILED:
            BSsprintf(resultBuffer, sizeof(resultBuffer), "Failed");
            color = 0xFFFF0000;
            break;
        default:
            BSsprintf(resultBuffer, sizeof(resultBuffer), "<Invalid State>");
            color = 0xFF808080;
            break;
        }

        char buffer[260];
        BSsprintf(buffer, sizeof(buffer), "%s (%s)", requestTypeBuffer, resultBuffer);
        pLines[i]->SetColor(color);
        pLines[i]->SetText(buffer, false);
    }

    for (; i < iMaxMessageLines; ++i)
        pLines[i]->SetText("", false);
    return true;
}

DebugVariableViewerPathingRequestArray::~DebugVariableViewerPathingRequestArray() {
    rOverlay.RemoveWidget(pName);
    for (unsigned int i = 0; i < iMaxMessageLines; ++i)
        rOverlay.RemoveWidget(pLines[i]);
}

void DebugVariableViewerPathingRequestArray::DoSetEnabled(bool abEnabled) {
    pName->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    for (unsigned int i = 0; i < iMaxMessageLines; ++i)
        pLines[i]->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

void DebugVariableViewerPathingRequestArray::PrintRequestType(const BSPathingRequest &arRequest, char *apBuffer, unsigned int uiBufferSize) {
    unsigned int uirequestType = arRequest.GetType();
    if (uirequestType == PathingRequest::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Standard Request");
    else if (uirequestType == PathingRequestStopMoving::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Stop Moving");
    else if (uirequestType == CombatPathingRequestStandard::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Standard Combat Request");
    else if (uirequestType == CombatPathingRequestAdapter::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Combat Request Adapter");
    else if (uirequestType == CombatPathingRequestMultiGoal::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Combat Request MultiGoal");
    else if (uirequestType == PathingRequestRotate::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Rotate in Place");
    else if (uirequestType == PathingRequestFlee::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Flee Request");
    else if (uirequestType == PathingRequestFly::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Fly Request");
    else if (uirequestType == PathingRequestFlyAction::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Fly Action Request");
    else if (uirequestType == PathingRequestFlyHover::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Fly Hover Request");
    else if (uirequestType == PathingRequestFlyOrbit::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Fly Orbit Request");
    else if (uirequestType == PathingRequestFlyLand::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Fly Land Request");
    else if (uirequestType == PathingRequestFlyTakeOff::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Fly TakeOff Request");
    else if (uirequestType == PathingRequestHide::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Hide Request");
    else if (uirequestType == PathingRequestLOS::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Line of Sight Request");
    else if (uirequestType == PathingRequestOptimalLocation::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Optimal Location Request");
    else if (uirequestType == PathingRequestSafeStraightLine::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Safe Straight Line Request");
    else if (uirequestType == PathingRequestClosePoint::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Close Point Request");
    else if (uirequestType == PathingRequestClosestGoal::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Closest Goal Request");
    else if (uirequestType == PathingRequestCover::GetClassType())
        BSsprintf(apBuffer, uiBufferSize, "Find Cover Request");
    else
        BSsprintf(apBuffer, uiBufferSize, "<Unknown Request Type>");
}

PathManagerReturnTypeHelper::PathManagerReturnTypeHelper() : eLastResult(MovementPathManagerAgentReturnData::CONTINUE_PATHING), iLastTime(0) {
}

// The last result that was not to continue stays for some seconds.
void PathManagerReturnTypeHelper::Update(char *apBuffer, unsigned int aiBufferSize, MovementPathManagerAgentReturnData::AGENT_RESULT aeNewValue) {
    unsigned __int64 icurrentTime = appTimer.QTimeMS();
    float ftimeSinceLastChange = static_cast<float>((icurrentTime - iLastTime) / 1000);
    if (aeNewValue != MovementPathManagerAgentReturnData::CONTINUE_PATHING) {
        eLastResult = aeNewValue;
        iLastTime = icurrentTime;
        BSsprintf(apBuffer, aiBufferSize, "%s (0 seconds ago)", GetString(aeNewValue));
    } else if (ftimeSinceLastChange < fPathManagerReturnTypeDisplayDelayC) {
        BSsprintf(apBuffer, aiBufferSize, "%s (%.2f seconds ago)", GetString(eLastResult), ftimeSinceLastChange);
    } else {
        BSsprintf(apBuffer, aiBufferSize, "%s", GetString(aeNewValue));
    }
}

const char *PathManagerReturnTypeHelper::GetString(MovementPathManagerAgentReturnData::AGENT_RESULT aeResult) const {
    const char *preturnString = "<Unknown return value>";
    switch (aeResult) {
    case MovementPathManagerAgentReturnData::CONTINUE_PATHING:
        preturnString = "CONTINUE";
        break;
    case MovementPathManagerAgentReturnData::SHOULD_STOP:
        preturnString = "STOP";
        break;
    case MovementPathManagerAgentReturnData::SHOULD_WAIT:
        preturnString = "WAIT";
        break;
    case MovementPathManagerAgentReturnData::SHOULD_REPATH:
        preturnString = "REPATH";
        break;
    case MovementPathManagerAgentReturnData::SHOULD_FAIL:
        preturnString = "FAIL";
        break;
    }
    return preturnString;
}

DebugVariableViewerPathManagerAgent::DebugVariableViewerPathManagerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pTextBox = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s: ", VariableName.QString());
    pTextBox->SetText(buffer, false);
}

bool DebugVariableViewerPathManagerAgent::Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData) {
    char resultString[260];
    resultHelper.Update(resultString, sizeof(resultString), arData.Second);

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s: %s", VariableName.QString(), resultString);
    pTextBox->SetText(buffer, false);
    return true;
}

void DebugVariableViewerPathManagerAgent::DoSetEnabled(bool abEnabled) {
    pTextBox->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

DebugVariableViewerPathManagerAgent::~DebugVariableViewerPathManagerAgent() {
    rOverlay.RemoveWidget(pTextBox);
}

PathFollowerViewer::PathFollowerViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>(arOverlay, arName) {
}

void PathFollowerViewer::OnButtonBarClick(unsigned int) {
    if (!spCollection) {
        IDebugVariableCollectionManager::QInstance().AddCollection(spCollection);
        spCollection->SetName(VariableName);
        spCollection->AddVariable(AgentStateStringC, DebugViewers::TextType);
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

PathFollowerFlightViewer::PathFollowerFlightViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>(arOverlay, arName) {
}

void PathFollowerFlightViewer::OnButtonBarClick(unsigned int) {
    if (!spCollection) {
        IDebugVariableCollectionManager::QInstance().AddCollection(spCollection);
        spCollection->SetName(VariableName);
        spCollection->AddVariable(AgentStateStringC, DebugViewers::TextType);
        spCollection->AddVariable(ForeYawString, DebugViewers::FloatAngleType);
        spCollection->AddVariable(ForePitchString, DebugViewers::FloatAngleType);
        spCollection->AddVariable(AftYawString, DebugViewers::FloatAngleType);
        spCollection->AddVariable(AftPitchString, DebugViewers::FloatAngleType);
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

bool PathFollowerFlightViewer::Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData) {
    bool bres = DebugVariableViewerFormattedString<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>::Update(arData);
    if (spCollection) {
        const MovementAgentPathFollowerFlight *ppathFollower = static_cast<const MovementAgentPathFollowerFlight *>(arData.First.GetPtr());
        spCollection->UpdateVariable(AgentStateStringC, GetCurrentStateString(ppathFollower->QCurrentState()));
    }
    return bres;
}

const char *PathFollowerFlightViewer::GetCurrentStateString(MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE aeState) const {
    const char *pret = "<Unknown State>";
    switch (aeState) {
    case MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_IDLE:
        pret = "Idle";
        break;
    case MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_FOLLOWING_PATH:
        pret = "Following Path";
        break;
    case MovementAgentPathFollowerFlight::PATH_FOLLOWER_STATE_PATH_COMPLETE:
        pret = "Path Complete";
        break;
    }
    return pret;
}

const BSFixedString PathFollowerFlightViewer::ForeYawString("Fore Yaw");

const BSFixedString PathFollowerFlightViewer::ForePitchString("Fore Pitch");

const BSFixedString PathFollowerFlightViewer::AftYawString("Aft Yaw");

const BSFixedString PathFollowerFlightViewer::AftPitchString("Aft Pitch");

ErrorTrackerViewer::ErrorTrackerViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>(arOverlay, arName) {
}

void ErrorTrackerViewer::OnButtonBarClick(unsigned int) {
    if (!spCollection) {
        IDebugVariableCollectionManager::QInstance().AddCollection(spCollection);
        spCollection->SetName(VariableName);
        spCollection->AddVariable(ActualDisplacementString, DebugViewers::FloatDistanceType);
        spCollection->AddVariable(PredictedDisplacementString, DebugViewers::FloatDistanceType);
        spCollection->AddVariable(ErrorString, DebugViewers::FloatDistanceType);
        spCollection->AddVariable(XYErrorString, DebugViewers::FloatDistanceType);
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

bool ErrorTrackerViewer::Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData) {
    bool bres = DebugVariableViewerFormattedString<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>::Update(arData);
    if (spCollection) {
        const MovementPathManagerAgentStaticAvoider *pstaticAvoider = static_cast<const MovementPathManagerAgentStaticAvoider *>(arData.First.GetPtr());
        spCollection->UpdateVariable(ActualDisplacementString, pstaticAvoider->QErrorTracker().QActualDisplacement());
        spCollection->UpdateVariable(PredictedDisplacementString, pstaticAvoider->QErrorTracker().QPredictedDisplacement());
        spCollection->UpdateVariable(ErrorString, pstaticAvoider->QErrorTracker().QError());
        spCollection->UpdateVariable(XYErrorString, pstaticAvoider->QErrorTracker().QErrorXY());
    }
    return bres;
}

const BSFixedString ErrorTrackerViewer::ActualDisplacementString("Actual Displacement");

const BSFixedString ErrorTrackerViewer::PredictedDisplacementString("Predicted Displacement");

const BSFixedString ErrorTrackerViewer::ErrorString("Error");

const BSFixedString ErrorTrackerViewer::XYErrorString("XY Error");

ActorAvoiderViewer::ActorAvoiderViewer(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>(arOverlay, arName) {
}

void ActorAvoiderViewer::OnButtonBarClick(unsigned int) {
    if (!spCollection) {
        IDebugVariableCollectionManager::QInstance().AddCollection(spCollection);
        spCollection->SetName(VariableName);
        spCollection->AddVariable(AgentStateStringC, DebugViewers::TextType);
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

bool ActorAvoiderViewer::Update(const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData) {
    return DebugVariableViewerFormattedString<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>>::Update(arData);
}

void ActorAvoiderViewer::PrintText(char *apBuffer, unsigned int aiMaxSize, const BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT> &arData) {
    char resultString[260];
    resultHelper.Update(resultString, sizeof(resultString), arData.Second);
    BSsprintf(apBuffer, aiMaxSize, "%s", resultString);
}

DebugVariableViewerTweenerAgent::DebugVariableViewerTweenerAgent(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerExpandable<BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaTweenerAgentOutputData>>(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    position.x += 5;
    position.y += dimensions.y;
    pTranslation = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
    position.y += dimensions.y;
    pAngle = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
}

void DebugVariableViewerTweenerAgent::OnButtonBarClick(unsigned int) {
    if (!spCollection) {
        IDebugVariableCollectionManager::QInstance().AddCollection(spCollection);
        spCollection->SetName(VariableName);
        spCollection->AddVariable(TranslationDirectionString, DebugViewers::NiPoint3EulerType);
        spCollection->AddVariable(TranslationSpeedString, DebugViewers::FloatSpeedType);
        spCollection->AddVariable(RotationSpeedString, DebugViewers::NiPoint3EulerSpeedType);
    } else {
        IDebugVariableCollectionManager::QInstance().RemoveCollection(spCollection);
        spCollection = nullptr;
    }
}

bool DebugVariableViewerTweenerAgent::Update(const BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaTweenerAgentOutputData> &arData) {
    char buffer[260];
    NiPoint3 transEuler = NiPoint3::ZERO;
    float fspeed = 0.0f;
    if (QEnabled()) {
        transEuler = NiPoint3(MovementUtils::ComputePitchFromVector(arData.Second.Velocity), 0.0f,
                              MovementUtils::ComputeHeadingFromVector(arData.Second.Velocity));
        fspeed = arData.Second.Velocity.Length();
    }

    BSsprintf(buffer, sizeof(buffer), "Translation: (%.2f, %.2f, %.2f) deg, Speed: %.2f unit/s", transEuler.x * RAD_TO_DEG, transEuler.y * RAD_TO_DEG,
              transEuler.z * RAD_TO_DEG, fspeed);
    pTranslation->SetText(buffer, false);
    BSsprintf(buffer, sizeof(buffer), "Rotation: (%.2f, %.2f, %.2f) deg/s", arData.Second.RotationSpeed.x * RAD_TO_DEG,
              arData.Second.RotationSpeed.y * RAD_TO_DEG, arData.Second.RotationSpeed.z * RAD_TO_DEG);
    pAngle->SetText(buffer, false);

    if (spCollection) {
        spCollection->UpdateVariable(TranslationDirectionString, transEuler);
        spCollection->UpdateVariable(TranslationSpeedString, fspeed);
        spCollection->UpdateVariable(RotationSpeedString, arData.Second.RotationSpeed);
    }
    return true;
}

void DebugVariableViewerTweenerAgent::DoSetEnabled(bool abEnabled) {
    pTranslation->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    pAngle->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    if (spCollection) {
        spCollection->SetEnable(TranslationDirectionString, abEnabled);
        spCollection->SetEnable(TranslationSpeedString, abEnabled);
        spCollection->SetEnable(RotationSpeedString, abEnabled);
    }
}

void DebugVariableViewerTweenerAgent::PrintText(char *, unsigned int, const BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaTweenerAgentOutputData> &) {
}

DebugVariableViewerTweenerAgent::~DebugVariableViewerTweenerAgent() {
    rOverlay.RemoveWidget(pTranslation);
    rOverlay.RemoveWidget(pAngle);
}

const BSFixedString DebugVariableViewerTweenerAgent::TranslationDirectionString("Translation Direction");

const BSFixedString DebugVariableViewerTweenerAgent::TranslationSpeedString("Translation Speed");

const BSFixedString DebugVariableViewerTweenerAgent::RotationSpeedString("Rotation Speed");

// Rotations are in degrees.
bool DebugVariableViewerMaxSpeeds::Update(const Movement::MaxSpeeds &arData) {
    char buffer[260];
    for (unsigned int i = 0; i < Movement::TYPE_COUNT; ++i) {
        for (unsigned int j = 0; j < Movement::DIR_COUNT; ++j) {
            float fspeed = arData.Speeds[j][i];
            if (j >= Movement::ROTATIONS && j < Movement::DIR_COUNT)
                fspeed *= RAD_TO_DEG;
            BSsprintf(buffer, sizeof(buffer), "%.2f", fspeed);
            pTextBoxes[(j + 1) * 5 + i + 1]->SetText(buffer, false);
        }
    }
    return true;
}

DebugVariableViewerMaxSpeeds::~DebugVariableViewerMaxSpeeds() {
    rOverlay.RemoveWidget(pName);
    for (unsigned int i = 0; i < 5; ++i) {
        for (unsigned int j = 0; j < 8; ++j)
            rOverlay.RemoveWidget(pTextBoxes[j * 5 + i]);
    }
}

void DebugVariableViewerMaxSpeeds::DoSetEnabled(bool abEnabled) {
    pName->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    for (unsigned int i = 0; i < 5; ++i) {
        for (unsigned int j = 0; j < 8; ++j)
            pTextBoxes[j * 5 + i]->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    }
}

DebugVariableViewerPathBuilderInfos::DebugVariableViewerPathBuilderInfos(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<BSScrapArray<BSTTuple<unsigned int, BSFixedString> > >(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s:", VariableName.QString());
    pName->SetText(buffer, false);

    for (unsigned int i = 0; i < iMaxMessageLines; ++i) {
        position.y += dimensions.y;
        pLines[i] = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
    }
}

// The first of a message is how bad it is.
bool DebugVariableViewerPathBuilderInfos::Update(const BSScrapArray<BSTTuple<unsigned int, BSFixedString> > &arData) {
    unsigned int colors[3] = {0xFFFFFFFF, 0xFFFFFF00, 0xFFFF0000};
    unsigned int i;
    for (i = 0; i < BSMIN(arData.QSize(), 50u); ++i) {
        pLines[i]->SetColor(colors[arData[i].First]);
        pLines[i]->SetText(arData[i].Second, false);
    }

    for (; i < iMaxMessageLines; ++i)
        pLines[i]->SetText("", false);
    return true;
}

DebugVariableViewerPathBuilderInfos::~DebugVariableViewerPathBuilderInfos() {
    rOverlay.RemoveWidget(pName);
    for (unsigned int i = 0; i < iMaxMessageLines; ++i)
        rOverlay.RemoveWidget(pLines[i]);
}

void DebugVariableViewerPathBuilderInfos::DoSetEnabled(bool abEnabled) {
    pName->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    for (unsigned int i = 0; i < iMaxMessageLines; ++i)
        pLines[i]->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

DebugVariableViewerPathingSolution::DebugVariableViewerPathingSolution(IDebugOverlay &arOverlay, const BSFixedString &arName)
    : DebugVariableViewerTyped<BSTSmartPointer<BSPathingSolution> >(arOverlay, arName) {
    BSTPoint2<unsigned int> position = BSTPoint2<unsigned int>::ZERO;
    BSTPoint2<unsigned int> dimensions;
    arOverlay.GetDefaultWidgetDimensions(dimensions);
    pName = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));

    char buffer[260];
    BSsprintf(buffer, sizeof(buffer), "%s:", VariableName.QString());
    pName->SetText(buffer, false);

    for (unsigned int i = 0; i < iMaxMessageLines; ++i) {
        position.y += dimensions.y;
        pLines[i] = static_cast<IBSTextWidget *>(arOverlay.AddWidget(InterfaceStrings::QTextWidget(), position, dimensions));
    }
}

DebugVariableViewerPathingSolution::~DebugVariableViewerPathingSolution() {
    rOverlay.RemoveWidget(pName);
    for (unsigned int i = 0; i < iMaxMessageLines; ++i)
        rOverlay.RemoveWidget(pLines[i]);
}

void DebugVariableViewerPathingSolution::DoSetEnabled(bool abEnabled) {
    pName->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
    for (unsigned int i = 0; i < iMaxMessageLines; ++i)
        pLines[i]->SetColor(abEnabled ? 0xFFFFFFFF : 0xFF808080);
}

namespace {

AutoRegisterViewer<BSTSmartPointer<MovementControllerNPC>, DebugVariableViewerNPCControllerState> autoRegisterNPCControllerState(MovementDebugViewers::NPCControllerStateType);

AutoRegisterViewer<BSTSmartPointer<MovementPathManagerArbiter>, DebugVariableViewerPathManagerState> autoRegisterPathManagerState(MovementDebugViewers::PathManagerStateType);

AutoRegisterViewer<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>, PathFollowerViewer> autoRegisterPathFollower(MovementDebugViewers::PathFollowerViewerType);

AutoRegisterViewer<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>, PathFollowerFlightViewer> autoRegisterPathFollowerFlight(MovementDebugViewers::PathFollowerFlightViewerType);

AutoRegisterViewer<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>, ErrorTrackerViewer> autoRegisterStaticAvoider(MovementDebugViewers::StaticAvoiderViewerType);

AutoRegisterViewer<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>, ActorAvoiderViewer> autoRegisterActorAvoider(MovementDebugViewers::ActorAvoiderViewerType);

AutoRegisterViewer<BSTTuple<BSTSmartPointer<MovementAgent>, MovementPathManagerAgentReturnData::AGENT_RESULT>, DebugVariableViewerPathManagerAgent> autoRegisterPathManagerAgentOuput(MovementDebugViewers::PathManagerAgentOutputType);

AutoRegisterViewer<BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaPlannerOutputData>, DebugVariableViewerPlannerAgent> autoRegisterPlannerAgentOuput(MovementDebugViewers::PlannerAgentOutputType);

AutoRegisterViewer<BSTTuple<BSTSmartPointer<MovementAgent>, SmallDeltaTweenerAgentOutputData>, DebugVariableViewerTweenerAgent> autoRegisterTweenerAgentOutput(MovementDebugViewers::TweenerAgentOutputType);

AutoRegisterViewer<MovementPlannerPredictedNodes, DebugVariableViewerMovementNodeQueue> autoRegisterNodeQueue(MovementDebugViewers::NodeQueueViewerType);

AutoRegisterViewer<BSTSmartPointer<BSPathingRequest>, DebugVariableViewerPathingRequest> autoRegisterPathingRequestViewer(MovementDebugViewers::PathingRequestType);

AutoRegisterViewer<PathingRequestData, DebugVariableViewerPathingRequestData> autoRegisterPathingRequestInfoViewer(MovementDebugViewers::PathingRequestInfoType);

AutoRegisterViewer<BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> >, DebugVariableViewerHandlerAgent> autoRegisterHandlerAgentOuput(MovementDebugViewers::HandlerAgentOutputType);

AutoRegisterViewer<Movement::MaxSpeeds, DebugVariableViewerMaxSpeeds> autoRegisterMaxSpeedViewer(MovementDebugViewers::MaxSpeedViewerType);

AutoRegisterViewer<BSScrapArray<BSTTuple<unsigned int, BSFixedString> >, DebugVariableViewerPathBuilderInfos> autoRegisterPathBuilderMessages(MovementDebugViewers::PathBuilderMessagesType);

AutoRegisterViewer<BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> >, DebugVariableViewerPlayerControlsHandlerAgent> autoRegisterPlayerControlsViewer(MovementDebugViewers::PlayerControlsType);

AutoRegisterViewer<BSScrapArray<PathingRequestData>, DebugVariableViewerPathingRequestArray> autoRegisterPathingRequestArrayViewer(MovementDebugViewers::PathingRequestArrayType);

AutoRegisterViewer<BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> >, SprintActionAgentViewer> autoRegisterSprintActionAgentOuput(MovementDebugViewers::SprintActionAgentOutputType);

AutoRegisterViewer<BSTSmartPointer<BSPathingSolution>, DebugVariableViewerPathingSolution> autoRegisterPathingSolution(MovementDebugViewers::PathingSolutionType);

}  // namespace
