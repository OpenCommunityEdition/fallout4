// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedurePatrol.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedurePatrol;
class __declspec(dllexport) NiPoint3;
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) BGSIdleCollection;
class __declspec(dllexport) TESPackage;
class __declspec(dllexport) PatrolRefData;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) BSPathingLocation;
#ifdef BETAVERSION
class __declspec(dllexport) BGSProcedureTreeDebugInfoContext;
#endif

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/ai/bgspackagedata.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsprocedurepatrol.h"
#include "shared/ai/bgsprocedurepatrol.local.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/ipackagedata.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/bgsidlecollection.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/pathfinding/pathing/pathingrequest.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!=<PathingRequest, ::BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<PathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BGSPackageDataFloat const * BSBetaDyncast<BGSPackageDataFloat const *, IPackageData const *>(IPackageData const *);
template void BSTArray<BSPathingLocation, BSScrapArrayAllocator>::ConstructItems<BSPathingLocation const &>(unsigned int, unsigned int, BSPathingLocation const &);
template BSContainer::ForEachResult BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>::ForEach<BuildPathingLocationArrayFromRefs>(BuildPathingLocationArrayFromRefs &);
template BSPathingLocation && std::move<BSPathingLocation &>(BSPathingLocation &);
template AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrol, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::BGSProcedureTyped();
template BSScrapArray<BSPathingLocation>::BSScrapArray(unsigned int);
template BSTArray<BSPathingLocation, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTDerivedCreator<BGSProcedurePatrol, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePatrol, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::~BGSProcedureTyped();
template BSTArray<BSPathingLocation, BSScrapArrayAllocator>::~BSTArray();
template BSTDerivedCreator<BGSProcedurePatrol, IProcedure>::~BSTDerivedCreator();
template BSPathingLocation & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Add(BSPathingLocation &&);
template unsigned int BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Add(BSPathingLocation const &);
template unsigned int BSTArray<BSPathingLocation, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSPathingLocation, BSScrapArrayAllocator>::Clear(bool);
template IProcedure * BSTDerivedCreator<BGSProcedurePatrol, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedurePatrol, IProcedure>::Destroy(IProcedure const *) const;
template void BSTArray<BSPathingLocation, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::GetParamRequired(unsigned int) const;
template struct Emit<PathingRequest * (*)(const BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template bool BSTArray<BSPathingLocation, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template char const * BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QExpectedParamName(unsigned int) const;
template IPackageDataTypeCheck const & BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QExpectedParamType(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QExpectedParamTypeName(unsigned int) const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QType() const;
template BSFixedString const & BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState>::QType() const;
template BSFixedString const & BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QTypeS();
