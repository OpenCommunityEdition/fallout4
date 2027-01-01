// The inline functions and templates of headers that the original's compiler wrote out for BSAudioManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSSoundInfo;
class __declspec(dllexport) BSSoundMessage;
namespace BSAudioUtil { struct __declspec(dllexport) MasterVolumeChangedEvent; }
class __declspec(dllexport) SoundMessageList;
class __declspec(dllexport) SoundMessageStack;
class __declspec(dllexport) BSAudioManager;
class __declspec(dllexport) BSAudio;
class __declspec(dllexport) BSGameSound;
class __declspec(dllexport) BSAudioListener;
class __declspec(dllexport) BSISoundOutputModel;
class __declspec(dllexport) BSAudioDataSrcBase;

#include "bsaudio/bsaudio.h"
#include "bsaudio/bsaudiodatasrc.h"
#include "bsaudio/bsaudiolistener.h"
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bsaudiomanager.local.h"
#include "bsaudio/bsgamesound.h"
#include "bsaudio/bsisoundcategory.h"
#include "bsaudio/bsisounddescriptor.h"
#include "bsaudio/bsisoundoutputmodel.h"
#include "bsaudio/bsmultisound.h"
#include "bsaudio/bssoundinfo.h"
#include "bsaudio/bssoundmessage.h"
#include "bsaudio/bssoundmessagecontainers.h"
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmaputils.h"
#include "bscore/bstlist.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"

