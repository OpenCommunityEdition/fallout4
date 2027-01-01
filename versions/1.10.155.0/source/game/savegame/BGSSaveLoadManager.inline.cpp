// The inline functions and templates of headers that the original's compiler wrote out for BGSSaveLoadManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bstoptional.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstvalueevent.h"
#include "bsscript/bsscriptboundscript.h"
#include "game/gameenums.h"
#include "game/interface/hud/hudevents.h"
#include "game/interface/uiblurmanager.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/commandstream/hkcommandstream.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "shared/tesforms/world/bgslocation.h"

template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSLocation *>(BGSLocation *const &, unsigned int, BSIntToType<8>);
template void BSTGlobalEvent::Notify<EndLoadGameEvent>(EndLoadGameEvent const &);
template void BSTGlobalEvent::Notify<SaveLoadMessageTypeEvent>(SaveLoadMessageTypeEvent const &);
template BSScrapArray<BSStringT<char, -1, DynamicMemoryManagementPol>>::BSScrapArray(unsigned int);
template BSScrapArray<BSScript::MergedBoundScript>::BSScrapArray<BSScript::MergedBoundScript>();
template BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>::BSTArray<BSScript::MergedBoundScript, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayConstIterator(BSTEventSink<EndLoadGameEvent> *const *);
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayConstIterator(BSTEventSink<SaveLoadMessageTypeEvent> *const *);
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::BSTArrayIterator(BSTEventSink<EndLoadGameEvent> **);
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::BSTArrayIterator(BSTEventSink<SaveLoadMessageTypeEvent> **);
template BSTOptional<SaveLoadMessageType>::BSTOptional(SaveLoadMessageType const &);
template BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::BSTSetKeyValuePolicy(BGSLocation *const &, BGSLocation *const &);
template BSTValueEvent<SaveLoadMessageType>::BSTValueEvent(SaveLoadMessageType const &);
template hkEnum<hkCommand::PrimaryType, unsigned char>::hkEnum<hkCommand::PrimaryType, unsigned char>();
template BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>();
template BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>();
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::~BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::~BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>();
template BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::~BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>();
template BSTValueEvent<SaveLoadMessageType>::~BSTValueEvent<SaveLoadMessageType>();
template void hkEnum<hkCommand::PrimaryType, unsigned char>::operator=(hkCommand::PrimaryType);
template bool BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<EndLoadGameEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> const &) const;
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTEventSink<EndLoadGameEvent> *& BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::operator*() const;
template BSTEventSink<SaveLoadMessageTypeEvent> *& BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> & BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *>::operator++();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> & BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *>::operator++();
template BSStringT<char, -1, DynamicMemoryManagementPol> & BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::GetLast();
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
template void BSTEventSource<EndLoadGameEvent>::Notify(EndLoadGameEvent const &);
template void BSTEventSource<SaveLoadMessageTypeEvent>::Notify(SaveLoadMessageTypeEvent const &);
template UIBlurManager & BSTSingletonSDM<UIBlurManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template UIBlurManager & BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::QInstance();
template UIBlurManager *& BSTSingletonSDMBase<BSTSDMTraits<UIBlurManager, BSTSingletonSDMOpStaticBuffer<UIBlurManager>>>::QInstancePtr();
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QKey() const;
template BGSLocation *const & BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::QValue() const;
template void BSTSetKeyValuePolicy<BGSLocation *, BGSLocation *>::SetValue(BGSLocation *const &);
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> BSTArray<BSTEventSink<SaveLoadMessageTypeEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<EndLoadGameEvent> *> BSTArray<BSTEventSink<EndLoadGameEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTEventSink<SaveLoadMessageTypeEvent> *> BSTArray<BSTEventSink<SaveLoadMessageTypeEvent> *, BSTArrayHeapAllocator>::end();
template hknpBodyId const * hkArrayBase<hknpBodyId>::end() const;
