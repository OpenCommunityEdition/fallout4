// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerAgentTargetPosAndVel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/imovementqueryanimdeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementtweeneragenttargetposandvel.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template IMovementQueryAnimDeltas * IMovementControllerRegisterInterface::GetInterface<IMovementQueryAnimDeltas>();
template AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>();
template AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>::~AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>();
template BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::~BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>();
template MovementAgent * BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::Destroy(MovementAgent const *) const;
