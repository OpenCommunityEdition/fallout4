// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureTree.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureTreeProcedure;
class __declspec(dllexport) BGSProcedureTreeRandomExecState;
class __declspec(dllexport) BGSProcedureTreeOneChildExecState;
class __declspec(dllexport) BGSProcedureTreeBranch;
class __declspec(dllexport) BGSProcedureTreeConditionalItem;
class __declspec(dllexport) BGSProcessContext;
class __declspec(dllexport) BGSProcessParams;
class __declspec(dllexport) ActorPackage;
class __declspec(dllexport) BGSProcedureTreeSequenceExecState;
class __declspec(dllexport) BGSProcedureTreeStackedExecState;
#ifdef BETAVERSION
class __declspec(dllexport) BGSProcedureTreeDebugInfoContext;
#endif

#include <new>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bscoreutils.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/actorpackage.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/bgsprocedure.h"
#include "shared/ai/bgsproceduretree.h"
#include "shared/ai/bgsprocesscontext.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/fileio/tesfile.h"
#include "shared/misc/lipsynchanimdb.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void AllocateSufficient<IProcedureTreeItem *, BSTArrayHeapAllocator>(BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator> &, unsigned int);
template BGSProcedureTreeConditionalItem * BSBetaDyncast<BGSProcedureTreeConditionalItem *, IProcedureTreeItem *>(IProcedureTreeItem *);
template BGSProcedureTreeRandomExecState * BSBetaDyncast<BGSProcedureTreeRandomExecState *, IProcedureTreeExecState *>(IProcedureTreeExecState *);
template BGSProcedureTreeSequenceExecState * BSBetaDyncast<BGSProcedureTreeSequenceExecState *, IProcedureTreeExecState *>(IProcedureTreeExecState *);
template BGSProcedureTreeSimultaneousExecState * BSBetaDyncast<BGSProcedureTreeSimultaneousExecState *, IProcedureTreeExecState *>(IProcedureTreeExecState *);
template BGSProcedureTreeStackedExecState * BSBetaDyncast<BGSProcedureTreeStackedExecState *, IProcedureTreeExecState *>(IProcedureTreeExecState *);
template BGSProcedureTreeBranch const * BSBetaDyncast<BGSProcedureTreeBranch const *, IProcedureTreeItem const *>(IProcedureTreeItem const *);
template BGSProcedureTreeConditionalItem const * BSBetaDyncast<BGSProcedureTreeConditionalItem const *, IProcedureTreeItem const *>(IProcedureTreeItem const *);
template BGSProcedureTreeOneChildExecState const * BSBetaDyncast<BGSProcedureTreeOneChildExecState const *, IProcedureTreeExecState const *>(IProcedureTreeExecState const *);
template BGSProcedureTreeProcedure const * BSBetaDyncast<BGSProcedureTreeProcedure const *, IProcedureTreeItem const *>(IProcedureTreeItem const *);
template BGSProcedureTreeSimultaneousExecState const * BSBetaDyncast<BGSProcedureTreeSimultaneousExecState const *, IProcedureTreeExecState const *>(IProcedureTreeExecState const *);
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::ConstructItems<BGSProcedureTreeSimultaneousExecState::ChildInfo const &>(unsigned int, unsigned int, BGSProcedureTreeSimultaneousExecState::ChildInfo const &);
template unsigned int Find<BGSProcedureTreeSimultaneousExecState::ChildInfo, BGSProcedureTreeSimultaneousExecState::ChildInfo::EqualityFunctor, BSTArrayHeapAllocator, unsigned int>(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> const &, unsigned int const &, unsigned int, BGSProcedureTreeSimultaneousExecState::ChildInfo::EqualityFunctor const &);
template unsigned int FindFirstGreaterEqualSorted<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> const &, BGSProcedureTreeSimultaneousExecState::ChildInfo const &, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo> const &);
template unsigned int FindFirstGreaterEqualSorted<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator, BGSProcedureTreeSimultaneousExecState::ChildInfo>(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> const &, BGSProcedureTreeSimultaneousExecState::ChildInfo const &, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo> const &, bool &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt<IBSTCreator<IProcedureTreeItem> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<IProcedureTreeItem> const *&) const;
template bool TESFile::GetChunkDataStruct<BGSProcedureTreeBranch::PROCEDURE_TREE_BRANCH_DATA>(BGSProcedureTreeBranch::PROCEDURE_TREE_BRANCH_DATA &);
template unsigned int SortedInsert<BGSProcedureTreeSimultaneousExecState::ChildInfo, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>, BSTArrayHeapAllocator>(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> &, BGSProcedureTreeSimultaneousExecState::ChildInfo const &, ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo> const &);
template unsigned int SortedInsert<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>(BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator> &, BGSProcedureTreeSimultaneousExecState::ChildInfo const &);
template IProcedureTreeItem *&& std::move<IProcedureTreeItem *&>(IProcedureTreeItem *&);
template BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::BGSTypedItem();
template BSTArrayConstIterator<IProcedureTreeItem *>::BSTArrayConstIterator(IProcedureTreeItem *const *);
template BSTArrayIterator<IProcedureTreeItem *>::BSTArrayIterator(IProcedureTreeItem **);
template BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::~BGSTypedItem();
template BSTArrayConstIterator<IProcedureTreeItem *>::~BSTArrayConstIterator();
template BSTArrayIterator<IProcedureTreeItem *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<IProcedureTreeItem *>::operator!=(BSTArrayConstIterator<IProcedureTreeItem *> const &) const;
template IProcedureTreeItem *& BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator>::operator[](unsigned int);
template IProcedureTreeItem *const & BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSProcedureTreeSimultaneousExecState::ChildInfo & BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSProcedureTreeSimultaneousExecState::ChildInfo const & BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template IProcedureTreeItem *& BSTArrayIterator<IProcedureTreeItem *>::operator*() const;
template BSTArrayIterator<IProcedureTreeItem *> & BSTArrayIterator<IProcedureTreeItem *>::operator++();
template int ArrayQuickSortFunctor<BGSProcedureTreeSimultaneousExecState::ChildInfo>::operator()(BGSProcedureTreeSimultaneousExecState::ChildInfo const &, BGSProcedureTreeSimultaneousExecState::ChildInfo const &) const;
template struct Emit<bool (BGSProcedureTreeSimultaneousExecState::ChildInfo::EqualityFunctor::*)(const BGSProcedureTreeSimultaneousExecState::ChildInfo &, unsigned int) const, &BGSProcedureTreeSimultaneousExecState::ChildInfo::EqualityFunctor::operator()>;
template unsigned int BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator>::Add(IProcedureTreeItem *&&);
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IProcedureTreeItem * BSTCreateFactoryManager<BSFixedString, IProcedureTreeItem, 32>::Create(BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IProcedureTreeItem> const *>>>::GetAt(BSFixedString const &, IBSTCreator<IProcedureTreeItem> const *&) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAtImpl(BSFixedString const &, IBSTCreator<IProcedureTreeItem> const *&) const;
template IBSTCreator<IProcedureTreeItem> const * BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeItem>, 32, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedureTreeItem> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template bool BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::Insert(unsigned int, BGSProcedureTreeSimultaneousExecState::ChildInfo const &);
template bool BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator>::QAllocSize() const;
template BSFixedString const & BGSTypedItem<BGSProcedureTreeProcedure, BGSProcedureTreeConditionalItem>::QType() const;
template void BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSProcedureTreeSimultaneousExecState::ChildInfo, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<IProcedureTreeItem *> BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<IProcedureTreeItem *> BSTArray<IProcedureTreeItem *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template BGSProcedureTreeOneChildExecState * BSBetaDyncast<BGSProcedureTreeOneChildExecState *, IProcedureTreeExecState *>(IProcedureTreeExecState *);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSProcedureTreeSimultaneousExecState::ChildInfo(); }
#pragma inline_depth()
