// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestRotate.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestrotate.h"

template AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestRotate, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>::BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestRotate, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestRotate, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>::~BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>();
template void BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
