// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageActivateDoor.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessageactivatedoor.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<MovementMessageApproachingDoor, BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterPathing<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>::BSTDerivedCreator();
template BSTSmartPointer<MovementMessageApproachingDoor, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(MovementMessageApproachingDoor *);
template AutoRegisterCreator<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessageActivateDoor, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>::~BSTDerivedCreator();
template BSTSmartPointer<MovementMessageApproachingDoor, BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template MovementMessageApproachingDoor * BSTSmartPointerIntrusiveRefCount<MovementMessageApproachingDoor>::Acquire(MovementMessageApproachingDoor *);
template void BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>::Destroy(MovementMessage const *) const;
template void BSTSmartPointerIntrusiveRefCount<MovementMessageApproachingDoor>::Release(MovementMessageApproachingDoor *);
