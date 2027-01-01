// The inline functions and templates of headers that the original's compiler wrote out for BGSAudio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSoundCategory;

#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstarrayalg.inl"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "shared/audio/bgsaudio.h"
#include "shared/audio/bgsaudio.local.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/tessound.h"

template BGSSoundDescriptorForm * BSBetaDyncast<BGSSoundDescriptorForm *, TESForm *>(TESForm *);
template TESSound * BSBetaDyncast<TESSound *, TESForm *>(TESForm *);
template void BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::ConstructItems<KeywordStringSearchNode *const &>(unsigned int, unsigned int, KeywordStringSearchNode *const &);
template bool BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::CopyTo<BGSKeyword const *, BSScrapArrayAllocator>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &) const;
template BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<KeywordStringSearchNode *>::BSTArrayConstIterator(KeywordStringSearchNode *const *);
template BSTArrayIterator<KeywordStringSearchNode *>::BSTArrayIterator(KeywordStringSearchNode **);
template BSTSingletonSDM<LooseAudioRegistrar, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<LooseAudioRegistrar, BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>::BSTSingletonSDMOpStaticBuffer();
template BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<KeywordStringSearchNode *>::~BSTArrayConstIterator();
template BSTArrayIterator<KeywordStringSearchNode *>::~BSTArrayIterator();
template BSTEventSink<BSResource::NameFoundEvent>::~BSTEventSink();
template BSTSingletonSDM<LooseAudioRegistrar, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<LooseAudioRegistrar, BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTArrayConstIterator<KeywordStringSearchNode *>::operator!=(BSTArrayConstIterator<KeywordStringSearchNode *> const &) const;
template KeywordStringSearchNode *& BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::operator[](unsigned int);
template KeywordStringSearchNode *const & BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSTTuple<unsigned int, BGSKeyword const *> const & BSTArray<BSTTuple<unsigned int, BGSKeyword const *>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template KeywordStringSearchNode *& BSTArrayIterator<KeywordStringSearchNode *>::operator*() const;
template BSTArrayIterator<KeywordStringSearchNode *> & BSTArrayIterator<KeywordStringSearchNode *>::operator++();
template unsigned int BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::Add(KeywordStringSearchNode *const &);
template unsigned int BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>::Destroy(LooseAudioRegistrar *);
template void BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTSingletonSDM<LooseAudioRegistrar, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<LooseAudioRegistrar, BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>>>::KillSDM();
template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::QAllocSize() const;
template void * BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>::QBuffer();
template LooseAudioRegistrar *& BSTSingletonSDMBase<BSTSDMTraits<LooseAudioRegistrar, BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>>>::QInstancePtr();
template BSTArrayIterator<KeywordStringSearchNode *> BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<KeywordStringSearchNode *> BSTArray<KeywordStringSearchNode *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template LooseAudioRegistrar * BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>::Create();
template void BSTSingletonSDM<LooseAudioRegistrar, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<LooseAudioRegistrar, BSTSingletonSDMOpStaticBuffer<LooseAudioRegistrar>>>::InitSDM();
#endif
