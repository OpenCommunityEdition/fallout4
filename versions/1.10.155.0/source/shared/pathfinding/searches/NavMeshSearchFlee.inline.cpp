// The inline functions and templates of headers that the original's compiler wrote out for NavMeshSearchFlee.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) PathingRequestFlee;
class __declspec(dllexport) BSPathingSearchParameters;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bspathfinding/astarnode.h"
#include "bspathfinding/astarsearch.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bspathingsearchparameters.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/pathfinding/searches/pathingrequestflee.h"

template BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>();
template BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> const &);
template BSFastNavmeshTriLocation & BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>::GetLast();
template unsigned __int64 AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>::QKey() const;
template AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> * AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3>::QStartNode();
