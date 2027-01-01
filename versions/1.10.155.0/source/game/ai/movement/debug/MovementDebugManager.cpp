#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bscore/memorycontexttracker.h"
#include "bsdiag/idebugvariablecollection.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsproceduralgeometry.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsmenu/bstinterpolator.h"
#include "bsmenu/debugtext.h"
#include "bsmenu/ui.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplanneragent.h"
#include "bspathfinding/imovementquerypathingstate.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/imovementtweeneragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementagentactoravoider.h"
#include "bspathfinding/movementagentdatatracker.h"
#include "bspathfinding/movementagentpathfollowerflight.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementarbiter.h"
#include "bspathfinding/movementhandlerarbiter.h"
#include "bspathfinding/movementhandleroutputdata.h"
#include "bspathfinding/movementhandlerupdatedata.h"
#include "bspathfinding/movementpathmanageragentstaticavoider.h"
#include "bspathfinding/movementpathmanagerarbiter.h"
#include "bspathfinding/movementplanneragentreturndata.h"
#include "bspathfinding/movementplannerarbiter.h"
#include "bspathfinding/movementtweeneragentoutputdata.h"
#include "bspathfinding/movementtweenerarbiter.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/movement/debug/movementdebugmanager.h"
#include "game/ai/movement/debug/movementdebugmanager.local.h"
#include "game/ai/movement/debug/movementdebugtypes.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/debug/debugtextmanager.h"
#include "game/debug/overlay/debugvariableviewer.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/handlemanager.h"
#include "shared/pathfinding/movement/movementhandleragentplayercontrols.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "AI\\Movement\\Debug\\MovementDebugManager.cpp"
SmallDeltaTweenerAgentOutputData &SmallDeltaTweenerAgentOutputData::operator=(const MovementTweenerAgentOutputData &arGameData) {
    const float fdelta = appTimer.QDeltaSeconds();
    if (fdelta > 0.0f) {
        Velocity = arGameData.DeltaVector / fdelta;
        RotationSpeed = arGameData.DeltaRotation / fdelta;
    } else {
        Velocity = NiPoint3::ZERO;
        RotationSpeed = NiPoint3::ZERO;
    }
    return *this;
}
const unsigned int MovementDebugManagerImpl::MovementPathManagerDataTracker::uiMaxRequestHistory = 8;

const BSFixedString PathManagerString("Path Manager Arbiter");

const BSFixedString PlannerString("Planner Arbiter");

const BSFixedString HandlerString("Handler Arbiter");

const BSFixedString TweenerString("Tweener Arbiter");

const BSFixedString ControllerStateString("Controller State");

const BSFixedString StateString("State");

const BSFixedString CurrentRequestString("Current Request");

const BSFixedString PlannerMovementAngleString("Planner Movement Angle");

const BSFixedString PlannerMovementSpeedString("Planner Movement Speed");

const BSFixedString PlannerFacingAngleString("Planner Facing Angle");

const BSFixedString PlannerMovementNodeQueueString("Predicted Node Queue");

const BSFixedString HandlerMovementAngleString("Handler Movement Angle");

const BSFixedString HandlerMovementSpeedString("Handler Movement Speed");

const BSFixedString HandlerRotationSpeedString("Handler Rotation Speed");

const BSFixedString TweenerVelocityString("Tweener Velocity");

const BSFixedString TweenerRotationSpeedString("Tweener Rotation Speed");

const BSFixedString MovementMaxSpeedsString("Max Speeds");

const BSFixedString OutputGraphsString("Output Graphs");

const BSFixedString OutputMovementYawAngleString("Output Direction (Z)");

const BSFixedString OutputMovementPitchAngleString("Output Direction (X)");

const BSFixedString OutputMovementSpeedString("Requested Speed");

const BSFixedString OutputAnimationSpeedString("Animation Speed");

const BSFixedString CurrentSpeedString("Actual Speed");

const BSFixedString OutputYawRotationSpeedString("Output Rotation Speed (Z)");

const BSFixedString OutputPitchRotationSpeedString("Output Rotation Speed (X)");

const BSFixedString PathBuilderMessageString("Path Builder Messages");

const BSFixedString RequestMessagesString("Pathing Request History");

const BSFixedString PathingSolutionString("Pathing Solution");

const BSFixedString PlannerDistanceToStoppingPointString("Distance to action/goal");

const BSFixedString PlannerSpeedAtGoalString("Speed at action/goal");

const BSFixedString PlannerSoftGoalRadius("Soft goal radius");

namespace {

SettingT<INISettingCollection> bGraphOnlySpeedsS("bGraphOnlySpeeds:PathingDebug", false);

}  // namespace

// What moved in a frame, as speeds.
SmallDeltaTweenerAgentOutputData::SmallDeltaTweenerAgentOutputData(const MovementTweenerAgentOutputData &arGameData)
    : Velocity(NiPoint3::ZERO), RotationSpeed(NiPoint3::ZERO) {
    const float fdelta = appTimer.QDeltaSeconds();
    if (fdelta > 0.0f) {
        Velocity = arGameData.DeltaVector / fdelta;
        RotationSpeed = arGameData.DeltaRotation / fdelta;
    }
}

