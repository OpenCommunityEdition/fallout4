// The inline functions and templates of headers that the original's compiler wrote out for BSPathingSolution.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingSolution;
class __declspec(dllexport) BSPathingGoal;
class __declspec(dllexport) BSPathingNode;

#include <new>
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/bspathingnode.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingsolution.local.h"
#include "bspathfinding/bspathingspline.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/bsvirtualpathingnode.h"
#include "bspathfinding/movementdefines.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructItems<BSVirtualPathingNode const &>(unsigned int, unsigned int, BSVirtualPathingNode const &);
template bool BSPathingStreamRead::Read<BSTArray<BSPathingNode, BSScrapArrayAllocator>>(BSTArray<BSPathingNode, BSScrapArrayAllocator> &);
template bool BSPathingStreamRead::Read<BSTArray<BSPathingNode, BSTArrayHeapAllocator>>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> &);
template bool BSPathingStreamRead::Read<BSTSmallArray<BSVirtualPathingNode, 2>>(BSTSmallArray<BSVirtualPathingNode, 2> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, IBSTCreator<BSPathingSolution> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor>(unsigned int const &, IBSTCreator<BSPathingSolution> const *const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor &);
template bool BSPathingStreamWrite::Write<BSTArray<BSPathingNode, BSScrapArrayAllocator>>(BSTArray<BSPathingNode, BSScrapArrayAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTArray<BSPathingNode, BSTArrayHeapAllocator>>(BSTArray<BSPathingNode, BSTArrayHeapAllocator> const &);
template bool BSPathingStreamWrite::Write<BSTSmallArray<BSVirtualPathingNode, 2>>(BSTSmallArray<BSVirtualPathingNode, 2> const &);
template AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution>, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathing<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>::AutoRegisterPathing(unsigned int);
template BSScrapArray<BSPathingNode *>::BSScrapArray();
template BSTArray<BSPathingNode *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::BSTArray();
template BSTArrayConstIterator<BSVirtualPathingNode>::BSTArrayConstIterator(BSVirtualPathingNode const *);
template BSTDerivedCreator<BSPathingSolution, BSPathingSolution>::BSTDerivedCreator();
template BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<BSPathingSolution> const *>::BSTScatterTableDefaultKVStorage(unsigned int const &, IBSTCreator<BSPathingSolution> const *const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<BSPathingSolution> const *const &);
template BSTSmallArray<BSVirtualPathingNode, 2>::BSTSmallArray();
template IBSTCreator<BSPathingSolution>::IBSTCreator();
template AutoRegisterCreator<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BSPathingSolution, BSPathingSolution>, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>::~AutoRegisterFactory();
template AutoRegisterPathing<BSPathingSolution, BSTSmartPointerPathingFactoryManager<BSPathingSolution, 64>>::~AutoRegisterPathing();
template BSTArray<BSPathingNode *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::~BSTArray();
template BSTArrayConstIterator<BSVirtualPathingNode>::~BSTArrayConstIterator();
template BSTDerivedCreator<BSPathingSolution, BSPathingSolution>::~BSTDerivedCreator();
template IBSTCreator<BSPathingSolution>::~IBSTCreator();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::NoOpPreviousValueFunctor::operator=(IBSTCreator<BSPathingSolution> const *const &);
template bool BSTArrayConstIterator<BSVirtualPathingNode>::operator!=(BSTArrayConstIterator<BSVirtualPathingNode> const &) const;
template BSPathingNode & BSTArray<BSPathingNode, BSScrapArrayAllocator>::operator[](unsigned int);
template BSPathingNode const & BSTArray<BSPathingNode, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSVirtualPathingNode const & BSTArrayConstIterator<BSVirtualPathingNode>::operator*() const;
template BSTArrayConstIterator<BSVirtualPathingNode> & BSTArrayConstIterator<BSVirtualPathingNode>::operator++();
template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Add(BSVirtualPathingNode const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> * StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>, 64>::Allocate(unsigned int) const;
template void BSTArray<BSPathingNode *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::Clear(bool);
template void BSTArray<BSPathingNode, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::ConstructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, IBSTCreator<BSPathingSolution> const *const &);
template BSPathingSolution * BSTDerivedCreator<BSPathingSolution, BSPathingSolution>::Create() const;
template void BSTDerivedCreator<BSPathingSolution, BSPathingSolution>::Destroy(BSPathingSolution const *) const;
template void BSTArray<BSPathingNode *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::DestructItems(unsigned int, unsigned int);
template struct Emit<const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> & (BSPathingNode::*)() const, &BSPathingNode::GetCell>;
template BSPathingNode const & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::GetFirst() const;
template BSPathingNode const & BSTArray<BSPathingNode, BSTArrayHeapAllocator>::GetLast() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetNewEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::InitializeTable(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::QAllocSize() const;
template bool BSPathingStream::Trait<BSTArray<BSPathingNode, BSScrapArrayAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSPathingNode, BSScrapArrayAllocator> &);
template bool BSPathingStream::Trait<BSTArray<BSPathingNode, BSTArrayHeapAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSPathingNode, BSTArrayHeapAllocator> &);
template bool BSPathingStream::Trait<BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>>::Read(BSPathingStreamRead &, BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>> &);
template bool BSPathingStream::Trait<BSTSmallArray<BSVirtualPathingNode, 2>>::Read(BSPathingStreamRead &, BSTSmallArray<BSVirtualPathingNode, 2> &);
template bool BSPathingStream::Trait<BSPathingNode>::Read(BSPathingStreamRead &, BSPathingNode &);
template bool BSPathingStream::Trait<BSVirtualPathingNode>::Read(BSPathingStreamRead &, BSVirtualPathingNode &);
template bool BSTFactoryManager<unsigned int, IBSTCreator<BSPathingSolution>, 64, ::BSTSingletonImplicit>::RegisterFactory(unsigned int const &, IBSTCreator<BSPathingSolution> const *);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::Rehash();
template void BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSPathingSolution> const *>>>::SetAt(unsigned int const &, IBSTCreator<BSPathingSolution> const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetAtImpl(unsigned int const &, IBSTCreator<BSPathingSolution> const *const &);
template bool BSTArray<BSPathingNode, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::SetSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingSolution> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<BSPathingSolution> const *>::SetValue(IBSTCreator<BSPathingSolution> const *const &);
template void BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingSolution> const *, ::BSTScatterTableDefaultKVStorage>::SetValue(IBSTCreator<BSPathingSolution> const *const &);
template struct Emit<float (BSPathingSpline::SqrLengthFromPointFunctor::*)(const NiPoint3 &) const, &BSPathingSpline::SqrLengthFromPointFunctor::SqrLength>;
template bool BSPathingStream::Trait<BSTArray<BSPathingNode, BSScrapArrayAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSPathingNode, BSScrapArrayAllocator> const &);
template bool BSPathingStream::Trait<BSTArray<BSPathingNode, BSTArrayHeapAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSPathingNode, BSTArrayHeapAllocator> const &);
template bool BSPathingStream::Trait<BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>>::Write(BSPathingStreamWrite &, BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>> const &);
template bool BSPathingStream::Trait<BSTSmallArray<BSVirtualPathingNode, 2>>::Write(BSPathingStreamWrite &, BSTSmallArray<BSVirtualPathingNode, 2> const &);
template bool BSPathingStream::Trait<BSPathingNode>::Write(BSPathingStreamWrite &, BSPathingNode const &);
template bool BSPathingStream::Trait<BSVirtualPathingNode>::Write(BSPathingStreamWrite &, BSVirtualPathingNode const &);
template BSTArrayConstIterator<BSVirtualPathingNode> BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::begin() const;
template BSTArrayConstIterator<BSVirtualPathingNode> BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112>>::end() const;

