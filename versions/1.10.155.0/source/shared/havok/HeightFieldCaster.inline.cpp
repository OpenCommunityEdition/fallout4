// The inline functions and templates of headers that the original's compiler wrote out for HeightFieldCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template unsigned int BSCRC32::CRC<int>(int const &, unsigned int);
template unsigned int BSCRC32::CRC<int>(int const &, unsigned int, BSIntToType<4>);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int, BSIntToType<8>);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
