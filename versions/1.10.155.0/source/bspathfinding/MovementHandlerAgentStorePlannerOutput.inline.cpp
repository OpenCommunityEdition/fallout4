// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentStorePlannerOutput.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bscore/bscoremath.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementhandleragentstoreplanneroutput.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>::Destroy(MovementAgent const *) const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MovementHandlerAgentStorePlannerOutput::StateData(); }
#pragma inline_depth()
