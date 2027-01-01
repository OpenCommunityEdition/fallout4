// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/tesobject.h"

template bool BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount>::operator==<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount>::operator!=<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BGSInventoryItem::Stack, BSTSmartPointerIntrusiveRefCount> const &) const;
template void BSSwap<TESBoundObject *>(TESBoundObject *&, TESBoundObject *&);
template void BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator>::ConstructItems<BSTEventSink<BGSInventoryItemEvent::Event> *const &>(unsigned int, unsigned int, BSTEventSink<BGSInventoryItemEvent::Event> *const &);
template unsigned int Find<BSTEventSink<BGSInventoryItemEvent::Event> *, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &, unsigned int, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *> const &);
template unsigned int Find<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &);
template bool IsInArray<BSTEventSink<BGSInventoryItemEvent::Event> *, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *>, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &, ArrayEqualFunctor<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTEventSink<BGSInventoryItemEvent::Event> *> const &);
template bool IsInArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator, BSTEventSink<BGSInventoryItemEvent::Event> *>(BSTArray<BSTEventSink<BGSInventoryItemEvent::Event> *, BSTArrayHeapAllocator> const &, BSTEventSink<BGSInventoryItemEvent::Event> *const &);
template bool BGSLoadGameBuffer::LoadFormID<TESBoundObject>(TESBoundObject *&);
template TESBoundObject *&& std::move<TESBoundObject *&>(TESBoundObject *&);
