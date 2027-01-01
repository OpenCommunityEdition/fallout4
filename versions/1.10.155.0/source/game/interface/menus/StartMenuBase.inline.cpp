// The inline functions and templates of headers that the original's compiler wrote out for StartMenuBase.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) StartMenuBase;
class __declspec(dllexport) UISaveLoadManager;

#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstglobalevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstoptional.h"
#include "bscore/bstscattertable.h"
#include "bsshader/uishaderfxinfo.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/menus/startmenubase.h"
#include "game/interface/uisaveloadmanager.h"
#include "shared/ai/actorvalue.h"

template void BSTGlobalEvent::Notify<ColorUpdateEvent>(ColorUpdateEvent const &);
template DifficultyLevel && std::move<DifficultyLevel &>(DifficultyLevel &);
template BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *>::BSTArrayConstIterator(BSTEventSink<ColorUpdateEvent> *const *);
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::BSTArrayIterator(BSTEventSink<ColorUpdateEvent> **);
template BSTOptional<DifficultyLevel>::BSTOptional<DifficultyLevel>();
template BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *>::~BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *>();
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::~BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>();
template BSTOptional<DifficultyLevel>::~BSTOptional<DifficultyLevel>();
template bool BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ColorUpdateEvent> *> const &) const;
template BSTEventSink<ColorUpdateEvent> *& BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *> & BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *>::operator++();
template void BSTOptional<DifficultyLevel>::Create(DifficultyLevel &&);
template void BSTEventSource<ColorUpdateEvent>::Notify(ColorUpdateEvent const &);
template void BSTOptional<DifficultyLevel>::OnCreated();
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned __int64, BSFixedString, BSTDefaultScatterTable<unsigned __int64, BSFixedString>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template void BSTOptional<DifficultyLevel>::SetValue(DifficultyLevel &&);
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *> BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTEventSink<ColorUpdateEvent> *> BSTArray<BSTEventSink<ColorUpdateEvent> *, BSTArrayHeapAllocator>::end();
