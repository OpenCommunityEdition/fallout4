// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageAnimationGraphControl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageanimationgraphcontrol.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathing<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing(unsigned int);
template BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
template AutoRegisterPathing<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
template BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::Destroy(MovementMessage const *) const;
