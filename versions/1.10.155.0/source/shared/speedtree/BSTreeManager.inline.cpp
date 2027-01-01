// The inline functions and templates of headers that the original's compiler wrote out for BSTreeManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFadeNodeCuller;
struct __declspec(dllexport) BaseTreeData;
namespace DirectX { struct __declspec(dllexport) XMVECTORF32; }
namespace DirectX { struct __declspec(dllexport) XMVECTORI32; }
class __declspec(dllexport) BSLeafAnimNode;
class __declspec(dllexport) NiCullingProcess;
class __declspec(dllexport) BSPrecisionTimer;
class __declspec(dllexport) TESObjectTREE;
class __declspec(dllexport) BSCullingProcess;
class __declspec(dllexport) BSMultiBoundShape;
class __declspec(dllexport) BSFadeNode;
class __declspec(dllexport) BSTreeManager;
class __declspec(dllexport) NiUpdateData;
class __declspec(dllexport) ShadowSceneNode;

#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsprecisiontimer.h"
#include "bscore/bstarray.h"
#include "bscore/bstarray.inl"
#include "bscore/bstarrayalg.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bscullingprocess.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsmultiboundshape.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsfadenodeculler.h"
#include "bsshader/bsleafanimnode.h"
#include "bsshader/bstreenode.h"
#include "bsshader/shadowscenenode.h"
#include "gamebryo/corelibs/nimain/niaccumulator.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicullingprocess.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/speedtree/bstreemanager.h"
#include "shared/speedtree/bstreemanager.local.h"
#include "shared/tesforms/objects/tesobjecttree.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::Add<BSLeafAnimNode *>(BSLeafAnimNode *);
template unsigned int BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::Add<BSTreeNode *>(BSTreeNode *);
template unsigned int ArrayPartitionRecursive<NiAVObject *, int (NiAVObject const *, NiAVObject const *), BSTArrayHeapAllocator>(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, int (&)(NiAVObject const *, NiAVObject const *), unsigned int, unsigned int);
template void ArrayQuickSortRecursive<BSTreeNode *, DoSortTrees, BSTArrayHeapAllocator>(BSTArray<BSTreeNode *, BSTArrayHeapAllocator> &, DoSortTrees const &, unsigned int, unsigned int);
template void ArrayQuickSortRecursive<NiAVObject *, int (NiAVObject const *, NiAVObject const *), BSTArrayHeapAllocator>(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, int (&)(NiAVObject const *, NiAVObject const *), unsigned int, unsigned int);
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::ConstructItems<BSTreeNode *const &>(unsigned int, unsigned int, BSTreeNode *const &);
template void BSTArray<NiMatrix3, BSTArrayHeapAllocator>::ConstructItems<NiMatrix3 const &>(unsigned int, unsigned int, NiMatrix3 const &);
template void BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::ConstructItems<BSLeafAnimNode *>(unsigned int, unsigned int, BSLeafAnimNode *);
template void BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::ConstructItems<BSTreeNode *>(unsigned int, unsigned int, BSTreeNode *);
template unsigned int Find<NiMatrix3, ArrayEqualFunctor<NiMatrix3, NiMatrix3>, BSTArrayHeapAllocator, NiMatrix3>(BSTArray<NiMatrix3, BSTArrayHeapAllocator> const &, NiMatrix3 const &, unsigned int, ArrayEqualFunctor<NiMatrix3, NiMatrix3> const &);
template unsigned int Find<NiMatrix3, BSTArrayHeapAllocator, NiMatrix3>(BSTArray<NiMatrix3, BSTArrayHeapAllocator> const &, NiMatrix3 const &);
template void QuickSort<BSTreeNode *, DoSortTrees, BSTArrayHeapAllocator>(BSTArray<BSTreeNode *, BSTArrayHeapAllocator> &, DoSortTrees const &);
template void QuickSort<NiAVObject *, int (NiAVObject const *, NiAVObject const *), BSTArrayHeapAllocator>(BSTArray<NiAVObject *, BSTArrayHeapAllocator> &, int (&)(NiAVObject const *, NiAVObject const *));
template BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BoneData, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiMatrix3, BSTArrayHeapAllocator>::BSTArray();
template BSTSingletonSDM<BSTreeManager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTreeManager>::BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSTreeNode>::NiPointer(BSTreeNode *);
template BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::~BSTArray();
template BSTSingletonSDM<BSTreeManager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<BSTreeManager, BSTSingletonSDMOpStaticBuffer<BSTreeManager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<BSTreeManager>::~BSTSingletonSDMOpStaticBuffer();
template NiPointer<BSTreeNode>::~NiPointer();
template bool NiPointer<BSLeafAnimNode>::operator==(BSLeafAnimNode *) const;
template bool NiPointer<BSTreeNode>::operator==(BSTreeNode *) const;
template BSTreeNode *& BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTreeNode *const & BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BoneData & BSTArray<BoneData, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSLeafAnimNode> & BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiPointer<BSLeafAnimNode> const & BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<BSTreeNode> & BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::operator[](unsigned int);
template NiMatrix3 const & BSTArray<NiMatrix3, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<BSLeafAnimNode>, BSLeafAnimNode *>;
template struct EmitConversion<NiPointer<BSTreeNode>, BSTreeNode *>;
template bool ArrayEqualFunctor<NiMatrix3, NiMatrix3>::operator()(NiMatrix3 const &, NiMatrix3 const &) const;
template BSTreeNode * NiPointer<BSTreeNode>::Acquire(BSTreeNode *);
template unsigned int BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::Add(BSTreeNode *const &);
template unsigned int BSTArray<NiMatrix3, BSTArrayHeapAllocator>::Add(NiMatrix3 const &);
template unsigned int BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiMatrix3, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BoneData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template NiPointer<BSTreeNode> const & BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BoneData & BSTArray<BoneData, BSTArrayHeapAllocator>::GetFirst();
template NiMatrix3 & BSTArray<NiMatrix3, BSTArrayHeapAllocator>::GetFirst();
template bool BSTArray<BoneData, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BoneData, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void NiPointer<BSTreeNode>::Release(BSTreeNode *);
template void BSTArray<NiPointer<BSLeafAnimNode>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<NiPointer<BSTreeNode>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTreeNode *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArray<NiAVObject *, BSTArrayHeapAllocator>::Swap(unsigned int, unsigned int);
template void BSTArrayInternal::SwapItems<BSTreeNode *, 8>::Swap(BSTreeNode **, BSTreeNode **);
template void BSTArrayInternal::SwapItems<NiAVObject *, 8>::Swap(NiAVObject **, NiAVObject **);