template unsigned int BSCRC32::CRC<BSISoundCategory *>(BSISoundCategory *const &, unsigned int);
template unsigned int BSCRC32::CRC<BSISoundCategory *>(BSISoundCategory *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<BSISoundOutputModel const *>(BSISoundOutputModel const *const &, unsigned int);
template unsigned int BSCRC32::CRC<BSISoundOutputModel const *>(BSISoundOutputModel const *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<NiAVObject const *>(NiAVObject const *const &, unsigned int);
template unsigned int BSCRC32::CRC<NiAVObject const *>(NiAVObject const *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<BSISoundCategoryUtils::FadeType>(BSISoundCategoryUtils::FadeType const &, unsigned int);
template unsigned int BSCRC32::CRC<BSISoundCategoryUtils::FadeType>(BSISoundCategoryUtils::FadeType const &, unsigned int, BSIntToType<4>);
template void ClearArray<BSTSmallArray<unsigned int, 2>, BSTArrayHeapAllocator>(BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator> &, bool);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &>(unsigned int, unsigned int, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &);
template void BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::ConstructItems<BSTSmallArray<unsigned int, 2> *const &>(unsigned int, unsigned int, BSTSmallArray<unsigned int, 2> *const &);
template void BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::ConstructItems<BSGameSound *const &>(unsigned int, unsigned int, BSGameSound *const &);
template void BSTArray<BSGameSound *, BSScrapArrayAllocator>::ConstructItems<BSGameSound *const &>(unsigned int, unsigned int, BSGameSound *const &);
template unsigned int Find<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>(BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *> const &);
template unsigned int Find<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>(BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &);
template unsigned int Find<BSTSmallArray<unsigned int, 2> *, ArrayEqualFunctor<BSTSmallArray<unsigned int, 2> *, BSTSmallArray<unsigned int, 2> *>, BSTArrayHeapAllocator, BSTSmallArray<unsigned int, 2> *>(BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator> const &, BSTSmallArray<unsigned int, 2> *const &, unsigned int, ArrayEqualFunctor<BSTSmallArray<unsigned int, 2> *, BSTSmallArray<unsigned int, 2> *> const &);
template unsigned int Find<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator, BSTSmallArray<unsigned int, 2> *>(BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator> const &, BSTSmallArray<unsigned int, 2> *const &);
template BSContainer::ForEachResult BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int, 2>>>(BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int, 2>> &);
template bool BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, BSGameSound *const &, BSGameSound *const &, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSGameSound *const &, BSGameSound *const &, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool IsInArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>, BSTArrayHeapAllocator, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>(BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &, ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *> const &);
template bool IsInArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>(BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator> const &, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &);
template BSGameSound *& RandomElement<BSGameSound *, BSScrapArrayAllocator>(BSTArray<BSGameSound *, BSScrapArrayAllocator> &);
template bool BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSGameSound *const &, BSGameSound *const &, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int, 2>>::ArrayElementDeleter();
template BSScrapArray<BSGameSound *>::BSScrapArray(unsigned int);
template BSScrapArray<BSISoundDescriptor::Resolution>::BSScrapArray();
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::BSTArray(unsigned int);
template BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::BSTArray(BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>> const &);
template BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::BSTArray(unsigned int);
template BSTArray<BSGameSound *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::BSTArrayConstIterator(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const *);
template BSTArrayConstIterator<BSTSmallArray<unsigned int, 2> *>::BSTArrayConstIterator(BSTSmallArray<unsigned int, 2> *const *);
template BSTArrayConstIterator<BSGameSound *>::BSTArrayConstIterator(BSGameSound *const *);
template BSTArrayConstIterator<PendingAudioIO>::BSTArrayConstIterator(PendingAudioIO const *);
template BSTArrayConstIterator<PendingAudioIO>::BSTArrayConstIterator(BSTArrayConstIterator<PendingAudioIO> const &);
template BSTArrayConstIterator<PendingAudioIO>::BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::BSTArrayIterator(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> **);
template BSTArrayIterator<BSTSmallArray<unsigned int, 2> *>::BSTArrayIterator(BSTSmallArray<unsigned int, 2> **);
template BSTArrayIterator<BSGameSound *>::BSTArrayIterator(BSGameSound **);
template BSTArrayIterator<PendingAudioIO>::BSTArrayIterator(PendingAudioIO *);
template BSTArrayIterator<PendingAudioIO>::BSTArrayIterator(BSTArrayIterator<PendingAudioIO> const &);
template BSTArrayIterator<PendingAudioIO>::BSTArrayIterator();
template BSTBTree<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::BSTEventSource();
template BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTList<BSGameSound *, ::BSTListHeapAllocator>::BSTList();
template BSTListConstIterator<BSGameSound *>::BSTListConstIterator(BSTListNode<BSGameSound *> *);
template BSTListConstIterator<BSGameSound *>::BSTListConstIterator(BSTListConstIterator<BSGameSound *> const &);
template BSTListHeapAllocator<BSGameSound *>::BSTListHeapAllocator();
template BSTListIterator<BSGameSound *>::BSTListIterator(BSTListNode<BSGameSound *> *);
template BSTListIterator<BSGameSound *>::BSTListIterator(BSTListIterator<BSGameSound *> const &);
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena();
template BSTScrapSet<BSGameSound *>::BSTScrapSet();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSmallArray<unsigned int, 2>::BSTSmallArray(unsigned int);
template BSTSmallArray<BSGameSound *, 4>::BSTSmallArray(BSTSmallArray<BSGameSound *, 4> const &);
template BSTSmallArray<BSGameSound *, 4>::BSTSmallArray(unsigned int);
template BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(CategoryChangeCrossfade *);
template BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer();
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::PreviousValueInvokedDetect(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template BSTScrapSet<BSGameSound *>::Entry::Entry(BSTScrapSet<BSGameSound *>::Entry const &);
template BSTScrapSet<BSGameSound *>::Entry::Entry();
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::EntryAccum();
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSGameSound **, BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::~BSTArray();
template BSTArray<BSGameSound *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSISoundDescriptor::Resolution, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmallArray<unsigned int, 2> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSGameSound *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<PendingAudioIO>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::~BSTArrayIterator();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2> *>::~BSTArrayIterator();
template BSTArrayIterator<BSGameSound *>::~BSTArrayIterator();
template BSTArrayIterator<PendingAudioIO>::~BSTArrayIterator();
template BSTBTree<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTree();
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy();
template BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTList<BSGameSound *, ::BSTListHeapAllocator>::~BSTList();
template BSTListConstIterator<BSGameSound *>::~BSTListConstIterator();
template BSTListIterator<BSGameSound *>::~BSTListIterator();
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena();
template BSTScrapSet<BSGameSound *>::~BSTScrapSet();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTSmallArray<BSGameSound *, 4>::~BSTSmallArray();
template BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSTScrapSet<BSGameSound *>::Entry::~Entry();
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::~EntryAccum();
template BSTArrayIterator<PendingAudioIO> const & BSTArrayIterator<PendingAudioIO>::operator=(BSTArrayIterator<PendingAudioIO> const &);
template BSTListConstIterator<BSGameSound *> const & BSTListConstIterator<BSGameSound *>::operator=(BSTListConstIterator<BSGameSound *> const &);
template BSTListIterator<BSGameSound *> const & BSTListIterator<BSGameSound *>::operator=(BSTListIterator<BSGameSound *> const &);
template BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator=(CategoryFadeDesc *);
template BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::operator=(CategoryFadeEntry *);
template BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount>::operator=(SyncedSeekInfo *);
template BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator=(VolumeFadeDesc *);
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor> const & BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::PreviousValueInvokedDetect<BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>::operator=(BSGameSound *const &);
template BSTScrapSet<BSGameSound *>::Entry const & BSTScrapSet<BSGameSound *>::Entry::operator=(BSTScrapSet<BSGameSound *>::Entry const &);
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const & BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::operator=(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator=(BSGameSound *const &);
template bool BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator==(CategoryFadeDesc const *) const;
template bool BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::operator==(CategoryFadeEntry const *) const;
template bool BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTSmallArray<unsigned int, 2> *>::operator!=(BSTArrayConstIterator<BSTSmallArray<unsigned int, 2> *> const &) const;
template bool BSTArrayConstIterator<BSGameSound *>::operator!=(BSTArrayConstIterator<BSGameSound *> const &) const;
template bool BSTArrayConstIterator<PendingAudioIO>::operator!=(BSTArrayConstIterator<PendingAudioIO> const &) const;
template bool BSTListConstIterator<BSGameSound *>::operator!=(BSTListConstIterator<BSGameSound *> const &) const;
template bool BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator!=(CategoryFadeDesc const *) const;
template bool BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::operator!=(CategoryFadeEntry const *) const;
template bool BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const & BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTSmallArray<unsigned int, 2> *const & BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSGameSound *& BSTArray<BSGameSound *, BSScrapArrayAllocator>::operator[](unsigned int);
template PendingAudioIO * BSTArrayIterator<PendingAudioIO>::operator->() const;
template BSAudioDataSrcBase * BSTSmartPointer<BSAudioDataSrcBase, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template CategoryChangeCrossfade * BSTSmartPointer<CategoryChangeCrossfade, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template CategoryFadeDesc * BSTSmartPointer<CategoryFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template CategoryFadeEntry * BSTSmartPointer<CategoryFadeEntry, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template SyncedSeekInfo * BSTSmartPointer<SyncedSeekInfo, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template VolumeFadeDesc * BSTSmartPointer<VolumeFadeDesc, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSGameSound *const & BSTArrayConstIterator<BSGameSound *>::operator*() const;
template BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *& BSTArrayIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::operator*() const;
template BSTSmallArray<unsigned int, 2> *& BSTArrayIterator<BSTSmallArray<unsigned int, 2> *>::operator*() const;
template BSGameSound *& BSTArrayIterator<BSGameSound *>::operator*() const;
template BSGameSound *const & BSTListConstIterator<BSGameSound *>::operator*() const;
template BSGameSound *& BSTListIterator<BSGameSound *>::operator*() const;
template BSGameSound *& BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<BSGameSound *> & BSTArrayConstIterator<BSGameSound *>::operator++();
template BSTArrayIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *> & BSTArrayIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::operator++();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2> *> & BSTArrayIterator<BSTSmallArray<unsigned int, 2> *>::operator++();
template BSTArrayIterator<BSGameSound *> & BSTArrayIterator<BSGameSound *>::operator++();
template BSTArrayIterator<PendingAudioIO> & BSTArrayIterator<PendingAudioIO>::operator++();
template BSTListConstIterator<BSGameSound *> & BSTListConstIterator<BSGameSound *>::operator++();
template BSTListIterator<BSGameSound *> & BSTListIterator<BSGameSound *>::operator++();
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BSTSmallArray<unsigned int, 2>>::operator()(BSTSmallArray<unsigned int, 2> *);
template bool ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *>::operator()(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &) const;
template bool ArrayEqualFunctor<BSTSmallArray<unsigned int, 2> *, BSTSmallArray<unsigned int, 2> *>::operator()(BSTSmallArray<unsigned int, 2> *const &, BSTSmallArray<unsigned int, 2> *const &) const;
template BSContainer::ForEachResult BSContainer::HashMapDeleter<unsigned int, BSMultisound *>::operator()(unsigned int const &, BSMultisound *);
template BSContainer::ForEachResult BSContainer::HashMapDeleter<unsigned int, BSSoundInfo *>::operator()(unsigned int const &, BSSoundInfo *);
template BSContainer::ForEachResult BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BSGameSound *const &, BSGameSound *const &);
template unsigned int BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::Add(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *const &);
template unsigned int BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::Add(BSTSmallArray<unsigned int, 2> *const &);
template unsigned int BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::Add(BSGameSound *const &);
template unsigned int BSTArray<BSGameSound *, BSScrapArrayAllocator>::Add(BSGameSound *const &);
template unsigned int BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::Add(PendingAudioIO &&);
template unsigned int BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Add(BSGameSound *const &);
template bool BSTScrapSet<BSGameSound *>::AddElement(BSGameSound *const &);
template void BSTList<BSGameSound *, ::BSTListHeapAllocator>::AddFront(BSTListNode<BSGameSound *> *);
template unsigned int BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::AddUninitialized();
template unsigned int BSTArray<BSGameSound *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum::AdoptNodeEntry(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int);
template BSTListNode<BSGameSound *> * BSTListHeapAllocator<BSGameSound *>::Allocate();
template BSTListIterator<BSGameSound *> BSTList<BSGameSound *, ::BSTListHeapAllocator>::Begin();
template BSTListConstIterator<BSGameSound *> BSTList<BSGameSound *, ::BSTListHeapAllocator>::Begin() const;
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::Clear(bool);
template void BSTArray<BSGameSound *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::Clear(bool);
template void BSTList<BSGameSound *, ::BSTListHeapAllocator>::Clear();
template void BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearImpl(bool);
template void BSTListNode<BSGameSound *>::ConstructT(BSGameSound *const &);
template BSAudio * BSTCreateFactoryManager<BSFixedString, BSAudio, 4>::Create(BSFixedString const &);
template bool BSTList<BSGameSound *, ::BSTListHeapAllocator>::CreateList();
template BSTListNode<BSGameSound *> * BSTList<BSGameSound *, ::BSTListHeapAllocator>::CreateNode(BSGameSound *const &);
template void BSTListHeapAllocator<BSGameSound *>::Deallocate(BSTListNode<BSGameSound *> *);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::DeleteNode(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, bool);
template void BSTCreateFactoryManager<BSFixedString, BSAudio, 4>::Destroy(BSFixedString const &, BSAudio const *);
template void BSTList<BSGameSound *, ::BSTListHeapAllocator>::DestroyList();
template void BSTListNode<BSGameSound *>::DestroyT();
template void BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSGameSound *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMultisoundComponent, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTListIterator<BSGameSound *> BSTList<BSGameSound *, ::BSTListHeapAllocator>::End();
template BSTListConstIterator<BSGameSound *> BSTList<BSGameSound *, ::BSTListHeapAllocator>::End() const;
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::End() const;
template unsigned int const & BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::GetAt(unsigned int) const;
template IBSTCreator<BSAudio> const * BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template unsigned int BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<PendingAudioIO>);
template BSGameSound *const & BSTList<BSGameSound *, ::BSTListHeapAllocator>::GetLast() const;
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::InitialReserve(unsigned int);
template bool BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::InitialReserve(unsigned int);
template bool BSTArray<BSGameSound *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<unsigned int, BSScrapArrayAllocator>::Insert(unsigned int, unsigned int &&);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::MoveToNode(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NewNode();
template void BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::Notify(BSAudioUtil::MasterVolumeChangedEvent const &);
template char const * BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template BSGameSound *const * BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Page const *);
template bool BSTList<BSGameSound *, ::BSTListHeapAllocator>::QEmpty() const;
template bool BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<BSAudio>, 4, ::BSTSingletonImplicit>>::QInstance();
template BSGameSound *const & BSTScrapSet<BSGameSound *>::Entry::QKey() const;
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QLeftEntryNode(unsigned int) const;
template BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node * BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::QRightEntryNode(unsigned int) const;
template unsigned int BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template BSGameSound *const & BSTScrapSet<BSGameSound *>::Entry::QValue() const;
template void BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::RegisterSink(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *);
template void BSTSmartPointerIntrusiveRefCount<CategoryChangeCrossfade>::Release(CategoryChangeCrossfade *);
template void BSTSmartPointerIntrusiveRefCount<CategoryFadeDesc>::Release(CategoryFadeDesc *);
template void BSTSmartPointerIntrusiveRefCount<CategoryFadeEntry>::Release(CategoryFadeEntry *);
template void BSTSmartPointerIntrusiveRefCount<SyncedSeekInfo>::Release(SyncedSeekInfo *);
template void BSTSmartPointerIntrusiveRefCount<VolumeFadeDesc>::Release(VolumeFadeDesc *);
template void BSTList<BSGameSound *, ::BSTListHeapAllocator>::Remove(BSTListNode<BSGameSound *> *);
template BSTListIterator<BSGameSound *> BSTList<BSGameSound *, ::BSTListHeapAllocator>::RemoveAt(BSTListIterator<BSGameSound *>);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template BSTArrayIterator<PendingAudioIO> BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::RemoveFast(BSTArrayIterator<PendingAudioIO>);
template void BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void BSTList<BSGameSound *, ::BSTListHeapAllocator>::RemoveLast();
template void * BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Reserve();
template void BSTScrapSet<BSGameSound *>::Entry::Set(BSGameSound *const &, BSGameSound *const &);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetFromAccum(unsigned int, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::EntryAccum const &);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetLeftEntryNode(unsigned int, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node::SetRightEntryNode(unsigned int, BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *);
template void BSTScrapSet<BSGameSound *>::Entry::SetValue(BSGameSound *const &);
template void BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ShiftRight(BSTBTreePolicy<BSGameSound *, BSGameSound *, BSTScrapSet<BSGameSound *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *, unsigned int, unsigned int);
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::Swap(unsigned int, unsigned int);
template void BSTEventSource<BSAudioUtil::MasterVolumeChangedEvent>::UnregisterSink(BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *);
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::begin();
template BSTArrayIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *> BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2> *> BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSGameSound *> BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::begin();
template BSTArrayConstIterator<BSGameSound *> BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::begin() const;
template BSTArrayIterator<PendingAudioIO> BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::begin();
template BSTListConstIterator<BSGameSound *> BSTList<BSGameSound *, ::BSTListHeapAllocator>::begin() const;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<unsigned int> BSTArray<unsigned int, BSTSmallArrayHeapAllocator<8>>::end();
template BSTArrayIterator<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *> BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTSmallArray<unsigned int, 2> *> BSTArray<BSTSmallArray<unsigned int, 2> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSGameSound *> BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::end();
template BSTArrayConstIterator<BSGameSound *> BSTArray<BSGameSound *, BSTSmallArrayHeapAllocator<32>>::end() const;
template BSTArrayIterator<PendingAudioIO> BSTArray<PendingAudioIO, BSTArrayHeapAllocator>::end();
template BSTListConstIterator<BSGameSound *> BSTList<BSGameSound *, ::BSTListHeapAllocator>::end() const;
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::end() const;
template BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSGameSound *, BSTObjectArenaScrapAlloc, 32>::end() const;
