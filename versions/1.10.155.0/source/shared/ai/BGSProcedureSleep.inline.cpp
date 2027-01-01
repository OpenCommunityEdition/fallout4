// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureSleep.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureSit;
class __declspec(dllexport) BGSProcedureSleep;
class __declspec(dllexport) PathingRequestFlyLand;

#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bspathfinding/bspathingrequest.h"
#include "bsresource/bsresourceentrydb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsproceduresleep.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/pathfinding/searches/pathingrequestflyland.h"

template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=<PathingRequestFlyLand>(BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureSit, IProcedure>::BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureSleep, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestFlyLand *);
template AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureSit, IProcedure>::~BSTDerivedCreator();
template BSTDerivedCreator<BGSProcedureSleep, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template PathingRequestFlyLand * BSTSmartPointer<PathingRequestFlyLand, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template PathingRequestFlyLand * BSTSmartPointerIntrusiveRefCount<PathingRequestFlyLand>::Acquire(PathingRequestFlyLand *);
template IProcedure * BSTDerivedCreator<BGSProcedureSit, IProcedure>::Create() const;
template IProcedure * BSTDerivedCreator<BGSProcedureSleep, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureSit, IProcedure>::Destroy(IProcedure const *) const;
template void BSTDerivedCreator<BGSProcedureSleep, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::QType() const;
template void BSTSmartPointerIntrusiveRefCount<PathingRequestFlyLand>::Release(PathingRequestFlyLand *);
