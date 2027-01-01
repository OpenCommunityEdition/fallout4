// The inline functions and templates of headers that the original's compiler wrote out for ActorEquipManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace ActorEquipManagerEvent { struct __declspec(dllexport) Event; }
struct __declspec(dllexport) ObjectEquipParams;
class __declspec(dllexport) PlayerCharacter;
class __declspec(dllexport) BGSInventoryEquipSlots;
class __declspec(dllexport) PipboyManager;
class __declspec(dllexport) BGSEquipSlot;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bscore/bstsingleton.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmaterialdb.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/bstexturedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "game/ai/actorequipmanager.h"
#include "game/ai/actorequipmanager.local.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/interface/pipboymanager.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/magic/scrollitem.h"
#include "shared/magic/spellitem.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template bool BGSObjectInstance::operator==<SpellItem>(SpellItem *) const;
template bool BGSObjectInstance::operator!=<TESBoundObject>(TESBoundObject *) const;
template struct EmitConversion<BGSObjectInstance, ScrollItem *>;
template struct EmitConversion<BGSObjectInstance, SpellItem *>;
template void TESObjectREFR::ForEachEquippedItem<UnequipFormTypeFunctor>(UnequipFormTypeFunctor &) const;
template TBO_InstanceData const * ObjectEquipParams::GetInstanceData<BGSObjectInstanceT<TESBoundObject>>(BGSObjectInstanceT<TESBoundObject>);
template bool BGSLoadGameBuffer::LoadFormID<BGSEquipSlot const>(BGSEquipSlot const *&);
template BGSObjectInstanceT<TESBoundObject>::BGSObjectInstanceT(TESBoundObject *, TBO_InstanceData *);
template BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::BSTArrayConstIterator(BSTEventSink<ActorEquipManagerEvent::Event> *const *);
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::BSTArrayIterator(BSTEventSink<ActorEquipManagerEvent::Event> **);
template BGSObjectInstanceT<TESBoundObject>::~BGSObjectInstanceT();
template BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::~BSTArrayIterator();
template bool BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::operator!=(BSTArrayConstIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> const &) const;
template BSTEventSink<ActorEquipManagerEvent::Event> *& BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::operator*() const;
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> & BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *>::operator++();
template void BSTEventSource<ActorEquipManagerEvent::Event>::Notify(ActorEquipManagerEvent::Event const &);
template TESBoundObject::InstanceData const * BGSObjectInstanceT<TESBoundObject>::QInstanceData() const;
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTEventSink<ActorEquipManagerEvent::Event> *> BSTArray<BSTEventSink<ActorEquipManagerEvent::Event> *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<EquippedItem> BSTArray<EquippedItem, BSScrapArrayAllocator>::end() const;
