// The inline functions and templates of headers that the original's compiler wrote out for ActorEquipManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryEquipSlots;
class __declspec(dllexport) BGSEquipSlot;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/aiprocess.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"

template bool BGSObjectInstance::operator==<SpellItem>(SpellItem *) const;
template bool BGSObjectInstance::operator!=<TESBoundObject>(TESBoundObject *) const;
template bool BGSLoadGameBuffer::LoadFormID<BGSEquipSlot const>(BGSEquipSlot const *&);
template BGSObjectInstanceT<TESBoundObject>::BGSObjectInstanceT(TESBoundObject *, TBO_InstanceData *);
template BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::BSTArrayConstIterator(BSTEventSink<ActorEquipManagerEvent::Event> *const *);
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::BSTArrayIterator(BSTEventSink<ActorEquipManagerEvent::Event> **);
template BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::~BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>();
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::~BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>();
template bool BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> const &) const;
template BSTEventSink<ActorEquipManagerEvent::Event> *& BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> & BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::operator++();
template void BSTEventSource<ActorEquipManagerEvent::Event>::Notify(ActorEquipManagerEvent::Event const &);
template TESBoundObject::InstanceData const * BGSObjectInstanceT<TESBoundObject>::QInstanceData() const;
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::end() const;