MovementDebugManagerImpl::MovementDebugManagerImpl() : iActorID(0), eLastMovementType(MovementControllerNPC::MT_AI_LAND), iFirstHandlerAgentIndex(0) {
}

MovementDebugManagerImpl::~MovementDebugManagerImpl() {
}

// The overlay is shown for the actor of the debug text, on the first page of Pathing.
void MovementDebugManagerImpl::Update(bool abUpdateData) {
    bool bshown = spMovementControllerNPC != nullptr;
    bool bwantShown = DebugText::QDebugPagesShown() && BSstricmp(DebugTextManager::Instance()->GetScreenDebugPage(), "Pathing") == 0 &&
                      DebugTextManager::Instance()->QScreenSubPage() == 0;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spdebugREFR(Main::hDebugTextReference);
    unsigned int iactorID = spdebugREFR && spdebugREFR->IsActor() ? spdebugREFR->GetFormID() : 0;

    if (bwantShown != bshown || iactorID != iActorID) {
        if (bshown)
            RemoveOverlay();
        iActorID = iactorID;
        if (bwantShown)
            CreateOverlay();
    }

    if (abUpdateData && spMovementControllerNPC)
        UpdateOverlay();
}

unsigned int MovementDebugManagerImpl::AddPathManagerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType) {
    const IMovementPathManagerAgent *ppathManagerInterface = static_cast<const IMovementPathManagerAgent *>(aspAgent->GetPipelineStageInterface(IMovementPathManagerAgent::StageString));
    if (ppathManagerInterface) {
        unsigned int iret = spPathManagerVariables->AddVariable(aspAgent->GetAgentType(), arAgentType);
        PathManagerAgents.Add(aspAgent);
        return iret;
    }
    return UINT_MAX;
}

unsigned int MovementDebugManagerImpl::AddPlannerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType) {
    const IMovementPlannerAgent *pplannerInterface = static_cast<const IMovementPlannerAgent *>(aspAgent->GetPipelineStageInterface(IMovementPlannerAgent::StageString));
    if (pplannerInterface) {
        unsigned int iret = spPlannerVariables->AddVariable(aspAgent->GetAgentType(), arAgentType);
        PlannerAgents.Add(aspAgent);
        return iret;
    }
    return UINT_MAX;
}

unsigned int MovementDebugManagerImpl::AddHandlerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType) {
    const IMovementHandlerAgent *phandlerInterface = static_cast<const IMovementHandlerAgent *>(aspAgent->GetPipelineStageInterface(IMovementHandlerAgent::StageString));
    if (phandlerInterface) {
        unsigned int iret = spHandlerVariables->AddVariable(phandlerInterface->GetHandlerAgentType(), arAgentType);
        HandlerAgents.Add(aspAgent);
        return iret;
    }
    return UINT_MAX;
}

unsigned int MovementDebugManagerImpl::AddTweenerAgent(const BSTSmartPointer<MovementAgent> &aspAgent, const BSFixedString &arAgentType) {
    const IMovementTweenerAgent *ptweenerInterface = static_cast<const IMovementTweenerAgent *>(aspAgent->GetPipelineStageInterface(IMovementTweenerAgent::StageString));
    if (ptweenerInterface) {
        unsigned int iret = spTweenerVariables->AddVariable(aspAgent->GetAgentType(), arAgentType);
        TweenerAgents.Add(aspAgent);
        return iret;
    }
    return UINT_MAX;
}

namespace {

template <class Functor>
void ForEachAgent(BSTArray<BSTSmartPointer<MovementAgent> > &aspAgentsA, const Functor &arFunctor) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (unsigned int i = 0; i < aspAgentsA.QSize() && eresult == BSContainer::Continue; ++i) {
        if (aspAgentsA[i])
            eresult = arFunctor(aspAgentsA[i].GetPtr());
    }
}

template <class AgentType, class Functor>
void ForEachAttachedAgentOfType(const BSTSmartPointer<MovementControllerNPC> &aspController, Functor &arFunctor) {
    aspController->ForEachAttachedAgent(arFunctor);
}

TurnViewerOnOff::TurnViewerOnOff(const BSTSmartPointer<IDebugVariableCollection> &aspCollection, bool abEnable) : spCollection(aspCollection), bEnable(abEnable) {
}

BSContainer::ForEachResult TurnViewerOnOff::operator()(MovementAgent *apAgent) const {
    if (apAgent)
        spCollection->SetEnable(apAgent->GetAgentType(), bEnable);
    return BSContainer::Continue;
}

// Shows what an agent returned in the last frame.
template <class T>
UpdateReturnData<T>::UpdateReturnData(const T &arTracker, IDebugVariableCollection &arCollection) : rTracker(arTracker), rCollection(arCollection) {
}

