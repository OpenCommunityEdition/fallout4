// The inline functions and templates of headers that the original's compiler wrote out for BSPathfind.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsfastnavmeshlocation.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingnodegenerator.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
#include "bspathfinding/bspathingnode.h"
#endif

template unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add<BSNavmesh *, unsigned short, int, NiPoint3>(BSNavmesh *, unsigned short, int, NiPoint3);
template unsigned int BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Add<BSFastNavmeshEdgeHandle, NiPoint3>(BSFastNavmeshEdgeHandle, NiPoint3);
template void BSTArray<IPathingNodeGenerator *, BSScrapArrayAllocator>::ConstructItems<IPathingNodeGenerator *const &>(unsigned int, unsigned int, IPathingNodeGenerator *const &);
template void BSTArray<ISmoothingRayValidator *, BSScrapArrayAllocator>::ConstructItems<ISmoothingRayValidator *const &>(unsigned int, unsigned int, ISmoothingRayValidator *const &);
template void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSNavmesh *, unsigned short, int, NiPoint3>(unsigned int, unsigned int, BSNavmesh *, unsigned short, int, NiPoint3);
template void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<BSFastNavmeshEdgeHandle, NiPoint3>(unsigned int, unsigned int, BSFastNavmeshEdgeHandle, NiPoint3);
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::CopyTo<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IPathBuilderFactoryBase const *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IPathBuilderFactoryBase const *, 48, BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IPathBuilderFactoryBase const *>(BSTScatterTableEntry<unsigned int, IPathBuilderFactoryBase const *, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IPathBuilderFactoryBase const *&) const;
template bool BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::Insert<BSNavmesh *, unsigned short, int, NiPoint3>(unsigned int, BSNavmesh *, unsigned short, int, NiPoint3);
template BSNavmeshEdgeLocation && std::move<BSNavmeshEdgeLocation &>(BSNavmeshEdgeLocation &);

#ifdef BETAVERSION
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::AppendTo<BSPathingNode, BSTArrayHeapAllocator>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &) const;
#endif
