// The inline functions and templates of headers that the original's compiler wrote out for MovementMessageNewPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) MovementMessageNewPath;

#include "bscore/bscoremath.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bspathfinding/movementmessagenewpath.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathing<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing(unsigned int);
template AutoRegisterPathing<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing(unsigned int);
template AutoRegisterPathing<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::AutoRegisterPathing(unsigned int);
template BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>::BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>::BSTDerivedCreator();
template AutoRegisterCreator<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessageNewPath, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
template AutoRegisterPathing<MovementMessageNewPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
template AutoRegisterPathing<MovementMessagePathComplete, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
template AutoRegisterPathing<MovementMessagePathFailed, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
template BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::~BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>::~BSTDerivedCreator();
template BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>::~BSTDerivedCreator();
template MovementMessage * BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Create() const;
template void BSTDerivedCreator<MovementMessageNewPath, MovementMessage>::Destroy(MovementMessage const *) const;
template void BSTDerivedCreator<MovementMessagePathComplete, MovementMessage>::Destroy(MovementMessage const *) const;
template void BSTDerivedCreator<MovementMessagePathFailed, MovementMessage>::Destroy(MovementMessage const *) const;