template <class T>
BSContainer::ForEachResult UpdateReturnData<T>::operator()(MovementAgent *apAgent) const {
    const typename T::AgentT *pinterface = static_cast<const typename T::AgentT *>(apAgent->GetPipelineStageInterface(T::AgentT::StageString));
    if (pinterface) {
        typename T::StoredDataT returnData;
        rTracker.GetTrackedData(*pinterface, returnData);
        rCollection.UpdateVariable(apAgent->GetAgentType(), BSTTuple<BSTSmartPointer<MovementAgent>, typename T::StoredDataT>(
                                                                BSTSmartPointer<MovementAgent>(apAgent), returnData));
    }
    return BSContainer::Continue;
}

UpdateHandlerDataFunctor::UpdateHandlerDataFunctor(const BSTSmartPointer<IDebugVariableCollection> &aspCollection,
                                                   MovementDebugManagerImpl::HandlerAgentUpdateDataTrackerType &arInTracker,
                                                   MovementDebugManagerImpl::HandlerAgentOutputDataTrackerType &arOutTracker, unsigned int aiLineIndex)
    : spCollection(aspCollection), rInTracker(arInTracker), rOutTracker(arOutTracker), iCurrentLineIndex(aiLineIndex) {
}

// The lines are in the order in which the agents run.
BSContainer::ForEachResult UpdateHandlerDataFunctor::operator()(const IMovementHandlerAgent &arAgent) {
    BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> data;
    if (rInTracker.GetTrackedData(arAgent, data.First) && rOutTracker.GetTrackedData(arAgent, data.Second)) {
        spCollection->MoveVariable(arAgent.GetHandlerAgentType(), iCurrentLineIndex);
        spCollection->UpdateVariable(arAgent.GetHandlerAgentType(),
                                     BSTTuple<const IMovementHandlerAgent *, BSTTuple<SmallDeltaHandlerUpdateData, SmallDeltaHandlerOutputData> >(&arAgent, data));
        ++iCurrentLineIndex;
    }
    return BSContainer::Continue;
}

const BSFixedString &GetViewerTypeForAgent(const BSFixedString &arStage, const MovementAgent *apAgent) {
    if (!apAgent)
        return BSFixedString::QEmptyString();

    if (arStage == IMovementPathManagerAgent::StageString) {
        if (apAgent->GetAgentType() == MovementPathManagerAgentStaticAvoider::QClassAgentType())
            return MovementDebugViewers::StaticAvoiderViewerType;
        else if (apAgent->GetAgentType() == MovementAgentActorAvoider::QClassAgentType())
            return MovementDebugViewers::ActorAvoiderViewerType;
        else if (apAgent->GetAgentType() == MovementAgentPathFollowerStandard::QClassAgentType())
            return MovementDebugViewers::PathFollowerViewerType;
        else if (apAgent->GetAgentType() == MovementAgentPathFollowerFlight::QClassAgentType())
            return MovementDebugViewers::PathFollowerFlightViewerType;
        else
            return MovementDebugViewers::PathManagerAgentOutputType;
    } else if (arStage == IMovementPlannerAgent::StageString) {
        return MovementDebugViewers::PlannerAgentOutputType;
    } else if (arStage == IMovementHandlerAgent::StageString) {
        if (apAgent->GetAgentType() == MovementHandlerAgentPlayerControls::QClassAgentType())
            return MovementDebugViewers::PlayerControlsType;
        else
            return MovementDebugViewers::HandlerAgentOutputType;
    } else if (arStage == IMovementTweenerAgent::StageString) {
        return MovementDebugViewers::TweenerAgentOutputType;
    }
    return BSFixedString::QEmptyString();
}

AddAgentViewers::AddAgentViewers(const BSFixedString &arStage, MovementDebugManagerImpl &arManager, AddAgentMethod apMethod)
    : rStage(arStage), pMethod(apMethod), rManager(arManager) {
    BSASSERT(933, apMethod, "nullptr Add agent method passed");
}

BSContainer::ForEachResult AddAgentViewers::operator()(MovementAgent *apAgent) {
    if (pMethod && apAgent->GetPipelineStageInterface(rStage))
        (rManager.*pMethod)(BSTSmartPointer<MovementAgent>(apAgent), GetViewerTypeForAgent(rStage, apAgent));
    return BSContainer::Continue;
}

}  // namespace

