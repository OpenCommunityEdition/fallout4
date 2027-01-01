// The inline functions and templates of headers that the original's compiler wrote out for HeightFieldCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bscoretypes.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include <xmmintrin.h>
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#endif

template unsigned int BSCRC32::CRC<int>(int const &, unsigned int);
template unsigned int BSCRC32::CRC<int>(int const &, unsigned int, BSIntToType<4>);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectREFR *>(TESObjectREFR *const &, unsigned int, BSIntToType<8>);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int);
template unsigned int BSCRC32::CRC<TESObjectCELL const *>(TESObjectCELL const *const &, unsigned int, BSIntToType<8>);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);

#ifdef BETAVERSION
__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, TESObjectREFR *const &, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESObjectREFR *const &, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template bool BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SetAtImpl<BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(TESObjectREFR *const &, TESObjectREFR *const &, BSTBTreePolicy<TESObjectREFR *, TESObjectREFR *, BSTScrapSet<TESObjectREFR *>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template unsigned int hkVector4f::allEqual<3>(hkVector4f const &, hkSimdFloat32 const &) const;
#endif
