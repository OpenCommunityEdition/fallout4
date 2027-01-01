// The inline functions and templates of headers that the original's compiler wrote out for MovementHandlerAgentDirectControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiPoint3;

#include <new>
#include "bscore/bscoremath.h"
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/movement/movementhandleragentdirectcontrol.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::BSTDerivedCreator();
template AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
template AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>::~AutoRegisterMovementAgentCreator();
template BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::~BSTDerivedCreator();
template MovementAgent * BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::Create() const;
template void BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::Destroy(MovementAgent const *) const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) MovementHandlerAgentDirectControl::StateData(); }
#pragma inline_depth()