void MovementDebugManagerImpl::CreateOverlay() {
    TESForm *pform = TESForm::GetFormByNumericID(iActorID);
    Actor *pactor = pform ? pform->IsActor() : nullptr;
    if (pactor) {
        spMovementControllerNPC = pactor->QMovementControllerNPC();
        if (spMovementControllerNPC) {
            AttachTrackers();

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spVariables)) {
                char temp[260];
                BSsprintf(temp, sizeof(temp), "%s (%08x)", pactor->GetFormEditorID(), iActorID);
                spVariables->SetName(BSFixedString(temp));
                spVariables->AddVariable(ControllerStateString, MovementDebugViewers::NPCControllerStateType);
                spVariables->AddVariable(StateString, MovementDebugViewers::PathManagerStateType);

                const bool bshowPitchVariablesC = pactor->DoesFloat() || pactor->DoesFly();
                if (IDebugVariableCollectionManager::QInstance().AddCollection(spOutputGraphs)) {
                    spOutputGraphs->SetName(OutputGraphsString);
                    if (!bGraphOnlySpeedsS.Bool()) {
                        spOutputGraphs->AddVariable(OutputMovementYawAngleString, DebugViewers::FloatAngleGraphType);
                        if (bshowPitchVariablesC)
                            spOutputGraphs->AddVariable(OutputMovementPitchAngleString, DebugViewers::FloatAngleGraphType);
                        spOutputGraphs->AddVariable(OutputYawRotationSpeedString, DebugViewers::FloatAngleSpeedGraphType);
                        if (bshowPitchVariablesC)
                            spOutputGraphs->AddVariable(OutputPitchRotationSpeedString, DebugViewers::FloatAngleSpeedGraphType);
                    }
                    spOutputGraphs->AddVariable(OutputMovementSpeedString, DebugViewers::FloatSpeedGraphType);
                    spOutputGraphs->AddVariable(OutputAnimationSpeedString, DebugViewers::FloatSpeedGraphType);
                    spOutputGraphs->AddVariable(CurrentSpeedString, DebugViewers::FloatSpeedGraphType);
                }

                if (IDebugVariableCollectionManager::QInstance().AddCollection(spCurrentRequestInfo)) {
                    spCurrentRequestInfo->SetName(CurrentRequestString);
                    spCurrentRequestInfo->AddVariable(CurrentRequestString, MovementDebugViewers::PathingRequestInfoType);
                    spCurrentRequestInfo->Collapse();
                }

                if (IDebugVariableCollectionManager::QInstance().AddCollection(spMaxSpeeds)) {
                    spMaxSpeeds->SetName(MovementMaxSpeedsString);
                    spMaxSpeeds->AddVariable(MovementMaxSpeedsString, MovementDebugViewers::MaxSpeedViewerType);
                    spMaxSpeeds->Collapse();
                }

                eLastMovementType = spMovementControllerNPC->QCurrentControllerState();
            }

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spRequestMessages)) {
                spRequestMessages->SetName(RequestMessagesString);
                spRequestMessages->AddVariable(RequestMessagesString, MovementDebugViewers::PathingRequestArrayType);
            }

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spPath)) {
                spPath->SetName(PathingSolutionString);
                spPath->AddVariable(PathingSolutionString, MovementDebugViewers::PathingSolutionType);
                spPath->Collapse();
            }

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spPathManagerVariables)) {
                spPathManagerVariables->SetName(PathManagerString);
                spPathManagerVariables->AddVariable(StateString, MovementDebugViewers::PathManagerStateType);
                spPathManagerVariables->AddVariable(BSFixedString("== Agents =="), DebugViewers::TextType);
                spPathManagerVariables->StartGroup();
                AddAgentViewers addPathManagerAgents(IMovementPathManagerAgent::StageString, *this, &MovementDebugManagerImpl::AddPathManagerAgent);
                spMovementControllerNPC->ForEachAttachedAgent(addPathManagerAgents);
                spPathManagerVariables->EndGroup();
                spPathManagerVariables->Collapse();
            }

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spPlannerVariables)) {
                spPlannerVariables->SetName(PlannerString);
                spPlannerVariables->AddVariable(StateString, DebugViewers::TextType);
                spPlannerVariables->AddVariable(BSFixedString("== Agents (W=weight, E=euler angles (deg), S=speed (unit/s)"), DebugViewers::TextType);
                spPlannerVariables->StartGroup();
                AddAgentViewers addPlannerAgents(IMovementPlannerAgent::StageString, *this, &MovementDebugManagerImpl::AddPlannerAgent);
                spMovementControllerNPC->ForEachAttachedAgent(addPlannerAgents);
                spPlannerVariables->EndGroup();

                spPlannerVariables->AddVariable(BSFixedString("== Output =="), DebugViewers::TextType);
                spPlannerVariables->StartGroup();
                spPlannerVariables->AddVariable(PlannerMovementAngleString, DebugViewers::NiPoint3EulerType);
                spPlannerVariables->AddVariable(PlannerMovementSpeedString, DebugViewers::FloatSpeedType);
                spPlannerVariables->AddVariable(PlannerFacingAngleString, DebugViewers::NiPoint3EulerType);
                spPlannerVariables->AddVariable(PlannerDistanceToStoppingPointString, DebugViewers::FloatDistanceType);
                spPlannerVariables->AddVariable(PlannerSpeedAtGoalString, DebugViewers::FloatSpeedType);
                spPlannerVariables->AddVariable(PlannerSoftGoalRadius, DebugViewers::TextType);
                spPlannerVariables->EndGroup();
                spPlannerVariables->Collapse();
            }

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spHandlerVariables)) {
                spHandlerVariables->SetName(HandlerString);
                iFirstHandlerAgentIndex = spHandlerVariables->AddVariable(BSFixedString("== Agents =="), DebugViewers::TextType);
                ++iFirstHandlerAgentIndex;
                spHandlerVariables->StartGroup();
                AddAgentViewers addHandlerAgents(IMovementHandlerAgent::StageString, *this, &MovementDebugManagerImpl::AddHandlerAgent);
                spMovementControllerNPC->ForEachAttachedAgent(addHandlerAgents);
                spHandlerVariables->EndGroup();

                spHandlerVariables->AddVariable(BSFixedString("== Output =="), DebugViewers::TextType);
                spHandlerVariables->StartGroup();
                spHandlerVariables->AddVariable(HandlerMovementAngleString, DebugViewers::NiPoint3EulerType);
                spHandlerVariables->AddVariable(HandlerMovementSpeedString, DebugViewers::FloatSpeedType);
                spHandlerVariables->AddVariable(HandlerRotationSpeedString, DebugViewers::NiPoint3EulerSpeedType);
                spHandlerVariables->EndGroup();
                spHandlerVariables->Collapse();
            }

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spTweenerVariables)) {
                spTweenerVariables->SetName(TweenerString);
                spTweenerVariables->AddVariable(BSFixedString("== Agents =="), DebugViewers::TextType);
                spTweenerVariables->StartGroup();
                AddAgentViewers addTweenerAgents(IMovementTweenerAgent::StageString, *this, &MovementDebugManagerImpl::AddTweenerAgent);
                spMovementControllerNPC->ForEachAttachedAgent(addTweenerAgents);
                spTweenerVariables->EndGroup();

                spTweenerVariables->AddVariable(BSFixedString("== Output =="), DebugViewers::TextType);
                spTweenerVariables->StartGroup();
                spTweenerVariables->AddVariable(TweenerVelocityString, DebugViewers::NiPoint3SpeedType);
                spTweenerVariables->AddVariable(TweenerRotationSpeedString, DebugViewers::NiPoint3EulerSpeedType);
                spTweenerVariables->EndGroup();
                spTweenerVariables->Collapse();
            }

            if (IDebugVariableCollectionManager::QInstance().AddCollection(spPathBuilderMessages)) {
                spPathBuilderMessages->SetName(PathBuilderMessageString);
                spPathBuilderMessages->AddVariable(PathBuilderMessageString, MovementDebugViewers::PathBuilderMessagesType);
                spPathBuilderMessages->Collapse();
            }

            // The request that the controller works on already.
            const IMovementQueryPathingState *pqueryState = static_cast<const IMovementQueryPathingState *>(
                spMovementControllerNPC->GetInterface(IMovementQueryPathingState::TypeString));
            if (pqueryState) {
                BSTSmartPointer<MovementArbiter> sparbiter;
                BSTSmartPointer<MovementPathManagerArbiter> sppathManager;
                if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementPathManagerAgent::StageString, sparbiter)) {
                    sppathManager = static_cast<MovementPathManagerArbiter *>(GetPtr(sparbiter));
                    if (sppathManager && sppathManager->TryLockForRead()) {
                        PathingRequestData requestData;
                        sppathManager->GetCurrentRequest(requestData.spRequest);
                        pqueryState->GetCurrentPath(requestData.spSolution);
                        requestData.eState = PathingRequestData::INVALID;
                        if (requestData.spRequest) {
                            if (pqueryState->IsRequestBuilding(requestData.spRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE)
                                requestData.eState = PathingRequestData::BUILDING;
                            else if (pqueryState->DidRequestFail(requestData.spRequest) == IMovementQueryPathingState::REQUEST_QUERY_TRUE)
                                requestData.eState = PathingRequestData::FAILED;
                            else if (pqueryState->IsRequestProcessing(requestData.spRequest) || pqueryState->DidRequestComplete(requestData.spRequest))
                                requestData.eState = PathingRequestData::SUCCESS;
                        }
                        PathManagerAgentTracker.SetInitialRequest(requestData);
                        sppathManager->UnlockRead();
                    }
                }
            }
        }
    }
}

