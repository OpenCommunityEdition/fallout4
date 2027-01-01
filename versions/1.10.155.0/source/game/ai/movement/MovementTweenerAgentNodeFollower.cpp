#include "bscore/bsautolock.h"
#include "bscore/bsreadwritelock.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/movement/itweenernodefollowersetup.h"
#include "game/ai/movement/movementtweeneragentnodefollower.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

const BSFixedString ITweenerNodeFollowerSetup::TypeString("ITweenerNodeFollowerSetup");

namespace {

AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower> autoRegisterMovementTweenerAgentNodeFollower(MovementTweenerAgentNodeFollower::QClassAgentType(), MovementTweenerAgentNodeFollower::QClassAgentSaveType());

}  // namespace

void MovementTweenerAgentNodeFollower::RegisterWithController(IMovementControllerRegisterInterface &arRegisterInterface) {
    pRegisterInterface = &arRegisterInterface;
    arRegisterInterface.RegisterInterface(ITweenerNodeFollowerSetup::TypeString, *this);
}

void MovementTweenerAgentNodeFollower::UnregisterWithController() {
    if (pRegisterInterface) {
        pRegisterInterface->UnregisterInterface(ITweenerNodeFollowerSetup::TypeString);
        pRegisterInterface = 0;
    }
}

const BSFixedString &MovementTweenerAgentNodeFollower::GetAgentType() const {
    static BSFixedString typeString("Node Follower");
    return typeString;
}

const BSFixedString &MovementTweenerAgentNodeFollower::QClassAgentType() {
    static BSFixedString typeString("Node Follower");
    return typeString;
}

unsigned char MovementTweenerAgentNodeFollower::GetAgentSaveType() const {
    return 141;
}

unsigned char MovementTweenerAgentNodeFollower::QClassAgentSaveType() {
    return 141;
}

void MovementTweenerAgentNodeFollower::SetFollowNode(NiPointer<NiAVObject> &aspNodeToFollow) {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(Lock);
    spNodeToFollow = aspNodeToFollow;
}

void MovementTweenerAgentNodeFollower::SaveGame(BSPathingStreamWrite &arPathingStreamWrite) const {}

void MovementTweenerAgentNodeFollower::LoadGame(BSPathingStreamRead &arPathingStreamRead) {}
