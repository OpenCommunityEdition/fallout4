// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSProcedureUseMagic;
class __declspec(dllexport) GetObjectbyPackObjTypeFunctor;
class __declspec(dllexport) BGSEquipSlot;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/ai/bgsprocedureusemagic.h"
#include "shared/ai/bgstypeditem.h"
#include "shared/ai/iprocedure.h"
#include "shared/ai/iproceduretreeitem.h"
#include "shared/ai/package.h"
#include "shared/magic/magicitem.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"

template bool BGSObjectInstance::operator==<MagicItem>(MagicItem *) const;
template void BSSwap<int>(int &, int &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetObjectbyPackObjTypeFunctor>(GetObjectbyPackObjTypeFunctor &) const;
template void BGSInventoryList::ForEach<GetObjectbyPackObjTypeFunctor>(GetObjectbyPackObjTypeFunctor &) const;
template bool BGSLoadGameBuffer::LoadFormID<MagicItem>(MagicItem *&);
template AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterCreator(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::AutoRegisterFactory(BSFixedString const &);
template BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::BSTDerivedCreator();
template AutoRegisterCreator<BGSProcedureUseMagic, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterCreator();
template AutoRegisterFactory<BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>::~AutoRegisterFactory();
template BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::~BSTDerivedCreator();
template IProcedure * BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::Create() const;
template void BSTDerivedCreator<BGSProcedureUseMagic, IProcedure>::Destroy(IProcedure const *) const;
template BSFixedString const & BGSTypedItem<BGSProcedureUseMagicExecState, IProcedureTreeExecState>::QType() const;
