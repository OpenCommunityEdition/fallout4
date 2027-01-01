#include "bscore/bscoretypes.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/movementcontrollerai.h"
#include "bspathfinding/movementmessage.h"
#include "game/ai/actor.h"
#include "game/ai/movement/movementcontrollernpc.h"
#include "game/ai/movement/movementcontrollernpc.local.h"

namespace {

LoadAgent::LoadAgent(MovementControllerAI &arController) : rController(arController) {}

SaveAgent::SaveAgent(BSPathingStreamWrite &arWriteBuffer) : rWriteBuffer(arWriteBuffer) {}

LoadArbiter::LoadArbiter(MovementControllerAI &arController) : rController(arController) {}

SaveArbiter::SaveArbiter(BSPathingStreamWrite &arWriteBuffer) : rWriteBuffer(arWriteBuffer) {}

}  // namespace

BSContainer::ForEachResult MovementControllerNPC::ProcessMessage(const MovementMessage &arMessage) {
    return pActor->ProcessMessage(arMessage);
}
