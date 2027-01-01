// The inline functions and templates of headers that the original's compiler wrote out for BSPathingLocation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) FindTriangleForLocationFilterCheckDeltaZ;
class __declspec(dllexport) BSNavmesh;
class __declspec(dllexport) BSPathingLocation;
class __declspec(dllexport) BSNavmeshInfo;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bsnavmeshinfo.h"
#include "bspathfinding/bspathfind.h"
#include "bspathfinding/bspathingcell.h"
#include "bspathfinding/bspathinglocation.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bspathingstreamhelper.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::CopyTo<BSNavmeshInfo const *, BSScrapArrayAllocator>(BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator> &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingCell> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<BSPathingCell> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BSPathingCell> const *&) const;
template bool BSPathingStreamRead::Read<BSNavmeshInfo const *>(BSNavmeshInfo const *&);
template bool BSPathingStreamWrite::Write<BSNavmeshInfo const *>(BSNavmeshInfo const *const &);
template BSTArrayConstIterator<BSNavmeshInfo const *>::BSTArrayConstIterator(BSNavmeshInfo const *const *);
template BSTArrayConstIterator<BSNavmeshInfo const *>::~BSTArrayConstIterator();
template BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSPathingCell *);
template bool BSTArrayConstIterator<BSNavmeshInfo const *>::operator!=(BSTArrayConstIterator<BSNavmeshInfo const *> const &) const;
template BSNavmeshInfo const *const & BSTArrayConstIterator<BSNavmeshInfo const *>::operator*() const;
template BSPathingCell & BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template BSTArrayConstIterator<BSNavmeshInfo const *> & BSTArrayConstIterator<BSNavmeshInfo const *>::operator++();
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template BSPathingCell * BSTCreateFactoryManager<unsigned int, BSPathingCell, 64>::Create(unsigned int const &);
template BSNavmeshInfo const *const & BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSPathingCell> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingCell> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSPathingCell> const *>>>::GetAt(unsigned int const &, IBSTCreator<BSPathingCell> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingCell> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingCell> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(unsigned int const &, IBSTCreator<BSPathingCell> const *&) const;
template IBSTCreator<BSPathingCell> const * BSTFactoryManager<unsigned int, IBSTCreator<BSPathingCell>, 64, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template BSNavmeshInfo const *& BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::GetFirst();
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingCell> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingCell> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::QAllocSize() const;
template bool BSTPathingFactoryManager<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount, 64>::Read(BSPathingStreamRead &, BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> &);
template struct Emit<bool (*)(BSPathingStreamRead &, const BSNavmeshInfo *&), &BSPathingStream::Trait<const BSNavmeshInfo *>::Read>;
template void BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSNavmeshInfo const *, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTPathingFactoryManager<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount, 64>::Write(BSPathingStreamWrite &, BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount> const &);
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSNavmeshInfo *), &BSPathingStream::Trait<const BSNavmeshInfo *>::Write>;
template BSTArrayConstIterator<BSNavmeshInfo const *> BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSNavmeshInfo const *> BSTArray<BSNavmeshInfo const *, BSTArrayHeapAllocator>::end() const;
