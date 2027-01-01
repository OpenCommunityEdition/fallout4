// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureOrbit.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureOrbit;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingrequest.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedureorbit.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/pathfinding/searches/pathingrequestfly.h"
#include "shared/pathfinding/searches/pathingrequestflyorbit.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyOrbit>(BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyOrbit *);
template AutoRegisterCreator<BGSProcedureOrbit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureOrbit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFlyOrbit * BSTSmartPointer<PathingRequestFlyOrbit, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFly & BSTSmartPointer<PathingRequestFly, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template PathingRequestFlyOrbit * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyOrbit>::Acquire(PathingRequestFlyOrbit *);
template IProcedure * BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureOrbit, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSTypedItem<BGSProcedureOrbitExecState, IProcedureTreeExecState>::QType() const;
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyOrbit>::Release(PathingRequestFlyOrbit *);
