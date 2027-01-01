// The inline functions and templates of headers that the original's compiler wrote out for PathBuilderLOS.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NavMeshSearchLOS;
class __declspec(dllexport) BSPathingSolution;

#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bstsmallarray.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathinglosmap.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/builders/pathbuilderlos.local.h"
#include "shared/pathfinding/searches/navmeshsearchlos.h"
#include "shared/pathfinding/searches/pathingrequestlos.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>::AutoRegisterPathBuilderFactory(unsigned int);
template BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(PathingRequestLOS *);
template AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>::~AutoRegisterPathBuilderFactory();
template BSFastNavmeshTriLocation & BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSVirtualPathingNode & BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::operator[](unsigned int);
template PathingRequestLOS & BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template void BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template struct Emit<const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * (NavMeshSearchLOS::*)() const, &NavMeshSearchLOS::GetClosestNode>;
template struct Emit<const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * (NavMeshSearchLOS::*)() const, &NavMeshSearchLOS::GetFirstIgnoredGoal>;
template struct Emit<const AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * (NavMeshSearchLOS::*)() const, &NavMeshSearchLOS::GetLastValidNode>;
template struct Emit<BSPathingLOSMap * (*)(const BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> &), &GetPtr>;
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);

#ifdef BETAVERSION
template bool BSTSmartPointer<PathingRequestLOS, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
#endif
