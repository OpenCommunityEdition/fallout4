// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFlightGrab.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureFlightGrab;
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;
class __declspec(dllexport) PathingRequestFlyAction;
class __declspec(dllexport) PathingRequestFly;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingrequest.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedureflightgrab.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFly>(BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyAction>(BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFly *);
template BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyAction *);
template AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFly * BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyAction * BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFly * BSTSmartPointerIntrusiveRefCount<PathingRequestFly>::Acquire(PathingRequestFly *);
template PathingRequestFlyAction * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyAction>::Acquire(PathingRequestFlyAction *);
template IProcedure * BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::QType() const;
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFly>::Release(PathingRequestFly *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyAction>::Release(PathingRequestFlyAction *);
