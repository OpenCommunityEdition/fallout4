// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureCompanionUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/imovementmessageinterface.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/processlists.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/pathfinding/pathing/pathfind.h"

template void ProcessLists::ForHighProcessArray<Pathing::AddAvoidNodesForActorFunctor>(Pathing::AddAvoidNodesForActorFunctor &) const;
template IMovementMessageInterface * MovementControllerAI::GetInterface<IMovementMessageInterface>();
