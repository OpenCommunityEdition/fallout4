// The inline functions and templates of headers that the original's compiler wrote out for BGSProcedureUseMagic.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSEquipSlot;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "shared/ai/package.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/character/bgsequipslot.h"

template void BSSwap<int>(int &, int &);
template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetObjectbyPackObjTypeFunctor>(GetObjectbyPackObjTypeFunctor &) const;
