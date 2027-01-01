// The inline functions and templates of headers that the original's compiler wrote out for LevelUpMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSPerk;
class __declspec(dllexport) UIMessage;

#include "bscore/bstarray.h"
#include "bscore/bstevent.h"
#include "bsmenu/uimessage.h"
#include "game/interface/menus/levelupmenu.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/character/bgsperk.h"

template BGSPerk * BSBetaDyncast<BGSPerk *, TESForm *>(TESForm *);
template void BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::ConstructItems<BGSPerk const *const &>(unsigned int, unsigned int, BGSPerk const *const &);
template void TESDataHandler::ForEachFormOfType<PerkAccumulatorFunc>(ENUM_FORM_ID, PerkAccumulatorFunc &);
template unsigned int SortedFind<BGSPerk const *, BSTArrayHeapAllocator>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> const &, BGSPerk const *const &);
template unsigned int SortedInsert<BGSPerk const *, BSTArrayHeapAllocator>(BSTArray<BGSPerk const *, BSTArrayHeapAllocator> &, BGSPerk const *const &);
template BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::BSTArray<BGSPerk const *, BSTArrayHeapAllocator>();
template BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::~BSTArray<BGSPerk const *, BSTArrayHeapAllocator>();
template BSTEventSink<PerkAdded::Event>::~BSTEventSink<PerkAdded::Event>();
template BGSPerk const *const & BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::Insert(unsigned int, BGSPerk const *const &);
template bool BSTArray<BGSPerk const *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
