// The inline functions and templates of headers that the original's compiler wrote out for BSXAudio2GameSound.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSXAudio2DataSrc;
namespace RiffFile { struct __declspec(dllexport) RiffMetaData; }
class __declspec(dllexport) BSXAudio2StreamState;
class __declspec(dllexport) BSXAudio2GameSound;

#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsiaudioeffect.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/xaudio2/bsxaudio2audioeffect.h"
#include "bsaudio/xaudio2/bsxaudio2datasrc.h"
#include "bsaudio/xaudio2/bsxaudio2gamesound.h"
#include "bsaudio/xaudio2/rifffileutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstsmallarray.h"
#include "bsresource/bsresourceid.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<float>(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, float &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, float const &)>(void (&)(unsigned int const &, float const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, float const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, float const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template BSIAudioEffectParameters const *& std::forward<BSIAudioEffectParameters const *&>(BSIAudioEffectParameters const *&);
template BSScrapArray<BSXAudio2DataSrc::StreamPacket *>::BSScrapArray();
template BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSXAudio2DataSrc::StreamPacket *>::BSTArrayConstIterator(BSXAudio2DataSrc::StreamPacket *const *);
template BSTArrayIterator<BSXAudio2DataSrc::StreamPacket *>::BSTArrayIterator(BSXAudio2DataSrc::StreamPacket **);
template BSTArrayIterator<BSAudioMonitor::Request>::BSTArrayIterator(BSAudioMonitor::Request *);
template BSTDefaultScrapScatterTable<unsigned int, float>::BSTDefaultScrapScatterTable(unsigned int);
template BSTEventSink<BSXAudio2StreamEvent>::BSTEventSink();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::BSTHashMapBase(unsigned int);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase(unsigned int);
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel(unsigned int);
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, float>::BSTScrapHashMap(unsigned int);
template BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSCXAPOWrapper **, BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSXAudio2DataSrc::StreamPacket *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSXAudio2DataSrc::StreamPacket *>::~BSTArrayIterator();
template BSTArrayIterator<BSAudioMonitor::Request>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<unsigned int, float>::~BSTDefaultScrapScatterTable();
template BSTEventSink<BSXAudio2StreamEvent>::~BSTEventSink();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::~BSTHashMapBase();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableScrapAllocator();
template BSTScrapHashMap<unsigned int, float>::~BSTScrapHashMap();
template BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSXAudio2StreamState *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(float const &);
template bool BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSXAudio2StreamState const *) const;
template bool BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSXAudio2DataSrc::StreamPacket *>::operator!=(BSTArrayConstIterator<BSXAudio2DataSrc::StreamPacket *> const &) const;
template bool BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSXAudio2StreamState const *) const;
template bool BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSXAudio2DataSrc::StreamPacket *& BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::operator[](unsigned int);
template BSXAudio2StreamState * BSTSmartPointer<BSXAudio2StreamState, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSXAudio2DataSrc::StreamPacket *& BSTArrayIterator<BSXAudio2DataSrc::StreamPacket *>::operator*() const;
template BSAudioMonitor::Request & BSTArrayIterator<BSAudioMonitor::Request>::operator*() const;
template BSCXAPOWrapper *& BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSISoundOutputModel::BSAttenuationCurvePoint & BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayIterator<BSXAudio2DataSrc::StreamPacket *> & BSTArrayIterator<BSXAudio2DataSrc::StreamPacket *>::operator++();
template BSTArrayIterator<BSAudioMonitor::Request> & BSTArrayIterator<BSAudioMonitor::Request>::operator++();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSXAudio2StreamState * BSTSmartPointerIntrusiveRefCount<BSXAudio2StreamState>::Acquire(BSXAudio2StreamState *);
template unsigned int BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Add(BSCXAPOWrapper *const &);
template BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, float const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *);
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::End() const;
template bool BSAudioDataSrc<BSXAudio2DataSrc>::FinishAsyncOpen();
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::GetAt(unsigned int const &, float &) const;
template BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, float &) const;
template BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *);
template BSAudioDataSrcBase * BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::GetPtr() const;
template struct Emit<float (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetReverbSendLevel>;
template struct Emit<bool (BSISoundOutputModel::*)(unsigned int) const, &BSISoundOutputModel::GetSupportsMonitor>;
template struct Emit<bool (BSISoundOutputModel::*)() const, &BSISoundOutputModel::GetUseDoppler>;
template BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *);
template struct Emit<bool (BSGameSound::*)() const, &BSGameSound::IsEnvelopeLoop>;
template struct Emit<bool (BSGameSound::*)() const, &BSGameSound::IsInDecay>;
template struct Emit<bool (BSGameSound::*)() const, &BSGameSound::IsMusic>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, float const &);
template char const * BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSCXAPOWrapper *const * BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template struct Emit<bool (BSXAudio2DataSrc::StreamPacket::*)(unsigned int) const, &BSXAudio2DataSrc::StreamPacket::QContainsByte>;
template struct Emit<const char * (BSGameSound::*)() const, &BSGameSound::QDebugIDCString>;
template bool BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template struct Emit<bool (BSXAudio2DataSrc::StreamPacket::*)() const, &BSXAudio2DataSrc::StreamPacket::QLastPacket>;
template struct Emit<unsigned __int64 (BSGameSound::*)() const, &BSGameSound::QLastPositionSetTime>;
template struct Emit<bool (BSGameSound::*)() const, &BSGameSound::QProtectedOutput>;
template unsigned int BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template bool BSAudioDataSrc<BSXAudio2DataSrc>::QueuedSyncOpen(BSResource::ID const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTSmartPointerIntrusiveRefCount<BSXAudio2StreamState>::Release(BSXAudio2StreamState *);
template void BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::RoundUp(unsigned int);
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetAsyncOpening>;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, float, BSTDefaultScrapScatterTable<unsigned int, float>>>::SetAt(unsigned int const &, float const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, float const &);
template struct Emit<void (BSGameSound::*)(float), &BSGameSound::SetDistanceToListener>;
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetIsInDecay>;
template struct Emit<void (BSGameSound::*)(unsigned __int64), &BSGameSound::SetLastPositionSetTime>;
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetPositionSet>;
template struct Emit<void (BSGameSound::*)(bool), &BSGameSound::SetStreamInUse>;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, float, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<unsigned int, float, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template bool BSAudioDataSrc<BSXAudio2DataSrc>::StartAsyncOpen(BSResource::ID const &);
template bool BSAudioDataSrc<BSXAudio2DataSrc>::TestAsyncOpenReady();
template BSTArrayIterator<BSXAudio2DataSrc::StreamPacket *> BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSAudioMonitor::Request> BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::begin();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSXAudio2DataSrc::StreamPacket *> BSTArray<BSXAudio2DataSrc::StreamPacket *, BSScrapArrayAllocator>::end();
template BSTArrayIterator<BSAudioMonitor::Request> BSTArray<BSAudioMonitor::Request, BSTSmallArrayHeapAllocator<24>>::end();
template BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSISoundOutputModel::BSAttenuationCurvePoint, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template void BSTObjectArena<BSCXAPOWrapper *, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool);
#endif
