// The inline functions and templates of headers that the original's compiler wrote out for BGSInventoryItem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSInventoryEquipSlotIndex;
class __declspec(dllexport) BGSInventoryEquipSlots;
class __declspec(dllexport) TESObjectWEAP;
class __declspec(dllexport) BGSLoadFormData;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/misc/bgsinventoryequipslots.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"

template void BSSwap<TESBoundObject *>(TESBoundObject *&, TESBoundObject *&);
template bool BGSLoadGameBuffer::LoadFormID<TESBoundObject>(TESBoundObject *&);
template TESBoundObject *&& std::move<TESBoundObject *&>(TESBoundObject *&);
template BGSEquipSlot const *&& std::move<BGSEquipSlot const *&>(BGSEquipSlot const *&);
template unsigned int BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::Add(BGSEquipSlot const *&&);
template unsigned int BSTArray<BGSEquipSlot const *, BSScrapArrayAllocator>::AddUninitialized();
