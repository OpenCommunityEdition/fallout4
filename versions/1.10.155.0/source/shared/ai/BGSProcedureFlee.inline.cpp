// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureFlee;
class __declspec(dllexport) BGSProcedureFleeExecState;
struct __declspec(dllexport) IMovementState;
class __declspec(dllexport) IMovementQueryPathFollowing;
class __declspec(dllexport) PathingRequestFlee;
class __declspec(dllexport) BSPathingLocation;

#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bstarrayptr.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/imovementquerypathfollowing.h"
#include "bspathfinding/imovementstate.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/bgsprocedureflee.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequest>(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlee>(BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>::BGSTypedItem();
template BSTDerivedCreator<BGSProcedureFlee, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlee *);
template NiPointer<BSPathingAvoidNodeArray>::NiPointer(BSPathingAvoidNodeArray *);
template AutoRegisterCreator<BGSProcedureFlee, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlee, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>::~BGSTypedItem();
template BSTDerivedCreator<BGSProcedureFlee, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFlee * BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlee * BSTSmartPointerIntrusiveRefCount<PathingRequestFlee>::Acquire(PathingRequestFlee *);
template BSPathingAvoidNodeArray * NiPointer<BSPathingAvoidNodeArray>::Acquire(BSPathingAvoidNodeArray *);
template IProcedure * BSTDerivedCreator<BGSProcedureFlee, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureFlee, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArrayRefCounted<BSPathingAvoidNode, BSTArrayHeapAllocator>::IncRefCount();
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (BGSProcedureFleeExecState::*)() const, &BGSProcedureFleeExecState::QRefFleeTo>;
template struct Emit<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > (BGSProcedureFleeExecState::*)() const, &BGSProcedureFleeExecState::QTeleportDoor>;
template BSFixedString const & BGSTypedItem<BGSProcedureFleeExecState, IProcedureTreeExecState>::QType() const;
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlee>::Release(PathingRequestFlee *);
