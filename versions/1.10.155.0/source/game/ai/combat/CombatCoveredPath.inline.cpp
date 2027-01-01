// The inline functions and templates of headers that the original's compiler wrote out for CombatCoveredPath.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CombatCoveredPathParameters;
class __declspec(dllexport) CombatPathingGoalPolicyFindCover;
class __declspec(dllexport) CombatPathingSearchArea;
namespace CombatMathUtilities { class __declspec(dllexport) Cone; }
namespace CombatMathUtilities { class __declspec(dllexport) Cylinder; }
namespace CombatMathUtilities { class __declspec(dllexport) GenericShape; }
namespace CombatMathUtilities { class __declspec(dllexport) Point; }
class __declspec(dllexport) CombatCoverSearch;
class __declspec(dllexport) BSPathingSolution;
class __declspec(dllexport) AITimer;
namespace CombatMathUtilities { class __declspec(dllexport) ShapeCollection; }
class __declspec(dllexport) CombatCoveredPathDebugData;
class __declspec(dllexport) CombatPathDestinationNone;
class __declspec(dllexport) CombatPathRequestCovered;
class __declspec(dllexport) CombatPathingGoalPolicyLocation;
class __declspec(dllexport) CombatPathingRequestCovered;
class __declspec(dllexport) CombatPathingSearchPolicyStandard;
class __declspec(dllexport) CombatPathDestination;
class __declspec(dllexport) CombatPath;
class __declspec(dllexport) CombatCoverLocation;
class __declspec(dllexport) CombatCoverEdge;
class __declspec(dllexport) CombatCoverSearchData;
class __declspec(dllexport) CombatSuppressiveFireRequest;
class __declspec(dllexport) CombatSuppressiveFireBehavior;
class __declspec(dllexport) Actor;
namespace CombatMathUtilities { class __declspec(dllexport) Shape; }
class __declspec(dllexport) CombatPathingRequest;
#ifdef BETAVERSION
class __declspec(dllexport) CombatCoverSearchDebugData;
class __declspec(dllexport) ActorState;
class __declspec(dllexport) CombatPathingDebugData;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshraycast.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatcoveredpath.local.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatdelegate.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatptr.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/ai/combat/combatsharedpath.inl"
#include "game/ai/combat/combatstate.h"
#include "game/ai/combat/combattacticalutilities.h"
#include "game/ai/combat/combattunnelpath.h"
#include "game/ai/combat/combatutilities.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actorstate.h"
#include "game/ai/combat/combatdebugmanager.h"
#include "shared/misc/handletypes.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestCovered, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestCovered, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatMathUtilities::GenericShape::GenericShape(CombatMathUtilities::ShapeT<CombatMathUtilities::Cone> const &);
template struct EmitConversion<CombatPtr, CombatCoveredPath *>;
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Add<CombatMathUtilities::Cone>(CombatMathUtilities::Cone);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Add<NiPoint3, float>(NiPoint3, float);
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Add<CombatMathUtilities::Sphere>(CombatMathUtilities::Sphere);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::Cone>(CombatMathUtilities::Cone const &);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::Sphere>(CombatMathUtilities::Sphere const &, unsigned short, CombatFlagsT<char>);
template float CombatUtilities::CalculateDistance<NiPoint3, NiPoint3>(NiPoint3 const &, NiPoint3 const &);
template void BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::ConstructItems<CombatNavmeshSearchNode const &>(unsigned int, unsigned int, CombatNavmeshSearchNode const &);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructItems<CombatMathUtilities::GenericShape const &>(unsigned int, unsigned int, CombatMathUtilities::GenericShape const &);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructItems<CombatMathUtilities::Cone>(unsigned int, unsigned int, CombatMathUtilities::Cone);
template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::ConstructItems<NiPoint3, float>(unsigned int, unsigned int, NiPoint3, float);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructItems<CombatMathUtilities::Sphere>(unsigned int, unsigned int, CombatMathUtilities::Sphere);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestCovered>(CombatPathingRequestCovered *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestCovered, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>(CombatPathingRequestCovered *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestCovered, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestCovered *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPath * CombatPathUtilities::CreateCombatPath<CombatPathRequestCovered, CombatPathDestinationNone>(Actor *, CombatPathRequestCovered const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPath * CombatPathUtilities::CreateCustomPath<CombatPathRequestCovered, CombatPathDestinationNone>(Actor *, CombatPathRequestCovered const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatDelegate<void (CombatSuppressiveFireRequest &)> CombatDelegateUtilities::CombatDelegateFactory1<CombatCoveredPath, void, CombatSuppressiveFireRequest &>::CreateDelegate<&CombatCoveredPath::ProcessEvent>(CombatCoveredPath *);
template void CombatDelegateUtilities::CombatDelegateFactory1<CombatCoveredPath, void, CombatSuppressiveFireRequest &>::EvaluateFunction<&CombatCoveredPath::ProcessEvent>(CombatPtr const &, CombatSuppressiveFireRequest &);
template CombatDelegateUtilities::CombatDelegateFactory1<CombatCoveredPath, void, CombatSuppressiveFireRequest &> CombatDelegateUtilities::GetDelegateFactory<CombatCoveredPath, void, CombatSuppressiveFireRequest &>(void (CombatCoveredPath::*)(CombatSuppressiveFireRequest &));
template CombatPathingGoalPolicyCovered * CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyCovered>();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCoverLocation>(BGSLoadGameBuffer *, NiPointer<CombatCoverLocation> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCoverSearch>(BGSLoadGameBuffer *, NiPointer<CombatCoverSearch> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCoverSearchDebugData>(BGSLoadGameBuffer *, NiPointer<CombatCoverSearchDebugData> &);
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCoverSearchResult>(BGSLoadGameBuffer *, NiPointer<CombatCoverSearchResult> &);
template void CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatSuppressiveFireBehavior>(BGSLoadGameBuffer *, NiPointer<CombatSuppressiveFireBehavior> &);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::PrependTo<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &) const;
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoveredPathDebugData>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatCoveredPathDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestCovered, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSScrapArray<BSTTuple<NiPoint3, float>>::BSScrapArray(unsigned int);
template BSScrapArray<CombatNavmeshSearchNode>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::BSTArrayAllocatorFunctor(BSTSmallArrayHeapAllocator<320> *);
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::BSTArrayConstIterator(BSFastNavmeshEdgeHandle const *);
template BSTArrayConstIterator<CombatNavmeshSearchNode>::BSTArrayConstIterator(CombatNavmeshSearchNode const *);
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest>::BSTDerivedCreator();
template BSTSmallArray<CombatMathUtilities::GenericShape, 2>::BSTSmallArray();
template BSTSmallArrayHeapAllocator<320>::BSTSmallArrayHeapAllocator();
template BSTSmartPointer<CombatPathingRequestCovered, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestCovered *);
template BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>::BSTTuple();
template BSTTuple<NiPoint3, float>::BSTTuple(NiPoint3 const &, float const &);
template CombatDelegate<void (CombatSuppressiveFireRequest &)>::CombatDelegate(void const *, void (*)(CombatPtr const &, CombatSuppressiveFireRequest &));
template CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathRequest<CombatPathingRequestCovered>::CombatPathRequest(CombatPathRequest<CombatPathingRequestCovered> const &);
template CombatPathRequest<CombatPathingRequestCovered>::CombatPathRequest();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestCovered const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestCovered const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CombatPathT(Actor *, CombatPathRequestCovered const &, CombatPathDestinationNone const &, CombatFlagsT<__int64>);
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::CombatPathingSearchPolicyTunnel();
template NiPointer<CombatCoverLocation>::NiPointer();
template NiPointer<CombatCoverSearch>::NiPointer(NiPointer<CombatCoverSearch> const &);
template NiPointer<CombatCoverSearch>::NiPointer(CombatCoverSearch *);
template NiPointer<CombatCoverSearch>::NiPointer();
template NiPointer<CombatCoverSearchDebugData>::NiPointer();
template NiPointer<CombatCoverSearchResult>::NiPointer();
template NiPointer<CombatSuppressiveFireBehavior>::NiPointer();
template CombatMathUtilities::ShapeT<CombatMathUtilities::Cone>::ShapeT();
template CombatMathUtilities::ShapeT<CombatMathUtilities::Point>::ShapeT();
template AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatCoveredPathDebugData>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatCoveredPathDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestCovered, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestCovered, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::~BSTArray();
template BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::~BSTArrayAllocatorFunctor();
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatNavmeshSearchNode>::~BSTArrayConstIterator();
template BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest>::~BSTDerivedCreator();
template BSTSmallArray<CombatMathUtilities::GenericShape, 2>::~BSTSmallArray();
template BSTSmartPointer<CombatPathingRequestCovered, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>::~BSTTuple();
template CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template CombatPathRequest<CombatPathingRequestCovered>::~CombatPathRequest();
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();
template CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::~CombatPathT();
template NiPointer<CombatCoverLocation>::~NiPointer();
template NiPointer<CombatCoverSearch>::~NiPointer();
template NiPointer<CombatCoverSearchDebugData>::~NiPointer();
template NiPointer<CombatCoverSearchResult>::~NiPointer();
template NiPointer<CombatSuppressiveFireBehavior>::~NiPointer();
template NiPointer<CombatCoverLocation> & NiPointer<CombatCoverLocation>::operator=(CombatCoverLocation *);
template NiPointer<CombatCoverSearch> & NiPointer<CombatCoverSearch>::operator=(NiPointer<CombatCoverSearch> const &);
template NiPointer<CombatCoverSearch> & NiPointer<CombatCoverSearch>::operator=(CombatCoverSearch *);
template NiPointer<CombatCoverSearchDebugData> & NiPointer<CombatCoverSearchDebugData>::operator=(CombatCoverSearchDebugData *);
template NiPointer<CombatCoverSearchResult> & NiPointer<CombatCoverSearchResult>::operator=(CombatCoverSearchResult *);
template NiPointer<CombatPathingSearchArea> & NiPointer<CombatPathingSearchArea>::operator=(CombatPathingSearchArea *);
template NiPointer<CombatSuppressiveFireBehavior> & NiPointer<CombatSuppressiveFireBehavior>::operator=(NiPointer<CombatSuppressiveFireBehavior> const &);
template NiPointer<CombatSuppressiveFireBehavior> & NiPointer<CombatSuppressiveFireBehavior>::operator=(CombatSuppressiveFireBehavior *);
template bool BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator!=(BSTArrayConstIterator<BSFastNavmeshEdgeHandle> const &) const;
template bool BSTArrayConstIterator<CombatNavmeshSearchNode>::operator!=(BSTArrayConstIterator<CombatNavmeshSearchNode> const &) const;
template bool NiPointer<CombatPath>::operator!=(CombatPath *) const;
template bool NiPointer<CombatSuppressiveFireBehavior>::operator!=(CombatSuppressiveFireBehavior *) const;
template BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>> & BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>> const & BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<NiPoint3, float> & BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSFastNavmeshEdgeHandle & BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatMathUtilities::GenericShape & BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::operator[](unsigned int);
template struct EmitConversion<NiPointer<CombatCoverLocation>, CombatCoverLocation *>;
template struct EmitConversion<NiPointer<CombatCoverSearch>, CombatCoverSearch *>;
template struct EmitConversion<NiPointer<CombatCoverSearchDebugData>, CombatCoverSearchDebugData *>;
template struct EmitConversion<NiPointer<CombatCoverSearchResult>, CombatCoverSearchResult *>;
template struct EmitConversion<NiPointer<CombatSuppressiveFireBehavior>, CombatSuppressiveFireBehavior *>;
template CombatAimController * NiPointer<CombatAimController>::operator->() const;
template CombatCoverLocation * NiPointer<CombatCoverLocation>::operator->() const;
template CombatCoverSearch * NiPointer<CombatCoverSearch>::operator->() const;
template CombatCoverSearchResult * NiPointer<CombatCoverSearchResult>::operator->() const;
template BSFastNavmeshEdgeHandle const & BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator*() const;
template CombatNavmeshSearchNode const & BSTArrayConstIterator<CombatNavmeshSearchNode>::operator*() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> & BSTArrayConstIterator<BSFastNavmeshEdgeHandle>::operator++();
template BSTArrayConstIterator<CombatNavmeshSearchNode> & BSTArrayConstIterator<CombatNavmeshSearchNode>::operator++();
template CombatPathingRequestCovered * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestCovered>::Acquire(CombatPathingRequestCovered *);
template CombatCoverLocation * NiPointer<CombatCoverLocation>::Acquire(CombatCoverLocation *);
template CombatCoverSearch * NiPointer<CombatCoverSearch>::Acquire(CombatCoverSearch *);
template CombatCoverSearchDebugData * NiPointer<CombatCoverSearchDebugData>::Acquire(CombatCoverSearchDebugData *);
template CombatCoverSearchResult * NiPointer<CombatCoverSearchResult>::Acquire(CombatCoverSearchResult *);
template CombatPathingSearchArea * NiPointer<CombatPathingSearchArea>::Acquire(CombatPathingSearchArea *);
template CombatSuppressiveFireBehavior * NiPointer<CombatSuppressiveFireBehavior>::Acquire(CombatSuppressiveFireBehavior *);
template unsigned int BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Add(BSPathingNode const &);
template unsigned int BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::Add(CombatNavmeshSearchNode const &);
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Add(CombatMathUtilities::GenericShape const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNode(BSFastNavmeshTriLocation const &, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::AddStartNode(BSFastNavmeshTriLocation const &, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::AddStartNode(BSFastNavmeshTriLocation const &, float);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template unsigned int BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::AddUninitialized();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Allocate(unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<320>::Allocate(unsigned int, unsigned int);
template bool CombatPathRequest<CombatPathingRequestCovered>::Build(CombatPath *);
template bool AutoRegisterPathBuilderFactory<CombatPathingRequestCovered, CombatPathingRequestBuilder>::BuildPath(BSTSmartPointer<BSPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount>) const;
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();
template bool CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::BuildPath();
template float CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::CalculateCost(CombatNavmeshSearchNode const &, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, float);
template void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::Clear(bool);
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CloneRequest();
template void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::ConstructDefaultItems(unsigned int, unsigned int);
template CombatNavmeshSearch * CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
template CombatNavmeshSearch * CombatPathBuilderT<CombatPathBuilderStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::CreateRequest();
template void BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Deallocate() const;
template void BSTSmallArrayHeapAllocator<320>::Deallocate();
template void BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatCoveredPathDebugData, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatCoverEdge, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatCoverEdgeSegment, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::DestructItems(unsigned int, unsigned int);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();
template void CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::FinishSearch();
template BSPathingLocation const & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetClassType();
template unsigned int CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetClassType();
template BSPathingLocation & BSTArray<BSPathingLocation, BSScrapArrayAllocator>::GetFirst();
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetObjectType() const;
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathDestination(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template void * CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathRequest(unsigned int);
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathType() const;
template BSPathingRequest * CombatPathRequest<CombatPathingRequestCovered>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;
template BSPathingRequest * CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetPathingRequest() const;
template CombatPathingRequestCovered * CombatPathRequest<CombatPathingRequestCovered>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;
template CombatPathingRequest * CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequest() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequestType() const;
template unsigned int CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::GetRequestType() const;
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template bool BSTArray<BSTTuple<NiPoint3, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template void CombatPathRequest<CombatPathingRequestCovered>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer *);
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::QAllocSize() const;
template unsigned int BSTSmallArrayHeapAllocator<320>::QAllocSize() const;
template void * BSTSmallArrayHeapAllocator<320>::QBuffer();
template struct Emit<const NiPointer<CombatCoverSearch> & (CombatPathingRequestCovered::*)() const, &CombatPathingRequestCovered::QCoverSearch>;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template CombatPathingGoalPolicyCovered & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyCovered & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::QGoalPolicy();
template CombatPathingGoalPolicyCovered & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatPathingGoalPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template struct Emit<BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> & (CombatNavmeshSearch::*)(), &CombatNavmeshSearch::QLinkArray>;
template struct Emit<BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> & (CombatNavmeshSearch::*)(), &CombatNavmeshSearch::QNodeArray>;
template struct Emit<const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & (CombatPathingRequestCovered::*)() const, &CombatPathingRequestCovered::QPath>;
template struct Emit<const NiPointer<CombatPathingSearchArea> & (CombatPathingRequest::*)() const, &CombatPathingRequest::QSearchArea>;
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyCovered & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template struct Emit<bool (CombatState::*)() const, &CombatState::QTargetUnknown>;
template bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::QTunneled() const;
template bool CombatPathRequest<CombatPathingRequestCovered>::Queue(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();
template bool CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::QueueRequest();
template bool BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<320>>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int) const;
template bool BSTSmallArrayHeapAllocator<320>::Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestCovered>::Release(CombatPathingRequestCovered *);
template void NiPointer<CombatCoverLocation>::Release(CombatCoverLocation *);
template void NiPointer<CombatCoverSearch>::Release(CombatCoverSearch *);
template void NiPointer<CombatCoverSearchDebugData>::Release(CombatCoverSearchDebugData *);
template void NiPointer<CombatCoverSearchResult>::Release(CombatCoverSearchResult *);
template void NiPointer<CombatPathingSearchArea>::Release(CombatPathingSearchArea *);
template void NiPointer<CombatSuppressiveFireBehavior>::Release(CombatSuppressiveFireBehavior *);
template void BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::RemoveLast();
template void CombatPathRequest<CombatPathingRequestCovered>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer *) const;
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::Search();
template bool BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::SetAllocSize(unsigned int);
template void CombatPathRequest<CombatPathingRequestCovered>::SetRequest(CombatPathingRequest *);
template bool BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::SetSize(unsigned int);
template void CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::Setup(CombatNavmeshSearch *);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::SetupDestination();
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SkipLoad(BGSLoadGameBuffer *);
template bool CombatPathRequest<CombatPathingRequestCovered>::Start(CombatPath *);
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();
template bool CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::StartRequest();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::StartSearch();
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::UpdateDestination();
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<CombatNavmeshSearchNode> BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<BSFastNavmeshEdgeHandle> BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<CombatNavmeshSearchNode> BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::end() const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::Add<unsigned int, CombatCoverSearchDebugData *>(unsigned int, CombatCoverSearchDebugData *);
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::Add<float, NiPointer<CombatCoveredPathDebugData>>(float, NiPointer<CombatCoveredPathDebugData>);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>(CombatMathUtilities::GenericShape const &);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>::AppendTo<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator> &) const;
template bool BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator>::AppendTo<CombatNavmeshSearchNode, BSScrapArrayAllocator>(BSTArray<CombatNavmeshSearchNode, BSScrapArrayAllocator> &) const;
template void BSTArray<NiPointer<CombatCoveredPathDebugData>, BSScrapArrayAllocator>::ConstructItems<NiPointer<CombatCoveredPathDebugData> const &>(unsigned int, unsigned int, NiPointer<CombatCoveredPathDebugData> const &);
template void BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::ConstructItems<unsigned int, CombatCoverSearchDebugData *>(unsigned int, unsigned int, unsigned int, CombatCoverSearchDebugData *);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::ConstructItems<float, NiPointer<CombatCoveredPathDebugData>>(unsigned int, unsigned int, float, NiPointer<CombatCoveredPathDebugData>);
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::CopyTo<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>(BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *&) const;
template void CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load<CombatCoveredPathDebugData>(BGSLoadGameBuffer *, NiPointer<CombatCoveredPathDebugData> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>::AsKeyStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template BSScrapArray<NiPointer<CombatCoveredPathDebugData>>::BSScrapArray();
template BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<CombatCoveredPathDebugData>, BSScrapArrayAllocator>::BSTArray();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>::BSTScatterTableDefaultKVStorage(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>::BSTTuple(unsigned int const &, NiPointer<CombatCoverSearchDebugData> const &);
template BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>::BSTTuple(AITimeStamp const &, NiPointer<CombatCoveredPathDebugData> const &);
template NiPointer<CombatCoverSearchDebugData>::NiPointer(NiPointer<CombatCoverSearchDebugData> const &);
template NiPointer<CombatCoverSearchDebugData>::NiPointer(CombatCoverSearchDebugData *);
template NiPointer<CombatCoveredPathDebugData>::NiPointer(NiPointer<CombatCoveredPathDebugData> const &);
template NiPointer<CombatCoveredPathDebugData>::NiPointer(CombatCoveredPathDebugData *);
template NiPointer<CombatCoveredPathDebugData>::NiPointer();
template HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>::~AsKeyStorage();
template BSScrapArray<NiPointer<CombatCoveredPathDebugData>>::~BSScrapArray();
template BSTArray<NiPointer<CombatCoveredPathDebugData>, BSScrapArrayAllocator>::~BSTArray();
template BSTScatterTableDefaultKVStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>::~BSTScatterTableDefaultKVStorage();
template BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>::~BSTTuple();
template NiPointer<CombatCoveredPathDebugData>::~NiPointer();
template NiPointer<CombatCoveredPathDebugData> & NiPointer<CombatCoveredPathDebugData>::operator=(CombatCoveredPathDebugData *);
template NiPointer<CombatPathingDebugData> & NiPointer<CombatPathingDebugData>::operator=(CombatPathingDebugData *);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template CombatCoverSearchDebugData::EdgeData const & BSTArray<CombatCoverSearchDebugData::EdgeData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<CombatCoveredPathDebugData>, CombatCoveredPathDebugData *>;
template CombatCoverSearchDebugData * NiPointer<CombatCoverSearchDebugData>::operator->() const;
template CombatCoveredPathDebugData * NiPointer<CombatCoveredPathDebugData>::operator->() const;
template CombatCoveredPathDebugData * NiPointer<CombatCoveredPathDebugData>::Acquire(CombatCoveredPathDebugData *);
template CombatPathingDebugData * NiPointer<CombatPathingDebugData>::Acquire(CombatPathingDebugData *);
template unsigned int BSTArray<NiPointer<CombatCoveredPathDebugData>, BSScrapArrayAllocator>::Add(NiPointer<CombatCoveredPathDebugData> const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyCovered>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template unsigned int BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatCoveredPathDebugData>, BSScrapArrayAllocator>::AddUninitialized();
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<CombatCoveredPathDebugData>, BSScrapArrayAllocator>::Clear(bool);
template CombatPathingRequestCovered * CombatPathRequest<CombatPathingRequestCovered>::CloneRequest();
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestCovered, BSPathingRequest>::Create() const;
template CombatPathingRequestCovered * CombatPathRequest<CombatPathingRequestCovered>::CreateRequest();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<CombatCoveredPathDebugData>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayDestinationDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatCoveredPath, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template void CombatPathT<CombatPath, CombatPathRequestCovered, CombatPathDestinationNone>::DisplayRequestDebugText(CombatDebugText const &) const;
template BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>> const & BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>>>::GetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *&) const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *&) const;
template BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>> const & BSTArray<BSTTuple<unsigned int, NiPointer<CombatCoverSearchDebugData>>, BSTArrayHeapAllocator>::GetLast() const;
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<CombatDebugDataMap<CombatCoveredPathDebugData> * (CombatDebugManager::*)(), &CombatDebugManager::QCoveredPathDebugMap>;
template struct Emit<const NiPointer<CombatCoverSearchDebugData> & (CombatCoverSearch::*)() const, &CombatCoverSearch::QDebugData>;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>::QKey() const;
template BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatSuppressiveFireBehavior::*)() const, &CombatSuppressiveFireBehavior::QRequester>;
template struct Emit<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > (CombatSuppressiveFireBehavior::*)() const, &CombatSuppressiveFireBehavior::QSuppressor>;
template BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const & HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>::QValue() const;
template BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const & BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void NiPointer<CombatCoveredPathDebugData>::Release(CombatCoveredPathDebugData *);
template void NiPointer<CombatPathingDebugData>::Release(CombatPathingDebugData *);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyCovered, CombatPathingSearchPolicyStandard>::Search();
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>::Search();
template bool BSTHashMapBase<BSTHashMapTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, BSTDefaultScatterTable<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>>>::SetAt(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> const &, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void HandleDetail::AsKeyStorage<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *>::SetValue(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
template void BSTScatterTableEntry<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatCoveredPathDebugData>>, BSTArrayHeapAllocator> *const &);
#endif
