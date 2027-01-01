// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) GetObjectbyPackObjTypeFunctor;
class __declspec(dllexport) BGSEquipSlot;

#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/package.h"
#include "shared/magic/magicitem.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

template bool BGSObjectInstance::operator==<MagicItem>(MagicItem *) const;
template void BSSwap<int>(int &, int &);
template bool BGSLoadGameBuffer::LoadFormID<MagicItem>(MagicItem *&);
