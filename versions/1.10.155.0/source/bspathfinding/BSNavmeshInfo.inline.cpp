// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshInfo.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bspathfinding/bsnavmesh.h"
#include "bspathfinding/bspathingdoor.h"
#include "bspathfinding/bspathingnumericidvisitor.h"
#include "bspathfinding/bspathingnumericidvisitorhelper.h"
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

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingDoor> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt<IBSTCreator<BSPathingDoor> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BSPathingDoor> const *&) const;
template bool BSPathingStreamRead::Read<BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>>(BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &);
template bool BSPathingStreamRead::ReadNumericIDArray<BSScrapArrayAllocator>(BSTArray<unsigned int, BSScrapArrayAllocator> &);
template bool BSPathingStreamWrite::Write<BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>>(BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &);
template bool BSPathingStreamWrite::WriteNumericIDArray<BSScrapArrayAllocator>(BSTArray<unsigned int, BSScrapArrayAllocator> const &);
template BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>>::BSTArray();
template BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTSmallArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, 32>::BSTSmallArray();
template BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>>::operator[](unsigned int);
template void BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>>::ConstructDefaultItems(unsigned int, unsigned int);
template BSPathingDoor * BSTCreateFactoryManager<unsigned int, BSPathingDoor, 64>::Create(unsigned int const &);
template struct Emit<void (*)(BSPathingNumericIDVisitor &, unsigned int &), &BSPathingNumericIDVisitorHelper::ArrayTrait<unsigned int>::FixupNumericID>;
template void BSPathingNumericIDVisitorHelper::ArrayTrait<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>>::FixupNumericID(BSPathingNumericIDVisitor &, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSPathingDoor> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingDoor> const *, 64, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSPathingDoor> const *>>>::GetAt(unsigned int const &, IBSTCreator<BSPathingDoor> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingDoor> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingDoor> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::GetAtImpl(unsigned int const &, IBSTCreator<BSPathingDoor> const *&) const;
template IBSTCreator<BSPathingDoor> const * BSTFactoryManager<unsigned int, IBSTCreator<BSPathingDoor>, 64, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSPathingDoor> const *, 64, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage>>, 64>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSPathingDoor> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template bool BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template bool BSTPathingFactoryManager<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount, 64>::Read(BSPathingStreamRead &, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> &);
template bool BSPathingStream::Trait<BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>>::Read(BSPathingStreamRead &, BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> &);
template struct Emit<bool (*)(BSPathingStreamRead &, BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> >::Read>;
template bool BSTArray<BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256>>::SetSize(unsigned int);
template bool BSTPathingFactoryManager<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount, 64>::Write(BSPathingStreamWrite &, BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSPathingStream::Trait<BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>>::Write(BSPathingStreamWrite &, BSTArray<BSTSmartPointer<BSPathingDoor, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator> const &);
template struct Emit<bool (*)(BSPathingStreamWrite &, const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> &), &BSPathingStream::Trait<BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> >::Write>;
