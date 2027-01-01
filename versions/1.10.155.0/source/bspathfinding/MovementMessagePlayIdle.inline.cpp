// The inline functions and templates of headers that the original's compiler wrote out for MovementMessagePlayIdle.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageplayidle.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathing<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing(unsigned int);
template BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
template AutoRegisterPathing<MovementMessagePlayIdle, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
template BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementMessagePlayIdle, MovementMessage>::Destroy(MovementMessage const *) const;
