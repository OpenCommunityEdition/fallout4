// The inline functions and templates of headers that the original's compiler wrote out for HeightFieldCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/collide/query/dispatcher/hknpcollisionquerydispatcher.h"
#include "shared/havok/heightfieldcaster.local.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template unsigned int BSCRC32::CRC<int>(int const &, unsigned int);
template unsigned int BSCRC32::CRC<int>(int const &, unsigned int, BSIntToType<4>);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int, BSIntToType<8>);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
