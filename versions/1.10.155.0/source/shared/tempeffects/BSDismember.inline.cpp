// The inline functions and templates of headers that the original's compiler wrote out for BSDismember.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstalignedheaparrayallocator.h"
#include "bscore/bstarray.h"
#include "bscore/bstbtree.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscrapset.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bsmain/bssubindextrishape.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/havok/havokstream.h"
#include "shared/tempeffects/bsdismember.h"
#include "shared/tempeffects/bsdismember.local.h"

template unsigned int BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::Add<BSSubIndexTriShape *>(BSSubIndexTriShape *);
template unsigned int BSTObjectArena<NiPointer<NiAVObject>, BSTObjectArenaHeapAlloc, 16>::Add<NiAVObject *>(NiAVObject *);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, unsigned int, BSDismember::BoneMapEntry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearNode<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node **, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template void BSTArray<BSDismember::DismemberCSData *, BSTArrayHeapAllocator>::ConstructItems<BSDismember::DismemberCSData *const &>(unsigned int, unsigned int, BSDismember::DismemberCSData *const &);
template void BSTArray<NiNode *, BSScrapArrayAllocator>::ConstructItems<NiNode *const &>(unsigned int, unsigned int, NiNode *const &);
template void BSTArray<BSDismember::SeveredLimbData, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<BSDismember::SeveredLimbData const &>(unsigned int, unsigned int, BSDismember::SeveredLimbData const &);
template void BSTArray<NiPointer<BSSubIndexTriShape>, BSTArrayHeapAllocator>::ConstructItems<BSSubIndexTriShape *>(unsigned int, unsigned int, BSSubIndexTriShape *);
template void BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTObjectArenaHeapAlloc, 16>(BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaHeapAlloc, 16> &) const;
template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntry<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node *&, NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
template bool BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::InsertEntryAtRoot<BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(NiPointer<bhkNPCollisionObject> const &, NiPointer<bhkNPCollisionObject> const &, BSTBTreePolicy<NiPointer<bhkNPCollisionObject>, NiPointer<bhkNPCollisionObject>, BSTScrapSet<NiPointer<bhkNPCollisionObject>>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &, bool);
