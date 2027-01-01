// The inline functions and templates of headers that the original's compiler wrote out for NavMesh.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshcoveredge.h"
#include "bspathfinding/bsnavmeshtriangle.h"
#include "bspathfinding/bsnavmeshvertex.h"
#include "shared/pathfinding/navmesh/navmesh.h"
#ifdef BETAVERSION
#include "bspathfinding/bsnavmeshedgeextrainfo.h"
#endif

template void BSSwap<unsigned short>(unsigned short &, unsigned short &);
template void BSTArray<unsigned short, BSScrapArrayAllocator>::ConstructItems<unsigned short const &>(unsigned int, unsigned int, unsigned short const &);
template void BSTArray<unsigned short, BSTArrayHeapAllocator>::ConstructItems<unsigned short const &>(unsigned int, unsigned int, unsigned short const &);
template void BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshTriangle const &>(unsigned int, unsigned int, BSNavmeshTriangle const &);
template void BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshVertex const &>(unsigned int, unsigned int, BSNavmeshVertex const &);
template void BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshWaypoint const &>(unsigned int, unsigned int, BSNavmeshWaypoint const &);
template void BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::ConstructItems<BSNavmesh::DisabledLink const &>(unsigned int, unsigned int, BSNavmesh::DisabledLink const &);
template void BSTArray<NavMeshWarningData, BSTArrayHeapAllocator>::ConstructItems<NavMeshWarningData const &>(unsigned int, unsigned int, NavMeshWarningData const &);
template void BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::ConstructItems<BSNavmeshCoverEdge const &>(unsigned int, unsigned int, BSNavmeshCoverEdge const &);
template bool BSTArray<unsigned short, BSTArrayHeapAllocator>::CopyTo<unsigned short, BSTArrayHeapAllocator>(BSTArray<unsigned short, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>::CopyTo<BSNavmeshCoverEdge, BSTArrayHeapAllocator>(BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> &) const;
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned short>, BSTArrayHeapAllocator, unsigned short>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned short const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned short> const &);
template unsigned int Find<unsigned short, ArrayEqualFunctor<unsigned short, unsigned int>, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, ArrayEqualFunctor<unsigned short, unsigned int> const &);
template unsigned int Find<unsigned short, BSTArrayHeapAllocator, unsigned short>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned short const &);
template unsigned int Find<unsigned short, BSTArrayHeapAllocator, unsigned int>(BSTArray<unsigned short, BSTArrayHeapAllocator> const &, unsigned int const &);

#ifdef BETAVERSION
template bool BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>::CopyTo<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>(BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>::CopyTo<BSNavmeshTriangle, BSTArrayHeapAllocator>(BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>::CopyTo<BSNavmeshVertex, BSTArrayHeapAllocator>(BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>::CopyTo<BSNavmeshWaypoint, BSTArrayHeapAllocator>(BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>::CopyTo<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>(BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator> &) const;
#endif
