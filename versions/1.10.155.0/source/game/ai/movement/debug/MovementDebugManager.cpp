#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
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
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementhandleragent.h"
#include "bspathfinding/imovementpathmanageragent.h"
#include "bspathfinding/imovementplanneragent.h"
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
#include "bspathfinding/movementupdatedata.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/movement/debug/movementdebugmanager.h"
#include "game/ai/movement/debug/movementdebugmanager.local.h"
#include "game/ai/movement/debug/movementdebugtypes.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/debug/debugtextmanager.h"
#include "game/misc/main.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/misc/handlemanager.h"
#include "shared/pathfinding/movement/movementhandleragentplayercontrols.h"
#include "shared/tesforms/world/tesobjectrefr.h"

#undef BS_FILE
#define BS_FILE "AI\\Movement\\Debug\\MovementDebugManager.cpp"
SmallDeltaTweenerAgentOutputData &SmallDeltaTweenerAgentOutputData::operator=(const MovementTweenerAgentOutputData &arGameData) {
    if (appTimer.QDeltaSeconds() > 0.0f) {
        Velocity = arGameData.DeltaVector / appTimer.QDeltaSeconds();
        RotationSpeed = arGameData.DeltaRotation / appTimer.QDeltaSeconds();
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

void MovementDebugManagerImpl::MovementPathManagerDataTracker::TrackAgentData(const IMovementPathManagerAgent &arAgent,
                                                                              const MovementPathManagerAgentReturnData::AGENT_RESULT &arData) {
    MovementDebugManagerImpl::MovementAgentDataTrackerBase<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT,
        MovementPathManagerAgentReturnData::AGENT_RESULT>::TrackAgentData(arAgent, arData);
}

bool MovementDebugManagerImpl::MovementPathManagerDataTracker::FindRequestDataByRequest(const PathingRequestData &arRequestData,
                                                                                        const BSTSmartPointer<BSPathingRequest,
                                                                                        BSTSmartPointerIntrusiveRefCount> &aspRequest) {
    return arRequestData.spRequest == aspRequest;
}

void MovementDebugManagerImpl::MovementPathManagerDataTracker::TrackNavmeshSearchResult(const BSScrapArray<BSFastNavmeshTriLocation> &arScrapArray, const BSScrapArray<BSFastNavmeshEdgeHandle> &arScrapArray2) {}

void MovementDebugManagerImpl::MovementControllerDataTracker::TrackData(const MovementUpdateDataSmallDelta &arData) {
    Data = arData;
}

const MovementUpdateStoredData &MovementDebugManagerImpl::MovementControllerDataTracker::QTrackedData() const {
    return Data;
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

TurnViewerOnOff::TurnViewerOnOff(const BSTSmartPointer<IDebugVariableCollection> &aspCollection, bool abEnable) : spCollection(aspCollection), bEnable(abEnable) {
}

UpdateHandlerDataFunctor::UpdateHandlerDataFunctor(const BSTSmartPointer<IDebugVariableCollection> &aspCollection,
                                                   MovementDebugManagerImpl::HandlerAgentUpdateDataTrackerType &arInTracker,
                                                   MovementDebugManagerImpl::HandlerAgentOutputDataTrackerType &arOutTracker, unsigned int aiLineIndex)
    : spCollection(aspCollection), rInTracker(arInTracker), rOutTracker(arOutTracker), iCurrentLineIndex(aiLineIndex) {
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

}  // namespace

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
