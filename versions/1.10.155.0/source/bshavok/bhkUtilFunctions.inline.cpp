// The inline functions and templates of headers that the original's compiler wrote out for bhkUtilFunctions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <xmmintrin.h>
#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bshavok/bhkphysicssystem.h"
#include "bshavok/bhkutilfunctions.h"
#include "bshavok/bhkutilfunctions.local.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpshapeinstance.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"

__m128 (*phkMath_quadReciprocal)(const __m128 &) = &hkMath::quadReciprocal;
__m128 (*phkMath_quadReciprocalSquareRoot)(const __m128 &) = &hkMath::quadReciprocalSquareRoot;
__m128 (*phkMath_quadFabs)(const __m128 &) = &hkMath::quadFabs;
template unsigned int AddUnique<bhkPhysicsSystem *, BSScrapArrayAllocator>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> &, bhkPhysicsSystem *const &);
template unsigned int BSCRC32::CRC<MaterialData>(MaterialData const &, unsigned int);
template unsigned int BSCRC32::CRC<MaterialData>(MaterialData const &, unsigned int, BSIntToType<8>);
template void BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::ConstructItems<bhkPhysicsSystem *const &>(unsigned int, unsigned int, bhkPhysicsSystem *const &);
template void BSTArray<AVLevel, BSScrapArrayAllocator>::ConstructItems<AVLevel const &>(unsigned int, unsigned int, AVLevel const &);
template unsigned int Find<bhkPhysicsSystem *, ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *>, BSScrapArrayAllocator, bhkPhysicsSystem *>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> const &, bhkPhysicsSystem *const &, unsigned int, ArrayEqualFunctor<bhkPhysicsSystem *, bhkPhysicsSystem *> const &);
template unsigned int Find<bhkPhysicsSystem *, BSScrapArrayAllocator, bhkPhysicsSystem *>(BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator> const &, bhkPhysicsSystem *const &);
template hknpShapeInstance const * hkAddByteOffsetConst<hknpShapeInstance>(hknpShapeInstance const *, __int64);
template hknpBody const *&& std::move<hknpBody const *&>(hknpBody const *&);
template BSScrapArray<bhkPhysicsSystem *>::BSScrapArray(unsigned int);
template BSScrapArray<AVLevel>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<AVLevel, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArrayConstIterator<bhkPhysicsSystem *>::BSTArrayConstIterator(bhkPhysicsSystem *const *);
template BSTArrayIterator<bhkPhysicsSystem *>::BSTArrayIterator(bhkPhysicsSystem **);
template BSTBTree<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree();
template BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy();
template BSTDefaultScrapScatterTable<MaterialData, unsigned short>::BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<MaterialData, unsigned short, BSTDefaultScrapScatterTable<MaterialData, unsigned short>>>::BSTHashMapBase();
template BSTHashMapBase<BSTHashMapTraits<hknpBodyId, hknpBodyId, BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase();
template BSTScrapHashMap<MaterialData, unsigned short>::BSTScrapHashMap();
template BSTScrapSet<hknpBodyId>::BSTScrapSet();
template BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<hknpBody const *, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<AVLevel, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<bhkPhysicsSystem *>::~BSTArrayConstIterator();
template BSTArrayIterator<bhkPhysicsSystem *>::~BSTArrayIterator();
template BSTDefaultScrapScatterTable<MaterialData, unsigned short>::~BSTDefaultScrapScatterTable();
template BSTHashMapBase<BSTHashMapTraits<MaterialData, unsigned short, BSTDefaultScrapScatterTable<MaterialData, unsigned short>>>::~BSTHashMapBase();
template BSTScrapHashMap<MaterialData, unsigned short>::~BSTScrapHashMap();
template bool BSTArrayConstIterator<bhkPhysicsSystem *>::operator!=(BSTArrayConstIterator<bhkPhysicsSystem *> const &) const;
template bhkPhysicsSystem *const & BSTArray<bhkPhysicsSystem *, BSScrapArrayAllocator>::operator[](unsigned int) const;
