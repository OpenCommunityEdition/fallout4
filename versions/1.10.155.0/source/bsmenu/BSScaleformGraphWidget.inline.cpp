// The inline functions and templates of headers that the original's compiler wrote out for BSScaleformGraphWidget.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSScaleformGraphWidget;
#endif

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
#ifndef BETAVERSION
template BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::BSTArray();
#endif
template BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::BSTArray(unsigned int);
#ifndef BETAVERSION
template BSTArrayConstIterator<BSScaleformGraphWidget::GraphLine>::BSTArrayConstIterator(BSScaleformGraphWidget::GraphLine const *);
#endif
template BSTArrayConstIterator<Scaleform::GFx::Value>::BSTArrayConstIterator(Scaleform::GFx::Value const *);
#ifndef BETAVERSION
template BSTArrayIterator<BSScaleformGraphWidget::GraphLine>::BSTArrayIterator(BSScaleformGraphWidget::GraphLine *);
#endif
#ifndef BETAVERSION
template BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::~BSTArray();
#endif
template BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::~BSTArray();
#ifndef BETAVERSION
template BSTArrayConstIterator<BSScaleformGraphWidget::GraphLine>::~BSTArrayConstIterator();
#endif
template BSTArrayConstIterator<Scaleform::GFx::Value>::~BSTArrayConstIterator();
#ifndef BETAVERSION
template BSTArrayIterator<BSScaleformGraphWidget::GraphLine>::~BSTArrayIterator();
#endif
#ifndef BETAVERSION
template bool BSTArrayConstIterator<BSScaleformGraphWidget::GraphLine>::operator!=(BSTArrayConstIterator<BSScaleformGraphWidget::GraphLine> const &) const;
#endif
template bool BSTArrayConstIterator<Scaleform::GFx::Value>::operator!=(BSTArrayConstIterator<Scaleform::GFx::Value> const &) const;
#ifndef BETAVERSION
template BSScaleformGraphWidget::GraphLine & BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::operator[](unsigned int);
#endif
template Scaleform::GFx::Value const & BSTArrayConstIterator<Scaleform::GFx::Value>::operator*() const;
#ifndef BETAVERSION
template BSScaleformGraphWidget::GraphLine & BSTArrayIterator<BSScaleformGraphWidget::GraphLine>::operator*() const;
#endif
template BSTArrayConstIterator<Scaleform::GFx::Value> & BSTArrayConstIterator<Scaleform::GFx::Value>::operator++();
#ifndef BETAVERSION
template BSTArrayIterator<BSScaleformGraphWidget::GraphLine> & BSTArrayIterator<BSScaleformGraphWidget::GraphLine>::operator++();
#endif
#ifndef BETAVERSION
template unsigned int BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::AddUninitialized();
#endif
template unsigned int BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::AddUninitialized();
#ifndef BETAVERSION
template void BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::Clear(bool);
#endif
template void BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::Clear(bool);
#ifndef BETAVERSION
template void BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
#endif
template void BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::begin() const;
#ifndef BETAVERSION
template BSTArrayIterator<BSScaleformGraphWidget::GraphLine> BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::begin();
#endif
template BSTArrayConstIterator<Scaleform::GFx::Value> BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BSTPoint2<float, BSTPointDefaultOps<float>>> BSTArray<BSTPoint2<float, BSTPointDefaultOps<float>>, BSScrapArrayAllocator>::end() const;
#ifndef BETAVERSION
template BSTArrayIterator<BSScaleformGraphWidget::GraphLine> BSTArray<BSScaleformGraphWidget::GraphLine, BSTArrayHeapAllocator>::end();
#endif
template BSTArrayConstIterator<Scaleform::GFx::Value> BSTArray<Scaleform::GFx::Value, BSTArrayHeapAllocator>::end() const;
#endif
