// The inline functions and templates of headers that the original's compiler wrote out for CombatPathingRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSNavmeshTriLocation;
class __declspec(dllexport) CombatPathingLocationGoal;
class __declspec(dllexport) CombatPathingLocationWeightedGoal;
namespace CombatMathUtilities { class __declspec(dllexport) ShapeCollection; }
class __declspec(dllexport) CombatPathingRequestStandard;
class __declspec(dllexport) CombatPathingDebugData;
class __declspec(dllexport) CombatPathingRequestAdapter;
class __declspec(dllexport) CombatPathingRequestMultiGoal;
class __declspec(dllexport) CombatPathingSearchArea;
class __declspec(dllexport) PathingStreamLoadGame;
class __declspec(dllexport) PathingStreamSaveGame;
class __declspec(dllexport) CombatPathBuilder;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) CombatPathingSearchPolicyStandard;
class __declspec(dllexport) CombatPathingGoalPolicyLocation;
#ifdef BETAVERSION
struct __declspec(dllexport) BSNavmeshTriHandle;
#endif

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatmathutilities.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpathbuilder.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/ai/combat/combatpathingrequest.local.h"
#include "game/ai/combat/combattunnelpath.h"
#include "game/ai/movement/pathingstreamsaveloadgame.h"
#include "game/ai/movement/staticavoidnodemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bscore/bstsmallarray.h"
#include "game/ai/aitimer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestMultiGoal, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestMultiGoal, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestStandard, ::BSTSmartPointerIntrusiveRefCount> &&);
template BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CombatPathingRequestStandard, ::BSTSmartPointerIntrusiveRefCount> const &);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>(CombatMathUtilities::GenericShape const &, unsigned short);
template void CombatMathUtilities::ShapeCollection::AddShape<CombatMathUtilities::GenericShape>(CombatMathUtilities::GenericShape const &, unsigned short, CombatFlagsT<char>);
template void ClearArray<CombatPathingDebugData::PathData, BSTArrayHeapAllocator>(BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::ConstructItems<CombatPathingLocationWeightedGoal const &>(unsigned int, unsigned int, CombatPathingLocationWeightedGoal const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestMultiGoal, CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>(CombatPathingRequestMultiGoal *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestMultiGoal, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestMultiGoal *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestStandard>(CombatPathingRequestStandard *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilder * CombatPathBuilderUtilities::CreateBuilder<CombatPathingRequestStandard, CombatPathingGoalPolicyStandard, CombatPathingSearchPolicyStandard>(CombatPathingRequestStandard *, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int Find<BSFastNavmeshTriLocation, ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode>, BSTArrayHeapAllocator, CombatNavmeshSearchNode>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> const &, CombatNavmeshSearchNode const &, unsigned int, ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode> const &);
template unsigned int Find<BSFastNavmeshTriLocation, BSTArrayHeapAllocator, CombatNavmeshSearchNode>(BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> const &, CombatNavmeshSearchNode const &);
template BSContainer::ForEachResult BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<CombatPathingDebugData::PathData>>(BSContainer::ArrayElementDeleter<CombatPathingDebugData::PathData> &);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestStandard const>(CombatPathingRequestStandard const *);
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingGoalPolicyMultiGoal>();
template CombatPathingGoalPolicyMultiGoal * CombatNavmeshSearch::GetGoalPolicy<CombatPathingGoalPolicyMultiGoal>();
template bool BSPathingStreamRead::Read<BSNavmeshTriLocation>(BSNavmeshTriLocation &);
template bool BSPathingStreamWrite::Write<BSNavmeshTriLocation>(BSNavmeshTriLocation const &);
template BSContainer::ArrayElementDeleter<CombatPathingDebugData::PathData>::ArrayElementDeleter();
template AutoRegisterCombatObject<CombatPathingDebugData>::AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathingSearchArea>::AutoRegisterCombatObject();
template AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestMultiGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestMultiGoal, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestStandard, BSPathingRequest, 64>::AutoRegisterSmartPtrDerivedPathingType(unsigned int);
template BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<CombatPathingDebugData::PathData *>::BSTArrayConstIterator(CombatPathingDebugData::PathData *const *);
template BSTArrayConstIterator<CombatPathingLocationWeightedGoal>::BSTArrayConstIterator(CombatPathingLocationWeightedGoal const *);
template BSTArrayIterator<CombatPathingDebugData::PathData *>::BSTArrayIterator(CombatPathingDebugData::PathData **);
template BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>::BSTDerivedCreator();
template BSTSmartPointer<CombatPathingRequestMultiGoal, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestMultiGoal *);
template BSTSmartPointer<CombatPathingRequestStandard, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CombatPathingRequestStandard *);
template BSTTuple<unsigned char, unsigned char>::BSTTuple();
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::BSTTuple();
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::BSTTuple();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchTunnel(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CombatPathBuilderT(BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &, BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> const &);
template AutoRegisterCombatObject<CombatPathingDebugData>::~AutoRegisterCombatObject();
template AutoRegisterCombatObject<CombatPathingSearchArea>::~AutoRegisterCombatObject();
template AutoRegisterCreator<CombatPathingDebugData, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestAdapter, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestMultiGoal, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingRequestStandard, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterCreator<CombatPathingSearchArea, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterFactory<BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
template AutoRegisterPathBuilderFactory<CombatPathingRequestMultiGoal, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterPathBuilderFactory<CombatPathingRequestStandard, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestAdapter, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestMultiGoal, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestStandard, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
template BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<CombatPathingDebugData::PathData *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<CombatPathingLocationWeightedGoal>::~BSTArrayConstIterator();
template BSTArrayIterator<CombatPathingDebugData::PathData *>::~BSTArrayIterator();
template BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::~BSTDerivedCreator();
template BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>::~BSTDerivedCreator();
template BSTSmartPointer<CombatPathingRequestMultiGoal, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<CombatPathingRequestStandard, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::~CombatNavmeshSearchT();
template CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchT();
template CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::~CombatNavmeshSearchTunnel();
template CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::~CombatPathBuilderT();
template bool BSTArrayConstIterator<CombatPathingDebugData::PathData *>::operator!=(BSTArrayConstIterator<CombatPathingDebugData::PathData *> const &) const;
template bool BSTArrayConstIterator<CombatPathingLocationWeightedGoal>::operator!=(BSTArrayConstIterator<CombatPathingLocationWeightedGoal> const &) const;
template CombatPathingDebugData::PathData *& BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatPathingDebugData::PathData *const & BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> & BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> & BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSFastNavmeshTriLocation const & BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSNavmeshEdgeHandle & BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSNavmeshTriLocation & BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template CombatPathingLocationWeightedGoal const & BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPathingStart const & BSTArrayConstIterator<BSPathingStart>::operator*() const;
template CombatPathingLocationWeightedGoal const & BSTArrayConstIterator<CombatPathingLocationWeightedGoal>::operator*() const;
template CombatPathingDebugData::PathData *& BSTArrayIterator<CombatPathingDebugData::PathData *>::operator*() const;
template CombatPathingSearchArea & NiPointer<CombatPathingSearchArea>::operator*() const;
template BSTArrayConstIterator<BSPathingStart> & BSTArrayConstIterator<BSPathingStart>::operator++();
template BSTArrayConstIterator<CombatPathingLocationWeightedGoal> & BSTArrayConstIterator<CombatPathingLocationWeightedGoal>::operator++();
template BSTArrayIterator<CombatPathingDebugData::PathData *> & BSTArrayIterator<CombatPathingDebugData::PathData *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<CombatPathingDebugData::PathData>::operator()(CombatPathingDebugData::PathData *);
template bool ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode>::operator()(BSFastNavmeshTriLocation const &, CombatNavmeshSearchNode const &) const;
template CombatPathingRequestMultiGoal * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestMultiGoal>::Acquire(CombatPathingRequestMultiGoal *);
template CombatPathingRequestStandard * BSTSmartPointerIntrusiveRefCount<CombatPathingRequestStandard>::Acquire(CombatPathingRequestStandard *);
template unsigned int BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::Add(CombatPathingLocationWeightedGoal const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::AddNode(CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &, AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> *, float);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::AddStartNodes(BSScrapArray<BSFastNavmeshTriLocation> const &);
template void BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathingStart, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::Create() const;
template CombatObjectBase * BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>::Create() const;
template CombatNavmeshSearch * CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CreateNavmeshSearch();
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CreateNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *, CombatNavmeshSearchNode const &, BSFastNavmeshEdgeHandle const &);
template void BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTDerivedCreator<CombatPathingRequestMultiGoal, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template void BSTDerivedCreator<CombatPathingSearchArea, CombatObjectBase>::Destroy(CombatObjectBase const *) const;
template void BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathingStart, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::FinishSearch();
template void CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::FinishSearch();
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetGoalPolicy(unsigned int);
template CombatPathingGoalPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::GetGoalPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::GetSearchPolicy(unsigned int);
template CombatPathingSearchPolicy * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::GetSearchPolicy(unsigned int);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::IsGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> const *);
template unsigned int BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::QAllocSize() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QCurrentNode() const;
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> & CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::QCurrentNode() const;
template CombatPathingGoalPolicyMultiGoal & CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QGoalPolicy();
template CombatPathingGoalPolicyMultiGoal & CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::QGoalPolicy();
template CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> & CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::QSearchPolicy();
template CombatPathingSearchPolicyStandard & CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::QSearchPolicy();
template struct Emit<bool (*)(BSPathingStreamRead &, BSNavmeshTriLocation &), &BSPathingStream::Trait<BSNavmeshTriLocation>::Read>;
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestMultiGoal>::Release(CombatPathingRequestMultiGoal *);
template void BSTSmartPointerIntrusiveRefCount<CombatPathingRequestStandard>::Release(CombatPathingRequestStandard *);
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::Search();
template CombatNavmeshSearch::STATE CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::Search();
template bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::StartSearch();
template bool CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::StartSearch();
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSNavmeshTriLocation &), &BSPathingStream::Trait<BSNavmeshTriLocation>::Write>;
template BSTArrayIterator<CombatPathingDebugData::PathData *> BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<CombatPathingLocationWeightedGoal> BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<CombatPathingDebugData::PathData *> BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSPathingStart> BSTArray<BSPathingStart, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<CombatPathingLocationWeightedGoal> BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatPathingDebugData>>, BSTArrayHeapAllocator>::Add<float, NiPointer<CombatPathingDebugData>>(float, NiPointer<CombatPathingDebugData>);
template unsigned int BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::Add<CombatNavmeshSearchNode, BSNavmeshTriLocation>(CombatNavmeshSearchNode, BSNavmeshTriLocation);
template bool BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>::AppendTo<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>(BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>> &) const;
template void BSTArray<NiPointer<CombatPathingDebugData>, BSScrapArrayAllocator>::ConstructItems<NiPointer<CombatPathingDebugData> const &>(unsigned int, unsigned int, NiPointer<CombatPathingDebugData> const &);
template void BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatPathingDebugData>>, BSTArrayHeapAllocator>::ConstructItems<float, NiPointer<CombatPathingDebugData>>(unsigned int, unsigned int, float, NiPointer<CombatPathingDebugData>);
template void BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::ConstructItems<CombatNavmeshSearchNode, BSNavmeshTriLocation>(unsigned int, unsigned int, CombatNavmeshSearchNode, BSNavmeshTriLocation);
template bool BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>::CopyTo<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator>(BSTArray<CombatPathingLocationWeightedGoal, BSTArrayHeapAllocator> &) const;
template unsigned int CombatPathBuilderUtilities::GetBuilderType<CombatPathingRequestMultiGoal const>(CombatPathingRequestMultiGoal const *);
template CombatPathingDebugData::PathData *&& std::move<CombatPathingDebugData::PathData *&>(CombatPathingDebugData::PathData *&);
template BSTTuple<unsigned char, unsigned char> && std::move<BSTTuple<unsigned char, unsigned char> &>(BSTTuple<unsigned char, unsigned char> &);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> && std::move<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &>(BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> && std::move<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &>(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &);
template BSNavmeshEdgeHandle && std::move<BSNavmeshEdgeHandle &>(BSNavmeshEdgeHandle &);
template BSNavmeshTriLocation && std::move<BSNavmeshTriLocation &>(BSNavmeshTriLocation &);
template BSScrapArray<NiPointer<CombatPathingDebugData>>::BSScrapArray();
template BSTArray<NiPointer<CombatPathingDebugData>, BSScrapArrayAllocator>::BSTArray();
template BSTTuple<unsigned char, unsigned char>::BSTTuple(unsigned char const &, unsigned char const &);
template BSTTuple<unsigned char, unsigned char>::BSTTuple(BSTTuple<unsigned char, unsigned char> const &);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::BSTTuple(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> const &, BSTTuple<unsigned char, unsigned char> const &);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::BSTTuple(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> const &);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::BSTTuple(BSNavmeshTriLocation const &, BSNavmeshTriLocation const &);
template BSTTuple<AITimeStamp, NiPointer<CombatPathingDebugData>>::BSTTuple(AITimeStamp const &, NiPointer<CombatPathingDebugData> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::CombatNavmeshSearchT(CombatPathBuilder *, BSTSmartPointer<CombatPathingRequest, ::BSTSmartPointerIntrusiveRefCount> const &);
template NiPointer<CombatPathingDebugData>::NiPointer(NiPointer<CombatPathingDebugData> const &);
template BSScrapArray<NiPointer<CombatPathingDebugData>>::~BSScrapArray();
template BSTArray<NiPointer<CombatPathingDebugData>, BSScrapArrayAllocator>::~BSTArray();
template BSTTuple<unsigned char, unsigned char> & BSTTuple<unsigned char, unsigned char>::operator=(BSTTuple<unsigned char, unsigned char> &&);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> & BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::operator=(BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &&);
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> & BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::operator=(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &&);
template BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> const & BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> const & BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::Add(CombatPathingDebugData::PathData *&&);
template unsigned int BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::Add(BSNavmeshEdgeHandle &&);
template unsigned int BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::Add(BSNavmeshTriLocation &&);
template unsigned int BSTArray<NiPointer<CombatPathingDebugData>, BSScrapArrayAllocator>::Add(NiPointer<CombatPathingDebugData> const &);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> * CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::AddGoalNode(AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> &, NiPoint3 const &, unsigned short);
template unsigned int BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTTuple<AITimeStamp, NiPointer<CombatPathingDebugData>>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<CombatPathingDebugData>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<NiPointer<CombatPathingDebugData>, BSScrapArrayAllocator>::Clear(bool);
template CombatObjectBase * BSTDerivedCreator<CombatPathingDebugData, CombatObjectBase>::Create() const;
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestAdapter, BSPathingRequest>::Create() const;
template BSPathingRequest * BSTDerivedCreator<CombatPathingRequestStandard, BSPathingRequest>::Create() const;
template void BSTArray<NiPointer<CombatPathingDebugData>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template CombatPathingDebugData::PathData *& BSTArray<CombatPathingDebugData::PathData *, BSTArrayHeapAllocator>::GetLast();
template CombatNavmeshSearch::STATE CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::Search();
template void BSTTuple<unsigned char, unsigned char>::Set(BSTTuple<unsigned char, unsigned char> &&);
template void BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>>::Set(BSTTuple<BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>, BSTTuple<unsigned char, unsigned char>> &&);
template void BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation>::Set(BSTTuple<BSNavmeshTriLocation, BSNavmeshTriLocation> &&);
template bool BSTArray<BSNavmeshEdgeHandle, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshTriLocation, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
#endif
