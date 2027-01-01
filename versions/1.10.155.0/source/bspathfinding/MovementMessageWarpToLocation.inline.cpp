// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageWarpToLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagewarptolocation.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterPathing<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessageWarpToLocation, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>::Destroy(MovementMessage const *) const;

#ifdef BETAVERSION
template MovementMessage * BSTDerivedCreator<MovementMessageWarpToLocation, MovementMessage>::Create() const;
#endif
