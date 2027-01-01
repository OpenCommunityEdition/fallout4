// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureFlightGrab.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureFlightGrab;
class __declspec(dllexport) BGSVisitProceduresInitActorLocation;
class __declspec(dllexport) PathingRequestFlyAction;
class __declspec(dllexport) PathingRequestFly;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureflightgrab.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyaction.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFly>(BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyAction>(BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFly *);
template BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyAction *);
template AutoRegisterCreator<BGSProcedureFlightGrab, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFly * BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyAction * BSTSmartPointer<PathingRequestFlyAction, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFly * BSTSmartPointerIntrusiveRefCount<PathingRequestFly>::Acquire(PathingRequestFly *);
template PathingRequestFlyAction * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyAction>::Acquire(PathingRequestFlyAction *);
template IProcedure * BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureFlightGrab, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::GetParamRequired(unsigned int) const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureFlightGrabExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>::QTypeS();
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFly>::Release(PathingRequestFly *);
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyAction>::Release(PathingRequestFlyAction *);
