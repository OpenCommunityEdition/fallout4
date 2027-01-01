// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageSetStaticPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagesetstaticpath.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterPathing<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>::Destroy(MovementMessage const *) const;
