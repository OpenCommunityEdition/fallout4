#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/movementagentactoravoider.h"
#include "bspathfinding/movementagentactorstate.h"
#include "bspathfinding/movementagentpathfollowerflight.h"
#include "bspathfinding/movementagentpathfollowerstandard.h"
#include "bspathfinding/movementagentpathfollowervirtual.h"
#include "bspathfinding/movementcontrollerdescription.h"
#include "bspathfinding/movementhandleragentanglepassthrough.h"
#include "bspathfinding/movementhandleragentspeedpassthrough.h"
#include "bspathfinding/movementhandleragentstandard.h"
#include "bspathfinding/movementhandleragentstoreplanneroutput.h"
#include "bspathfinding/movementhandleragentstrafing.h"
#include "bspathfinding/movementhandlerarbiter.h"
#include "bspathfinding/movementpathmanageragentavoidbox.h"
#include "bspathfinding/movementpathmanageragentloadedareamonitor.h"
#include "bspathfinding/movementpathmanageragentstaticavoider.h"
#include "bspathfinding/movementpathmanagerarbiter.h"
#include "bspathfinding/movementplanneragentnavmeshbounds.h"
#include "bspathfinding/movementplannerarbiter.h"
#include "bspathfinding/movementpostupdatearbiter.h"
#include "bspathfinding/movementstatefollowpath.h"
#include "bspathfinding/movementstatetweener.h"
#include "bspathfinding/movementtweeneragentfixeddelta.h"
#include "bspathfinding/movementtweeneragenttargetposandvel.h"
#include "bspathfinding/movementtweenerarbiter.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/movementcontrollernpcsetdescriptions.h"
#include "game/ai/movement/movementhandleragentdirectcontrol.h"
#include "game/ai/movement/movementhandleragentplayercontrolsactiontrigger.h"
#include "game/ai/movement/movementhandleragentsprintactiontrigger.h"
#include "game/ai/movement/movementhandleragentstairshelper.h"
#include "game/ai/movement/movementplanneragentdirectcontrol.h"
#include "game/ai/movement/movementplanneragentwarp.h"
#include "game/ai/movement/movementtweeneragentnodefollower.h"
#include "shared/pathfinding/movement/movementhandleragentanimationdriven.h"
#include "shared/pathfinding/movement/movementhandleragentgraphdrivenanimationdriven.h"
#include "shared/pathfinding/movement/movementhandleragentplayercontrols.h"

LoadedSetForHighActorDescription::LoadedSetForHighActorDescription() {
    Arbiters.Add(MovementPathManagerArbiter::QClassArbiterType());
    Arbiters.Add(MovementPlannerArbiter::QClassArbiterType());
    Arbiters.Add(MovementHandlerArbiter::QClassArbiterType());
    Arbiters.Add(MovementTweenerArbiter::QClassArbiterType());
    Arbiters.Add(MovementPostUpdateArbiter::QClassArbiterType());
    Agents.Add(MovementHandlerAgentSprintActionTrigger::QClassAgentType());
    Agents.Add(MovementHandlerAgentPlayerControlsActionTrigger::QClassAgentType());
    Agents.Add(MovementHandlerAgentAnglePassThrough::QClassAgentType());
    Agents.Add(MovementHandlerAgentSpeedPassThrough::QClassAgentType());
    Agents.Add(MovementHandlerAgentStrafing::QClassAgentType());
    Agents.Add(MovementAgentPathFollowerStandard::QClassAgentType());
    Agents.Add(MovementAgentActorState::QClassAgentType());
    Agents.Add(MovementHandlerAgentGraphDrivenAnimationDriven::QClassAgentType());
    Agents.Add(MovementPathManagerAgentLoadedAreaMonitor::QClassAgentType());
    Agents.Add(MovementHandlerAgentPlayerControls::QClassAgentType());
    Agents.Add(MovementPlannerAgentNavmeshBounds::QClassAgentType());
    Agents.Add(MovementPathManagerAgentStaticAvoider::QClassAgentType());
    Agents.Add(MovementAgentActorAvoider::QClassAgentType());
    Agents.Add(MovementPathManagerAgentAvoidBox::QClassAgentType());
    Agents.Add(MovementTweenerAgentFixedDelta::QClassAgentType());
    Agents.Add(MovementTweenerAgentNodeFollower::QClassAgentType());
    Agents.Add(MovementHandlerAgentDirectControl::QClassAgentType());
    Agents.Add(MovementPlannerAgentDirectControl::QClassAgentType());
    Agents.Add(MovementStateTweener::QClassAgentType());
    Agents.Add(MovementStateFollowPath::QClassAgentType());
    Agents.Add(MovementHandlerAgentStairsHelper::QClassAgentType());
    Agents.Add(MovementPlannerAgentWarp::QClassAgentType());
    Agents.Add(MovementTweenerAgentTargetPosAndVel::QClassAgentType());
    Agents.Add(MovementHandlerAgentAnimationDriven::QClassAgentType());
    Agents.Add(MovementHandlerAgentStorePlannerOutput::QClassAgentType());
    Agents.Add(MovementHandlerAgentStandard::QClassAgentType());
}

LoadedSetForLowActorWithFlightDescription::LoadedSetForLowActorWithFlightDescription() {
    Arbiters.Add(MovementPathManagerArbiter::QClassArbiterType());
    Arbiters.Add(MovementPlannerArbiter::QClassArbiterType());
    Agents.Add(MovementAgentPathFollowerVirtual::QClassAgentType());
    Agents.Add(MovementAgentPathFollowerFlight::QClassAgentType());
}
