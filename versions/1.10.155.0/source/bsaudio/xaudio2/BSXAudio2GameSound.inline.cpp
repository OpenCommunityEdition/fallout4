// The inline functions and templates of headers that the original's compiler wrote out for BSXAudio2GameSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace RiffFile { struct __declspec(dllexport) RiffMetaData; }

#include "bsaudio/bsaudio.h"
#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/xaudio2/bsxaudio2audioeffect.h"
#include "bsaudio/xaudio2/rifffileutils.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsmallarray.h"

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<float>(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, float &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, float const &)>(void (&)(unsigned int const &, float const &), bool);
template BSIAudioEffectParameters const *& std::forward<BSIAudioEffectParameters const *&>(BSIAudioEffectParameters const *&);
template BSTArrayIterator<BSAudioMonitor::Request>::BSTArrayIterator(BSAudioMonitor::Request *);
template BSTDefaultScrapScatterTable<unsigned int, float>::BSTDefaultScrapScatterTable(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<unsigned int, float>::BSTScrapHashMap(unsigned int);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSCXAPOWrapper **, BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArrayIterator<BSAudioMonitor::Request>::~BSTArrayIterator<BSAudioMonitor::Request>();
template BSTDefaultScrapScatterTable<unsigned int, float>::~BSTDefaultScrapScatterTable<unsigned int, float>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>();
template BSTScrapHashMap<unsigned int, float>::~BSTScrapHashMap<unsigned int, float>();
template bool BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSAudioMonitor::Request & BSTArrayIterator<BSAudioMonitor::Request>::operator*() const;
template BSCXAPOWrapper *& BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSISoundOutputModel::BSAttenuationCurvePoint & BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSAudioMonitor::Request> & BSTArrayIterator<BSAudioMonitor::Request>::operator++();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Add(BSCXAPOWrapper *const &);
template BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> *, unsigned int const &, float const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> *);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::GetAt(unsigned int const &, float &) const;
template BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, float &) const;
template BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, float const &);
template char const * BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSCXAPOWrapper *const * BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::SetAt(unsigned int const &, float const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, float const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template BSTArrayIterator<BSAudioMonitor::Request> BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::begin();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSAudioMonitor::Request> BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::end();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::end() const;
