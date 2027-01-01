// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFlyLand.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"
#include "shared/sharedenums.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSPathingStreamRead::Read<unsigned short>(unsigned short &);
template bool BSPathingStreamRead::ReadEnum<LANDING_TYPE>(LANDING_TYPE &);
template bool BSPathingStreamWrite::Write<unsigned short>(unsigned short const &);
template bool BSPathingStreamWrite::WriteEnum<LANDING_TYPE>(LANDING_TYPE);
template AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyLand, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::BSTDerivedCreator();
template AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyLand, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::~BSTDerivedCreator();
template BSPathingRequest * BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template struct Emit<bool (*)(BSPathingStreamRead &, unsigned short &), &BSPathingStream::Trait<unsigned short>::Read>;
template struct Emit<bool (*)(BSPathingStreamWrite &, unsigned short), &BSPathingStream::Trait<unsigned short>::Write>;
