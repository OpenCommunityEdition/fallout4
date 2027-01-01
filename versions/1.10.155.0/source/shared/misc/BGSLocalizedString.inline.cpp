// The inline functions and templates of headers that the original's compiler wrote out for BGSLocalizedString.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSLocalizedStrings { struct __declspec(dllexport) ScrapStringBuffer; }
namespace BSResource { class __declspec(dllexport) Stream; }

#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/memorymanager.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/misc/bgslocalizedstring.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSFixedStringCS>(BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, BSFixedStringCS &) const;
template BSTDefaultScatterTable<unsigned int, BSFixedStringCS>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSFixedStringCS, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedStringCS, BSTDefaultScatterTable<unsigned int, BSFixedStringCS>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedStringCS, BSTDefaultScatterTable<unsigned int, BSFixedStringCS>>>();
template BSTScatterTable<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<unsigned int, BSFixedStringCS>::BSTScatterTableDefaultKVStorage(unsigned int const &, BSFixedStringCS const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTDefaultScatterTable<unsigned int, BSFixedStringCS>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, BSFixedStringCS, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedStringCS, BSTDefaultScatterTable<unsigned int, BSFixedStringCS>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedStringCS, BSTDefaultScatterTable<unsigned int, BSFixedStringCS>>>();
template BSTScatterTable<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<unsigned int, BSFixedStringCS>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::operator=(BSResource::Stream *);
template struct Emit<MemoryManager::AutoScrapBuffer & (MemoryManager::AutoScrapBuffer::*)(MemoryManager::AutoScrapBuffer &&), &MemoryManager::AutoScrapBuffer::operator=>;
template BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, BSFixedStringCS const &);
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, BSFixedStringCS>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSFixedStringCS const & BSTScatterTableDefaultKVStorage<unsigned int, BSFixedStringCS>::QValue() const;
template BSFixedStringCS const & BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedStringCS, BSTDefaultScatterTable<unsigned int, BSFixedStringCS>>>::Reserve(unsigned int);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::ReserveImpl(unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, BSFixedStringCS, BSTDefaultScatterTable<unsigned int, BSFixedStringCS>>>::SetAt(unsigned int const &, BSFixedStringCS const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, BSFixedStringCS const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, BSFixedStringCS>::SetValue(BSFixedStringCS const &);
template void BSTScatterTableEntry<unsigned int, BSFixedStringCS, BSTScatterTableDefaultKVStorage>::SetValue(BSFixedStringCS const &);
template struct Emit<void (MemoryManager::AutoScrapBuffer::*)(MemoryManager::AutoScrapBuffer &), &MemoryManager::AutoScrapBuffer::Swap>;
