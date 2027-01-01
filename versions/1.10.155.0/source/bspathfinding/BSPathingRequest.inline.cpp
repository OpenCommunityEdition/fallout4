// The inline functions and templates of headers that the original's compiler wrote out for BSPathingRequest.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPathingActorAttributes;
class __declspec(dllexport) BSPathingRestrictions;
struct __declspec(dllexport) BSPathingSearchAreaRestrictions;
class __declspec(dllexport) BSPathingStart;
class __declspec(dllexport) IPathBuilderTracker;
struct __declspec(dllexport) MeanderSettingsData;
class __declspec(dllexport) NullPathBuilderTracker;
class __declspec(dllexport) BSPathingSearchParameters;
class __declspec(dllexport) BSPathingRequest;

#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bspathingactorattributes.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "bspathfinding/bspathinglockdata.h"
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingrestrictions.h"
#include "bspathfinding/bspathingsearcharearestrictions.h"
#include "bspathfinding/bspathingsearchparameters.h"
#include "bspathfinding/bspathingstart.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/imovementparameters.h"
#include "bspathfinding/ipathbuilder.h"
#include "bspathfinding/movementdefines.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template void BSTArray<BSPathingStart, BSTArrayHeapAllocator>::ConstructItems<BSPathingStart const &>(unsigned int, unsigned int, BSPathingStart const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<IMovementParameters> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<IMovementParameters> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<IMovementParameters> const *&) const;
template AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterCreator(unsigned int const &);
template AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterFactory(unsigned int const &);
template AutoRegisterPathing<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::AutoRegisterPathing(unsigned int);
template BSTArray<BSPathingStart, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSPathingAvoidNode>::BSTArrayConstIterator(BSPathingAvoidNode const *);
template BSTArrayConstIterator<BSPathingAvoidNode>::BSTArrayConstIterator(BSTArrayConstIterator<BSPathingAvoidNode> const &);
template BSTArrayIterator<BSPathingAvoidNode>::BSTArrayIterator(BSPathingAvoidNode *);
template BSTArrayIterator<BSPathingAvoidNode>::BSTArrayIterator(BSTArrayIterator<BSPathingAvoidNode> const &);
template BSTDerivedCreator<BSPathingRequest, BSPathingRequest>::BSTDerivedCreator();
template BSTSingletonImplicit<NullPathBuilderTracker>::BSTSingletonImplicit();
template BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSPathingLockData *);
template NiPointer<BSPathingAvoidNodeArray>::NiPointer();
template AutoRegisterCreator<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BSPathingRequest, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
template AutoRegisterPathing<BSPathingRequest, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterPathing();
template BSTArray<BSPathingStart, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSPathingAvoidNode>::~BSTArrayConstIterator();
template BSTArrayIterator<BSPathingAvoidNode>::~BSTArrayIterator();
template BSTDerivedCreator<BSPathingRequest, BSPathingRequest>::~BSTDerivedCreator();
template BSTSingletonImplicit<NullPathBuilderTracker>::~BSTSingletonImplicit();
template BSTArrayIterator<BSPathingAvoidNode> const & BSTArrayIterator<BSPathingAvoidNode>::operator=(BSTArrayIterator<BSPathingAvoidNode> const &);
template BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSPathingLockData, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTArrayConstIterator<BSPathingAvoidNode>::operator!=(BSTArrayConstIterator<BSPathingAvoidNode> const &) const;
template BSPathingAvoidNode & BSTArrayIterator<BSPathingAvoidNode>::operator*() const;
template BSTArrayIterator<BSPathingAvoidNode> & BSTArrayIterator<BSPathingAvoidNode>::operator++();
template unsigned int BSTArray<BSPathingStart, BSTArrayHeapAllocator>::Add(BSPathingStart const &);
template unsigned int BSTArray<BSPathingStart, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<BSPathingStart, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSPathingStart, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IMovementParameters * BSTCreateFactoryManager<unsigned int, IMovementParameters, 64>::Create(unsigned int const &);
template BSPathingRequest * BSTDerivedCreator<BSPathingRequest, BSPathingRequest>::Create() const;
template void BSTDerivedCreator<BSPathingRequest, BSPathingRequest>::Destroy(BSPathingRequest const *) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<IMovementParameters> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<IMovementParameters> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<IMovementParameters> const *>>>::GetAt(unsigned int const &, IBSTCreator<IMovementParameters> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<IMovementParameters> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<IMovementParameters> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(unsigned int const &, IBSTCreator<IMovementParameters> const *&) const;
template IBSTCreator<IMovementParameters> const * BSTFactoryManager<unsigned int, IBSTCreator<IMovementParameters>, 64, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template unsigned int BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<BSPathingAvoidNode>);
template BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<IMovementParameters> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<IMovementParameters> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSPathingStart, BSTArrayHeapAllocator>::QAllocSize() const;
template NullPathBuilderTracker & BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
template bool BSTPathingFactoryManager<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount, 64>::Read(BSPathingStreamRead &, BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> &);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<BSPathingAvoidNode> BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSPathingAvoidNode>);
template BSTArrayIterator<BSPathingAvoidNode> BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<BSPathingAvoidNode>);
template void BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSPathingStart, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSPathingStart, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTPathingFactoryManager<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount, 64>::Write(BSPathingStreamWrite &, BSTSmartPointer<IMovementParameters, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTArrayIterator<BSPathingAvoidNode> BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSPathingAvoidNode> BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template bool BSTArray<BSPathingStart, BSTArrayHeapAllocator>::CopyTo<BSPathingStart, BSTArrayHeapAllocator>(BSTArray<BSPathingStart, BSTArrayHeapAllocator> &) const;
#endif
