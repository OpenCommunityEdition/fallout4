// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestStopMoving.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequeststopmoving.h"

template AutoRegisterCreator<PathingRequestStopMoving, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestStopMoving, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>::BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestStopMoving, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestStopMoving, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestStopMoving, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestStopMoving, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>::~BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>();
template void BSTDerivedCreator<PathingRequestStopMoving, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
