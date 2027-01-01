// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

template AutoRegisterCreator<PathingRequestFlee, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlee, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>::BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestFlee, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestFlee, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlee, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlee, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>::~BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>();
template void BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
