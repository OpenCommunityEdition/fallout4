// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFlyLand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/sharedenums.h"

template bool BSPathingStreamRead::Read<unsigned short>(unsigned short &);
template bool BSPathingStreamRead::ReadEnum<LANDING_TYPE>(LANDING_TYPE &);
template bool BSPathingStreamWrite::Write<unsigned short>(unsigned short const &);
template bool BSPathingStreamWrite::WriteEnum<LANDING_TYPE>(LANDING_TYPE);
template AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyLand, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>();
template AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyLand, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyLand, BSPathingRequest, 64>();
template BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::~BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>();
template BSPathingRequest * BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