void MovementDebugManagerImpl::RemoveOverlay() {
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spVariables);
    spVariables = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spOutputGraphs);
    spOutputGraphs = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spCurrentRequestInfo);
    spCurrentRequestInfo = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spMaxSpeeds);
    spMaxSpeeds = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spRequestMessages);
    spRequestMessages = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spPath);
    spPath = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spPathManagerVariables);
    spPathManagerVariables = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spPlannerVariables);
    spPlannerVariables = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spHandlerVariables);
    spHandlerVariables = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spTweenerVariables);
    spTweenerVariables = nullptr;
    IDebugVariableCollectionManager::QInstance().RemoveCollection(spPathBuilderMessages);
    spPathBuilderMessages = nullptr;

    DetachTrackers();
    PathManagerAgents.Clear(true);
    PlannerAgents.Clear(true);
    HandlerAgents.Clear(true);
    TweenerAgents.Clear(true);
    spMovementControllerNPC = nullptr;
}

void MovementDebugManagerImpl::UpdateOverlay() {
    if (spMovementControllerNPC) {
        BSTSmartPointer<MovementArbiter> sparbiter;
        BSTSmartPointer<MovementPathManagerArbiter> sppathManager;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementPathManagerAgent::StageString, sparbiter))
            sppathManager = static_cast<MovementPathManagerArbiter *>(GetPtr(sparbiter));

        BSTSmartPointer<MovementPlannerArbiter> spplanner;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementPlannerAgent::StageString, sparbiter))
            spplanner = static_cast<MovementPlannerArbiter *>(GetPtr(sparbiter));

        if (spVariables && sppathManager) {
            spVariables->UpdateVariable(ControllerStateString, spMovementControllerNPC);
            spVariables->UpdateVariable(StateString, sppathManager);

            TESForm *pform = TESForm::GetFormByNumericID(iActorID);
            Actor *pactor = pform ? pform->IsActor() : nullptr;
            const bool bshowPitchVariablesC = pactor && (pactor->DoesFloat() || pactor->DoesFly());
            if (spOutputGraphs) {
                if (!bGraphOnlySpeedsS.Bool()) {
                    spOutputGraphs->UpdateVariable(OutputMovementYawAngleString, ControllerTracker.QTrackedData().HandlerOutputData.MovementRotation.z);
                    if (bshowPitchVariablesC)
                        spVariables->UpdateVariable(OutputMovementPitchAngleString, ControllerTracker.QTrackedData().HandlerOutputData.MovementRotation.x);
                    spOutputGraphs->UpdateVariable(OutputYawRotationSpeedString, ControllerTracker.QTrackedData().HandlerOutputData.RotationSpeed.z);
                    if (bshowPitchVariablesC)
                        spOutputGraphs->UpdateVariable(OutputPitchRotationSpeedString, ControllerTracker.QTrackedData().HandlerOutputData.RotationSpeed.x);
                }
                spOutputGraphs->UpdateVariable(OutputMovementSpeedString, ControllerTracker.QTrackedData().HandlerOutputData.fMovementSpeed);
                spOutputGraphs->UpdateVariable(OutputAnimationSpeedString, spMovementControllerNPC->QCurrentState().GetAnimationSpeed());
                spOutputGraphs->UpdateVariable(CurrentSpeedString, spMovementControllerNPC->QCurrentState().GetCurrentSpeed());
            }
            if (spCurrentRequestInfo) {
                PathingRequestData requestData;
                PathManagerAgentTracker.QLastRequestData(requestData);
                spCurrentRequestInfo->UpdateVariable(CurrentRequestString, requestData);
            }
            if (spMaxSpeeds) {
                Movement::MaxSpeeds maxSpeeds;
                spMovementControllerNPC->QCurrentState().GetCurrentMaxSpeeds(maxSpeeds);
                spMaxSpeeds->UpdateVariable(MovementMaxSpeedsString, maxSpeeds);
            }
        }

        if (spRequestMessages) {
            BSScrapArray<PathingRequestData> requests;
            PathManagerAgentTracker.GetRequests(requests);
            spRequestMessages->UpdateVariable(RequestMessagesString, requests);
        }

        if (spPath) {
            BSTSmartPointer<BSPathingSolution> sppathingSolution;
            if (sppathManager && sppathManager->TryLockForRead()) {
                sppathManager->GetCurrentPath(sppathingSolution);
                sppathManager->UnlockRead();
            }
            spPath->UpdateVariable(PathingSolutionString, sppathingSolution);
        }

        if (spPathManagerVariables && sppathManager) {
            spPathManagerVariables->UpdateVariable(StateString, sppathManager);
            PathingRequestData requestData;
            PathManagerAgentTracker.QLastRequestData(requestData);
            spPathManagerVariables->UpdateVariable(CurrentRequestString, requestData);

            TurnViewerOnOff turnPathManagersOff(spPathManagerVariables, false);
            ForEachAgent(PathManagerAgents, turnPathManagersOff);

            TurnViewerOnOff turnPathManagersOn(spPathManagerVariables, true);
            ForEachAttachedAgentOfType<IMovementPathManagerAgent>(spMovementControllerNPC, turnPathManagersOn);

            UpdateReturnData<MovementPathManagerDataTracker> updatePathManagerAgentData(PathManagerAgentTracker, *spPathManagerVariables);
            ForEachAttachedAgentOfType<IMovementPathManagerAgent>(spMovementControllerNPC, updatePathManagerAgentData);
        }

        if (spPlannerVariables && spplanner) {
            spPlannerVariables->UpdateVariable(StateString, spplanner->GetArbitrateNextFrame() ? "Arbitrating" : "Waiting");

            TurnViewerOnOff turnPlannersOff(spPlannerVariables, false);
            ForEachAgent(PlannerAgents, turnPlannersOff);

            TurnViewerOnOff turnPlannersOn(spPlannerVariables, true);
            ForEachAttachedAgentOfType<IMovementPlannerAgent>(spMovementControllerNPC, turnPlannersOn);

            UpdateReturnData<MovementAgentDataTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta, SmallDeltaPlannerOutputData>> updatePlannerAgentData(PlannerAgentTracker, *spPlannerVariables);
            ForEachAttachedAgentOfType<IMovementPlannerAgent>(spMovementControllerNPC, updatePlannerAgentData);

            spPlannerVariables->UpdateVariable(PlannerMovementAngleString, ControllerTracker.QTrackedData().HandlerUpdateData.Translation.QEulerAngles());
            spPlannerVariables->UpdateVariable(PlannerMovementSpeedString, ControllerTracker.QTrackedData().HandlerUpdateData.Translation.QSpeed());
            spPlannerVariables->UpdateVariable(PlannerFacingAngleString, ControllerTracker.QTrackedData().HandlerUpdateData.Angle);
            const bool bhasPredictedGoal = ControllerTracker.QTrackedData().HandlerUpdateData.bValidGoalData;
            spPlannerVariables->SetEnable(PlannerDistanceToStoppingPointString, bhasPredictedGoal);
            spPlannerVariables->SetEnable(PlannerSpeedAtGoalString, bhasPredictedGoal);
            spPlannerVariables->SetEnable(PlannerSoftGoalRadius, bhasPredictedGoal);
            if (bhasPredictedGoal) {
                spPlannerVariables->UpdateVariable(PlannerDistanceToStoppingPointString,
                                                   ControllerTracker.QTrackedData().HandlerUpdateData.fPredictedGoalPathingDistance);
                spPlannerVariables->UpdateVariable(PlannerSpeedAtGoalString, ControllerTracker.QTrackedData().HandlerUpdateData.fPredictedGoalSpeedAtGoal);
                spPlannerVariables->UpdateVariable(PlannerSoftGoalRadius, ControllerTracker.QTrackedData().HandlerUpdateData.bPredictedGoalSoftGoalRadius);
            }
        }

        if (spHandlerVariables) {
            TurnViewerOnOff turnHandlersOff(spHandlerVariables, false);
            ForEachAgent(HandlerAgents, turnHandlersOff);

            TurnViewerOnOff turnHandlersOn(spHandlerVariables, true);
            ForEachAttachedAgentOfType<IMovementHandlerAgent>(spMovementControllerNPC, turnHandlersOn);

            BSTSmartPointer<MovementArbiter> sphandlerAsArbiter;
            if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementHandlerAgent::StageString, sphandlerAsArbiter)) {
                BSTSmartPointer<MovementHandlerArbiter> sphandler(static_cast<MovementHandlerArbiter *>(GetPtr(sphandlerAsArbiter)));
                UpdateHandlerDataFunctor updateHandlerAgentData(spHandlerVariables, HandlerAgentUpdateDataTracker, HandlerAgentOutputDataTracker,
                                                                iFirstHandlerAgentIndex);
                sphandler->ForEachAgent(updateHandlerAgentData);
            }

            spHandlerVariables->UpdateVariable(HandlerMovementAngleString, ControllerTracker.QTrackedData().HandlerOutputData.MovementRotation);
            spHandlerVariables->UpdateVariable(HandlerMovementSpeedString, ControllerTracker.QTrackedData().HandlerOutputData.fMovementSpeed);
            spHandlerVariables->UpdateVariable(HandlerRotationSpeedString, ControllerTracker.QTrackedData().HandlerOutputData.RotationSpeed);
        }

        if (spTweenerVariables) {
            TurnViewerOnOff turnTweenersOff(spTweenerVariables, false);
            ForEachAgent(TweenerAgents, turnTweenersOff);

            TurnViewerOnOff turnTweenersOn(spTweenerVariables, true);
            ForEachAttachedAgentOfType<IMovementTweenerAgent>(spMovementControllerNPC, turnTweenersOn);

            UpdateReturnData<MovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData, SmallDeltaTweenerAgentOutputData>> updateTweenerAgentData(TweenerAgentTracker, *spTweenerVariables);
            ForEachAttachedAgentOfType<IMovementTweenerAgent>(spMovementControllerNPC, updateTweenerAgentData);

            spTweenerVariables->UpdateVariable(TweenerVelocityString, ControllerTracker.QTrackedData().TweenerOutputData.Velocity);
            spTweenerVariables->UpdateVariable(TweenerRotationSpeedString, ControllerTracker.QTrackedData().TweenerOutputData.RotationSpeed);
        }

        if (spPathBuilderMessages) {
            BSScrapArray<BSTTuple<unsigned int, BSFixedString> > messages;
            PathManagerAgentTracker.GetLastPathBuilderMessages(messages);
            spPathBuilderMessages->UpdateVariable(PathBuilderMessageString, messages);
        }

        // The viewers show the last values in another color when the movement has changed.
        MovementControllerNPC::MOVEMENT_TYPE enewMovementType = spMovementControllerNPC->QCurrentControllerState();
        if (enewMovementType != eLastMovementType) {
            eLastMovementType = enewMovementType;
            if (spVariables)
                spVariables->Notify(0xFFFF0000);
            if (spPathManagerVariables)
                spPathManagerVariables->Notify(0xFFFF0000);
            if (spPlannerVariables)
                spPlannerVariables->Notify(0xFFFF0000);
            if (spHandlerVariables)
                spHandlerVariables->Notify(0xFFFF0000);
            if (spTweenerVariables)
                spTweenerVariables->Notify(0xFFFF0000);
        }
    }
}

