// The inline functions and templates of headers that the original's compiler wrote out for BSAnimationSystemUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsanimationsystemutils.local.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"

template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::CopyTo<BSTObjectArenaHeapAlloc, 32>(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32> &) const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::BSTObjectArena();
template BSTSingletonSDM<AnimationFileListener, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationFileListener, BSTSingletonSDMOpStaticBuffer<AnimationFileListener>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AnimationFileListener>::BSTSingletonSDMOpStaticBuffer();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::Iterator(SubgraphIdentifier *, BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page *);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::Iterator(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator const &);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page::Page(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page **&);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::~BSTObjectArena();
template BSTSingletonSDM<AnimationFileListener, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationFileListener, BSTSingletonSDMOpStaticBuffer<AnimationFileListener>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<AnimationFileListener>::~BSTSingletonSDMOpStaticBuffer();
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::operator==(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::operator!=(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator const &) const;
template SubgraphIdentifier & BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator & BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Add(SubgraphIdentifier const &);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Begin() const;
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Clear(bool);
template AnimationFileListener * BSTSingletonSDMOpStaticBuffer<AnimationFileListener>::Create();
template void BSTSingletonSDMOpStaticBuffer<AnimationFileListener>::Destroy(AnimationFileListener *);
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::End() const;
template void BSTSingletonSDM<AnimationFileListener, ::BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationFileListener, BSTSingletonSDMOpStaticBuffer<AnimationFileListener>>>::InitSDM();
template void BSTSingletonSDM<AnimationFileListener, ::BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationFileListener, BSTSingletonSDMOpStaticBuffer<AnimationFileListener>>>::KillSDM();
template char const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::PageEnd(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page const *);
template SubgraphIdentifier const * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::PageEndT(BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Page const *);
template void * BSTSingletonSDMOpStaticBuffer<AnimationFileListener>::QBuffer();
template bool BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::QEmpty() const;
template AnimationFileListener & BSTSingletonSDM<AnimationFileListener, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template AnimationFileListener & BSTSingletonSDMBase<BSTSDMTraits<AnimationFileListener, BSTSingletonSDMOpStaticBuffer<AnimationFileListener>>>::QInstance();
template AnimationFileListener *& BSTSingletonSDMBase<BSTSDMTraits<AnimationFileListener, BSTSingletonSDMOpStaticBuffer<AnimationFileListener>>>::QInstancePtr();
template unsigned int BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::QSize() const;
template void BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Reserve();
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::begin() const;
template BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::Iterator BSTObjectArena<SubgraphIdentifier, BSTObjectArenaHeapAlloc, 32>::end() const;
