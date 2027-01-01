// The inline functions and templates of headers that the original's compiler wrote out for NavMeshSearchFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingRequest;
class __declspec(dllexport) PathingRequestFlee;
class __declspec(dllexport) BSPathingSearchParameters;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsearchparameters.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"
#ifdef BETAVERSION
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#endif

template BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequestFlee, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSFastNavmeshTriLocation & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetLast();
template unsigned __int64 AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QKey() const;
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::QStartNode();

#ifdef BETAVERSION
// template void BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshSearchDebugData const &>(unsigned int, unsigned int, BSNavmeshSearchDebugData const &);
#ifndef BETAVERSION
template unsigned int BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::Add(BSNavmeshSearchDebugData const &);
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::AddUninitialized();
#endif
#ifndef BETAVERSION
template void BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::Clear(bool);
#endif
#ifndef BETAVERSION
template void BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
#endif
