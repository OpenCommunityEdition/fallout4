// The inline functions and templates of headers that the original's compiler wrote out for MovementTweenerAgentFixedDelta.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bscore/bscoremath.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementtweeneragentfixeddelta.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>::Destroy(MovementAgent const *) const;
template struct Emit<void (MovementTweenerAgentFixedDelta::StateData::*)(), &MovementTweenerAgentFixedDelta::StateData::Init>;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MovementTweenerAgentFixedDelta::StateData(); }
#pragma inline_depth()