#ifdef BETAVERSION
template void BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::ConstructItems<BSPathSmootherPOVDebugPOV const &>(unsigned int, unsigned int, BSPathSmootherPOVDebugPOV const &);
template void BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::ConstructItems<BSPathSmootherPOVDebugRayTest const &>(unsigned int, unsigned int, BSPathSmootherPOVDebugRayTest const &);
template bool BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::CopyTo<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>(BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::CopyTo<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>(BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator> &) const;
template bool BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::CopyTo<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>(BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator> &) const;
template BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPathSmootherPOVDebugArcTest, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSNavmeshSearchDebugData>::BSTArrayConstIterator(BSNavmeshSearchDebugData const *);
template BSTArrayConstIterator<BSPathSmootherPOVDebugPOV>::BSTArrayConstIterator(BSPathSmootherPOVDebugPOV const *);
template BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest>::BSTArrayConstIterator(BSPathSmootherPOVDebugRayTest const *);
template BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPathSmootherPOVDebugArcTest, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSNavmeshSearchDebugData>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPathSmootherPOVDebugPOV>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<BSNavmeshSearchDebugData>::operator!=(BSTArrayConstIterator<BSNavmeshSearchDebugData> const &) const;
template bool BSTArrayConstIterator<BSPathSmootherPOVDebugPOV>::operator!=(BSTArrayConstIterator<BSPathSmootherPOVDebugPOV> const &) const;
template bool BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest>::operator!=(BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest> const &) const;
template BSNavmeshSearchDebugData const & BSTArrayConstIterator<BSNavmeshSearchDebugData>::operator*() const;
template BSPathSmootherPOVDebugPOV const & BSTArrayConstIterator<BSPathSmootherPOVDebugPOV>::operator*() const;
template BSPathSmootherPOVDebugRayTest const & BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest>::operator*() const;
template BSTArrayConstIterator<BSNavmeshSearchDebugData> & BSTArrayConstIterator<BSNavmeshSearchDebugData>::operator++();
template BSTArrayConstIterator<BSPathSmootherPOVDebugPOV> & BSTArrayConstIterator<BSPathSmootherPOVDebugPOV>::operator++();
template BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest> & BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest>::operator++();
template unsigned int BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::Add(BSPathSmootherPOVDebugPOV const &);
template unsigned int BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::Add(BSPathSmootherPOVDebugRayTest const &);
template unsigned int BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPathSmootherPOVDebugArcTest, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVDebugArcTest, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned int BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::QAllocSize() const;
template bool BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BSNavmeshSearchDebugData> BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathSmootherPOVDebugPOV> BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest> BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshSearchDebugData> BSTArray<BSNavmeshSearchDebugData, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSPathSmootherPOVDebugPOV> BSTArray<BSPathSmootherPOVDebugPOV, BSTArrayHeapAllocator>::end() const;
template BSTArrayConstIterator<BSPathSmootherPOVDebugRayTest> BSTArray<BSPathSmootherPOVDebugRayTest, BSTArrayHeapAllocator>::end() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const NiPoint3 & a0) { ::new (p) BSPathingSpline::SqrLengthFromPointFunctor(a0); }
#pragma inline_depth()
