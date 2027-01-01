// The inline functions and templates of headers that the original's compiler wrote out for BSScaleformGraphWidget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "scaleform/gfx/gfx_player.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::Add<float>(float);
template void BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::ConstructItems<float>(unsigned int, unsigned int, float);
template BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<Scaleform::GFx::Value>::BSTArrayConstIterator(Scaleform::GFx::Value const *);
template BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<Scaleform::GFx::Value>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<Scaleform::GFx::Value>::operator!=(BSTArrayConstIterator<Scaleform::GFx::Value> const &) const;
template Scaleform::GFx::Value const & BSTArrayConstIterator<Scaleform::GFx::Value>::operator*() const;
template BSTArrayConstIterator<Scaleform::GFx::Value> & BSTArrayConstIterator<Scaleform::GFx::Value>::operator++();
template unsigned int BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<Scaleform::GFx::Value> BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::end() const;
template BSTArrayConstIterator<Scaleform::GFx::Value> BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::end() const;
#endif