void MovementDebugManagerImpl::AttachTrackers() {
    if (spMovementControllerNPC) {
        spMovementControllerNPC->SetDataTracker(ControllerTracker);

        BSTSmartPointer<MovementArbiter> sparbiter;
        BSTSmartPointer<MovementPathManagerArbiter> sppathManager;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementPathManagerAgent::StageString, sparbiter)) {
            sppathManager = static_cast<MovementPathManagerArbiter *>(GetPtr(sparbiter));
            sppathManager->SetDataTracker(PathManagerAgentTracker);
        }

        BSTSmartPointer<MovementPlannerArbiter> spplanner;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementPlannerAgent::StageString, sparbiter)) {
            spplanner = static_cast<MovementPlannerArbiter *>(GetPtr(sparbiter));
            spplanner->SetDataTracker(PlannerAgentTracker);
        }

        BSTSmartPointer<MovementHandlerArbiter> sphandler;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementHandlerAgent::StageString, sparbiter)) {
            sphandler = static_cast<MovementHandlerArbiter *>(GetPtr(sparbiter));
            sphandler->SetInDataTracker(HandlerAgentUpdateDataTracker);
            sphandler->SetOutDataTracker(HandlerAgentOutputDataTracker);
        }

        BSTSmartPointer<MovementTweenerArbiter> sptweener;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementTweenerAgent::StageString, sparbiter)) {
            sptweener = static_cast<MovementTweenerArbiter *>(GetPtr(sparbiter));
            sptweener->SetDataTracker(TweenerAgentTracker);
        }
    }
}

