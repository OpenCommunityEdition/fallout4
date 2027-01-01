// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageNewPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int const &);
template AutoRegisterPathing<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template AutoRegisterPathing<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template AutoRegisterPathing<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>(unsigned int);
template BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>::BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template AutoRegisterPathing<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>();
template BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::~BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>::~BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>::~BSTDerivedCreator();
template void BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Destroy(MovementMessage const *) const;
template void BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>::Destroy(MovementMessage const *) const;
template void BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>::Destroy(MovementMessage const *) const;
