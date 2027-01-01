// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerAgentTargetPosAndVel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bscore/bscoremath.h"
#include "bspathfinding/imovementqueryanimdeltas.h"
#include "bspathfinding/imovementregisteragent.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementtweeneragenttargetposandvel.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template IMovementQueryAnimDeltas * IMovementControllerRegisterInterface::GetInterface<IMovementQueryAnimDeltas>();
template AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>::Destroy(MovementAgent const *) const;
template struct Emit<void (MovementTweenerAgentTargetPosAndVel::StateData::*)(), &MovementTweenerAgentTargetPosAndVel::StateData::Init>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MovementTweenerAgentTargetPosAndVel::StateData(); }
#pragma inline_depth()
