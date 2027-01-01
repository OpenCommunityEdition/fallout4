// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureEscort.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureCleanUpContext;
class __declspec(dllexport) BGSProcedureEscort;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingActorAttributes;

#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedureescort.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/pathfinding/pathing/pathingrequest.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BGSPackageDataFloat const * BSBetaDyncast<BGSPackageDataFloat const *, IPackageData *>(IPackageData *);
template AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureEscort, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureEscort, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(PathingRequest *);
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==(PathingRequest const *) const;
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=(PathingRequest const *) const;
template PathingRequest * BSTSmartPointerIntrusiveRefCount<PathingRequest>::Acquire(PathingRequest *);
template IProcedure * BSTDerivedCreator<BGSProcedureEscort, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureEscort, IProcedure>::Destroy(IProcedure const *) const;
template PathingRequest * BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template BSFixedString const & BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>::QType() const;
template void BSTSmartPointerIntrusiveRefCount<PathingRequest>::Release(PathingRequest *);

#ifdef BETAVERSION
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingRequest const *) const;
#endif
