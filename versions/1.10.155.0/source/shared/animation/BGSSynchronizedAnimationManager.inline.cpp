// The inline functions and templates of headers that the original's compiler wrote out for BGSSynchronizedAnimationManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ISynchronizedAnimationSingleton;

#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "havok/source/behavior/behavior/generator/clip/isynchronizedanimationsingleton.h"

template unsigned int BSCRC32::CRC<SubgraphIdentifier>(SubgraphIdentifier const &, unsigned int);
template unsigned int BSCRC32::CRC<SubgraphIdentifier>(SubgraphIdentifier const &, unsigned int, BSIntToType<8>);
template SubgraphIdentifier && std::move<SubgraphIdentifier &>(SubgraphIdentifier &);
template BSTObjectArenaHeapAlignAlloc<16>::BSTObjectArenaHeapAlignAlloc<16>();
template BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>::BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>();
template BSTObjectArenaHeapAlignAlloc<16>::~BSTObjectArenaHeapAlignAlloc<16>();
template BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>::~BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>();
template void * BSTObjectArenaHeapAlignAlloc<16>::Allocate(unsigned int) const;
template void BSTObjectArenaHeapAlignAlloc<16>::Deallocate(void *) const;
template unsigned int BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>::Hash(SubgraphIdentifier const &) const;
