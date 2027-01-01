// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageSetStaticPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagesetstaticpath.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathing<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing(unsigned int);
template BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
template AutoRegisterPathing<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
template BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>::Destroy(MovementMessage const *) const;
