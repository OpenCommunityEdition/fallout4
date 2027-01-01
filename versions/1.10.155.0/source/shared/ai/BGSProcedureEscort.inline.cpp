// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureEscort.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureCleanUpContext;
class __declspec(dllexport) BGSProcedureEscort;
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingRequest;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedureescort.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BGSPackageDataFloat const * BSBetaDyncast<BGSPackageDataFloat const *, IPackageData *>(IPackageData *);
template unsigned int Find<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, unsigned int, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &, ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>> const &);
template bool IsInArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>(BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &);
template AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureEscort, IProcedure>::BSTDerivedCreator();
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequest *);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::~BGSProcedureTyped();
template BSTDerivedCreator<BGSProcedureEscort, IProcedure>::~BSTDerivedCreator();
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator=(PathingRequest *);
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==(PathingRequest const *) const;
template bool BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=(PathingRequest const *) const;
template PathingRequest * BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template bool ArrayEqualFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>>::operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> const &) const;
template PathingRequest * BSTSmartPointerIntrusiveRefCount<PathingRequest>::Acquire(PathingRequest *);
template unsigned int BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> &&);
template IProcedure * BSTDerivedCreator<BGSProcedureEscort, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureEscort, IProcedure>::Destroy(IProcedure const *) const;
template bool BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::GetParamRequired(unsigned int) const;
template PathingRequest * BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QTypeS();
template void BSTSmartPointerIntrusiveRefCount<PathingRequest>::Release(PathingRequest *);

#ifdef BETAVERSION
template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSPathingRequest const *) const;
#endif
