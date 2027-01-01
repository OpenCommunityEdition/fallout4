// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageJump.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagejump.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterPathing<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template BSTDerivedCreator<MovementMessageJump, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template BSTDerivedCreator<MovementMessageJump, MovementMessage>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementMessageJump, MovementMessage>::Destroy(MovementMessage const *) const;
