// The inline functions and templates of headers that the original's compiler wrote out for RadioManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RadioManager { struct __declspec(dllexport) PipboyFrequencyDetectionEvent; }
namespace RadioManager { struct __declspec(dllexport) PipboyRadioTuningEvent; }
namespace RadioManager { struct __declspec(dllexport) PipboyTransmitterDetectionEvent; }

#include <limits>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "game/misc/radiomanager.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSCRC32::CRC<float>(float const &, unsigned int);
template unsigned int BSCRC32::CRC<float>(float const &, unsigned int, BSIntToType<4>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor>(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> *, unsigned int, float const &, BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchFunctor &);
template void BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const &>(unsigned int, unsigned int, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const &);
template void BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const &>(unsigned int, unsigned int, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const &);
template void BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const &>(unsigned int, unsigned int, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const &);
template unsigned int Find<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *> const &);
template unsigned int Find<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const &);
template unsigned int Find<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *> const &);
template unsigned int Find<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const &);
template unsigned int Find<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *> const &);
template unsigned int Find<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> const *, unsigned int, float const &, int &) const;
template bool IsInArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const &, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *> const &);
template bool IsInArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const &);
template bool IsInArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const &, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *> const &);
template bool IsInArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const &);
template bool IsInArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const &, ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *> const &);
template bool IsInArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>(BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (float const &, int const &)>(void (&)(float const &, int const &), bool);
template BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>::BSTArrayConstIterator(BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>::BSTArrayConstIterator(BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>::BSTArrayConstIterator(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const *);
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>::BSTArrayIterator(BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> **);
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>::BSTArrayIterator(BSTEventSink<RadioManager::PipboyRadioTuningEvent> **);
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>::BSTArrayIterator(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> **);
template BSTDefaultScatterTable<float, int>::BSTDefaultScatterTable();
template BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::BSTEventSource();
template BSTEventSource<RadioManager::PipboyRadioTuningEvent>::BSTEventSource();
template BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::BSTEventSource();
template BSTHashMap<float, int, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<float, int, BSTDefaultScatterTable<float, int>>>::BSTHashMapBase<BSTHashMapTraits<float, int, BSTDefaultScatterTable<float, int>>>();
template BSTScatterTable<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>::~BSTArrayIterator();
template BSTDefaultScatterTable<float, int>::~BSTDefaultScatterTable();
template BSTHashMap<float, int, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<float, int, BSTDefaultScatterTable<float, int>>>::~BSTHashMapBase<BSTHashMapTraits<float, int, BSTDefaultScatterTable<float, int>>>();
template BSTScatterTable<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template bool BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *> const &) const;
template BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const & BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const & BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const & BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSContainer::ForEachResult BSTSetBase<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::CopyValues<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::operator()(float const &) const;
template unsigned int BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *const &);
template unsigned int BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<RadioManager::PipboyRadioTuningEvent> *const &);
template unsigned int BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *const &);
template bool BSTSetBase<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElement(float const &);
template bool BSTSetBase<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::AddElementUnique(float const &);
template unsigned int BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>::Allocate(unsigned int) const;
template void BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTHashMapBase<BSTHashMapTraits<float, int, BSTDefaultScatterTable<float, int>>>::Clear(bool);
template void BSTSetBase<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::Clear(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::ClearImpl(bool);
template void BSTScatterTableBase<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::ClearImpl(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::GetNewEntry(BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy> *);
template unsigned int BSTScatterTableDefaultHashPolicy<float>::Hash(float const &) const;
template BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy> * BSTScatterTableKernel<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::HashToEntry(BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::InitializeTable(BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy> *);
template void BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::Notify(RadioManager::PipboyFrequencyDetectionEvent const &);
template void BSTEventSource<RadioManager::PipboyRadioTuningEvent>::Notify(RadioManager::PipboyRadioTuningEvent const &);
template void BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::Notify(RadioManager::PipboyTransmitterDetectionEvent const &);
template float const & BSTScatterTableDefaultKVStorage<float, int>::QKey() const;
template float const & BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTSetBase<BSTSetTraits<float, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template int const & BSTScatterTableDefaultKVStorage<float, int>::QValue() const;
template int const & BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::RegisterSink(BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *);
template void BSTEventSource<RadioManager::PipboyRadioTuningEvent>::RegisterSink(BSTEventSink<RadioManager::PipboyRadioTuningEvent> *);
template void BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::RegisterSink(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *);
template void BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTScatterTableBase<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<float, int, BSTDefaultScatterTable<float, int>>>::Remove(float const &);
template void BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTScatterTableBase<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveImpl(float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<float, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<float, float, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<float>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<float, int>::SetValue(int const &);
template void BSTScatterTableEntry<float, int, BSTScatterTableDefaultKVStorage>::SetValue(int const &);
template void BSTScatterTableEntry<float, float, BSTSetKeyValuePolicy>::SetValue(float const &);
template void BSTSetKeyValuePolicy<float, float>::SetValue(float const &);
template void BSTEventSource<RadioManager::PipboyFrequencyDetectionEvent>::UnregisterSink(BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *);
template void BSTEventSource<RadioManager::PipboyRadioTuningEvent>::UnregisterSink(BSTEventSink<RadioManager::PipboyRadioTuningEvent> *);
template void BSTEventSource<RadioManager::PipboyTransmitterDetectionEvent>::UnregisterSink(BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *);
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *> BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *> BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *> BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *> BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *> BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *> BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent> *, BSTArrayHeapAllocator>::end();
template struct Emit<float (*)(), &std::numeric_limits<float>::infinity>;

#ifdef BETAVERSION
template bool BSTHashMapBase<BSTHashMapTraits<float, int, BSTDefaultScatterTable<float, int>>>::SetAt(float const &, int const &);
#endif
