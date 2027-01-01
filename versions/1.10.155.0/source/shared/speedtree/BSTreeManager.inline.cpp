// The inline functions and templates of headers that the original's compiler wrote out for BSTreeManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsshader/bstreenode.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/speedtree/bstreemanager.local.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"

template unsigned int ArrayPartitionRecursive<NiAVObject *, int (NiAVObject const *, NiAVObject const *), BSTArrayHeapAllocator>(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, int (&)(NiAVObject const *, NiAVObject const *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTreeNode *, DoSortTrees, BSTArrayHeapAllocator>(BSTArray<BSTreeNode *, BSTArrayHeapAllocator> &, DoSortTrees const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<NiAVObject *, int (NiAVObject const *, NiAVObject const *), BSTArrayHeapAllocator>(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, int (&)(NiAVObject const *, NiAVObject const *), unsigned int, unsigned int);
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::ConstructItems<BSTreeNode *const &>(unsigned int, unsigned int, BSTreeNode *const &);
template void BSTArray<NiMatrix3, BSTArrayHeapAllocator>::ConstructItems<NiMatrix3 const &>(unsigned int, unsigned int, NiMatrix3 const &);
template unsigned int Find<NiMatrix3, ArrayEqualFunctor<NiMatrix3, NiMatrix3>, BSTArrayHeapAllocator, NiMatrix3>(BSTArray<NiMatrix3, BSTArrayHeapAllocator> const &, NiMatrix3 const &, unsigned int, ArrayEqualFunctor<NiMatrix3, NiMatrix3> const &);
template unsigned int Find<NiMatrix3, BSTArrayHeapAllocator, NiMatrix3>(BSTArray<NiMatrix3, BSTArrayHeapAllocator> const &, NiMatrix3 const &);
template void QuickSort<BSTreeNode *, DoSortTrees, BSTArrayHeapAllocator>(BSTArray<BSTreeNode *, BSTArrayHeapAllocator> &, DoSortTrees const &);
template void QuickSort<NiAVObject *, int (NiAVObject const *, NiAVObject const *), BSTArrayHeapAllocator>(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, int (&)(NiAVObject const *, NiAVObject const *));
template BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::BSTArray<BSTreeNode *, BSTArrayHeapAllocator>();
template BSTArray<BoneData, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<NiMatrix3, BSTArrayHeapAllocator>::BSTArray<NiMatrix3, BSTArrayHeapAllocator>();
template BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSTreeManager>::BSTSingletonSDMOpStaticBuffer<BSTreeManager>();
template BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::~BSTArray<BSTreeNode *, BSTArrayHeapAllocator>();
template BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSTreeManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>();
template BSTSingletonSDMOpStaticBuffer<BSTreeManager>::~BSTSingletonSDMOpStaticBuffer<BSTreeManager>();
template BSTreeNode *& BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTreeNode *const & BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BoneData & BSTArray<BoneData, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiMatrix3 const & BSTArray<NiMatrix3, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<NiMatrix3, NiMatrix3>::operator()(NiMatrix3 const &, NiMatrix3 const &) const;
template unsigned int BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::Add(BSTreeNode *const &);
template unsigned int BSTArray<NiMatrix3, BSTArrayHeapAllocator>::Add(NiMatrix3 const &);
template unsigned int BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiMatrix3, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BoneData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BoneData & BSTArray<BoneData, BSTArrayHeapAllocator>::GetFirst();
template NiMatrix3 & BSTArray<NiMatrix3, BSTArrayHeapAllocator>::GetFirst();
template bool BSTArray<BoneData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BoneData, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<NiAVObject *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