void MovementDebugManagerImpl::DetachTrackers() {
    if (spMovementControllerNPC) {
        spMovementControllerNPC->SetDataTracker(MovementControllerNullDataTracker::QInstance());

        BSTSmartPointer<MovementArbiter> sparbiter;
        BSTSmartPointer<MovementPathManagerArbiter> sppathManager;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementPathManagerAgent::StageString, sparbiter)) {
            sppathManager = static_cast<MovementPathManagerArbiter *>(GetPtr(sparbiter));
            sppathManager->SetDataTracker(MovementPathManagerNullTracker::QInstance());
        }

        BSTSmartPointer<MovementPlannerArbiter> spplanner;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementPlannerAgent::StageString, sparbiter)) {
            spplanner = static_cast<MovementPlannerArbiter *>(GetPtr(sparbiter));
            spplanner->SetDataTracker(MovementAgentNullTracker<IMovementPlannerAgent, MovementPlannerAgentReturnDataSmallDelta>::QInstance());
        }

        BSTSmartPointer<MovementHandlerArbiter> sphandler;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementHandlerAgent::StageString, sparbiter)) {
            sphandler = static_cast<MovementHandlerArbiter *>(GetPtr(sparbiter));
            sphandler->SetInDataTracker(MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>::QInstance());
            sphandler->SetOutDataTracker(MovementAgentNullTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>::QInstance());
        }

        BSTSmartPointer<MovementTweenerArbiter> sptweener;
        if (spMovementControllerNPC->GetMovementArbiterForStage(IMovementTweenerAgent::StageString, sparbiter)) {
            sptweener = static_cast<MovementTweenerArbiter *>(GetPtr(sparbiter));
            sptweener->SetDataTracker(MovementAgentNullTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>::QInstance());
        }

        PathManagerAgentTracker.ClearData();
        PlannerAgentTracker.ClearData();
        HandlerAgentUpdateDataTracker.ClearData();
        HandlerAgentOutputDataTracker.ClearData();
        TweenerAgentTracker.ClearData();
    }
}

MovementDebugManager::MovementDebugManager() : pImpl(nullptr) {
    AutoMemContext tempMemContext33(MC_DEBUG_DATA, true, BS_FILE, 1537);
    pImpl = new MovementDebugManagerImpl;
    UI::QInstance().QOverlayUpdateSink().RegisterSink(this);
}

MovementDebugManager::~MovementDebugManager() {
    UI::QInstance().QOverlayUpdateSink().UnregisterSink(this);

    AutoMemContext tempMemContext34(MC_DEBUG_DATA, true, BS_FILE, 1550);
    delete pImpl;
}

// Nothing new comes while the time stands still.
BSEventNotifyControl MovementDebugManager::ProcessEvent(const DebugOverlayUpdateEvent &, BSTEventSource<DebugOverlayUpdateEvent> *) {
    AutoMemContext tempMemContext35(MC_DEBUG_DATA, true, BS_FILE, 1559);
    if (pImpl)
        pImpl->Update(!appMain->GetFreezeTime() && !appMain->IsInMenuMode());
    return Continue;
}
