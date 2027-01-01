// The inline functions and templates of headers that the original's compiler wrote out for TESSpellList.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/formcomponents/tesspelllist.h"
#include "shared/magic/spellitem.h"
#include "shared/tesforms/gameplay/tesshout.h"
#include "shared/tesforms/objects/teslevspell.h"

template void BSTArray<SpellItem *, BSScrapArrayAllocator>::ConstructItems<SpellItem *const &>(unsigned int, unsigned int, SpellItem *const &);
template void BSTArray<TESLevSpell *, BSScrapArrayAllocator>::ConstructItems<TESLevSpell *const &>(unsigned int, unsigned int, TESLevSpell *const &);
template void BSTArray<TESShout *, BSScrapArrayAllocator>::ConstructItems<TESShout *const &>(unsigned int, unsigned int, TESShout *const &);
template bool BGSLoadGameBuffer::LoadFormID<SpellItem>(SpellItem *&);
template bool BGSLoadGameBuffer::LoadFormID<TESLevSpell>(TESLevSpell *&);
template bool BGSLoadGameBuffer::LoadFormID<TESShout>(TESShout *&);
template BSScrapArray<SpellItem *>::BSScrapArray(unsigned int);
template BSScrapArray<TESLevSpell *>::BSScrapArray(unsigned int);
template BSScrapArray<TESShout *>::BSScrapArray(unsigned int);
template BSTArray<SpellItem *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESLevSpell *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<TESShout *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<SpellItem *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESLevSpell *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<TESShout *, BSScrapArrayAllocator>::~BSTArray();
template SpellItem *& BSTArray<SpellItem *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESLevSpell *& BSTArray<TESLevSpell *, BSScrapArrayAllocator>::operator[](unsigned int);
template TESShout *& BSTArray<TESShout *, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<SpellItem *, BSScrapArrayAllocator>::Add(SpellItem *const &);
template unsigned int BSTArray<TESLevSpell *, BSScrapArrayAllocator>::Add(TESLevSpell *const &);
template unsigned int BSTArray<TESShout *, BSScrapArrayAllocator>::Add(TESShout *const &);
template unsigned int BSTArray<SpellItem *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESLevSpell *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<TESShout *, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<SpellItem *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESLevSpell *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<TESShout *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<SpellItem *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESLevSpell *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<TESShout *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<SpellItem *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESLevSpell *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<TESShout *, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) TESSpellList::SpellData(); }
void EmitCall2(TESSpellList::SpellData *p) { p->TESSpellList::SpellData::~SpellData(); }
#pragma inline_depth()
