// The inline functions and templates of headers that the original's compiler wrote out for MovementPathManagerAgentLoadedAreaMonitor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/movementagent.h"
#include "bspathfinding/movementpathmanageragentloadedareamonitor.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterMovementAgentCreator<MovementPathManagerAgentLoadedAreaMonitor>::AutoRegisterMovementAgentCreator(BSFixedString const &, unsigned char);
template BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>::BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>();
template AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>();
template AutoRegisterMovementAgentCreator<MovementPathManagerAgentLoadedAreaMonitor>::~AutoRegisterMovementAgentCreator<MovementPathManagerAgentLoadedAreaMonitor>();
template BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>::~BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>();
template void BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>::Destroy(MovementAgent const *) const;
