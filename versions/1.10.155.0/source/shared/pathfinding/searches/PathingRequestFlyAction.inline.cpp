// The inline functions and templates of headers that the original's compiler wrote out for PathingRequestFlyAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestFlyAction;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template AutoRegisterCreator<PathingRequestFlyAction, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyAction, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::BSTDerivedCreator();
template AutoRegisterCreator<PathingRequestFlyAction, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyAction, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::~BSTDerivedCreator();
template BSPathingRequest * BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template struct Emit<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > & (PathingRequestFlyAction::*)() const, &PathingRequestFlyAction::QTarget>;
