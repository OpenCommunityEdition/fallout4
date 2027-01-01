// The inline functions and templates of headers that the original's compiler wrote out for ShadowSceneNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bsportal.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadowlight.h"
#include "gamebryo/corelibs/nimain/nitlistbase.h"
#include "gamebryo/corelibs/nimain/nitpointerallocator.h"

template void BSTArray<BSLight *, BSTArrayHeapAllocator>::ConstructItems<BSLight *const &>(unsigned int, unsigned int, BSLight *const &);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::ConstructItems<BSMultiBoundRoom *const &>(unsigned int, unsigned int, BSMultiBoundRoom *const &);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::ConstructItems<BSPortal *const &>(unsigned int, unsigned int, BSPortal *const &);
template unsigned int Find<BSLight *, ArrayEqualFunctor<BSLight *, BSLight *>, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> const &, BSLight *const &, unsigned int, ArrayEqualFunctor<BSLight *, BSLight *> const &);
template unsigned int Find<BSLight *, BSTArrayHeapAllocator, BSLight *>(BSTArray<BSLight *, BSTArrayHeapAllocator> const &, BSLight *const &);
template unsigned int Find<BSPortal *, ArrayEqualFunctor<BSPortal *, BSPortal *>, BSTArrayHeapAllocator, BSPortal *>(BSTArray<BSPortal *, BSTArrayHeapAllocator> const &, BSPortal *const &, unsigned int, ArrayEqualFunctor<BSPortal *, BSPortal *> const &);
template unsigned int Find<BSPortal *, BSTArrayHeapAllocator, BSPortal *>(BSTArray<BSPortal *, BSTArrayHeapAllocator> const &, BSPortal *const &);
template BSMultiBoundRoom *&& std::move<BSMultiBoundRoom *&>(BSMultiBoundRoom *&);
template BSScrapArray<BSMultiBoundRoom *>::BSScrapArray<BSMultiBoundRoom *>();
template BSScrapArray<BSPortal *>::BSScrapArray<BSPortal *>();
template BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>();
template BSTArray<BSPortal *, BSScrapArrayAllocator>::BSTArray<BSPortal *, BSScrapArrayAllocator>();
template BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::BSTArray<BSShadowLight *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSLight *>::BSTArrayConstIterator(BSLight *const *);
template BSTArrayConstIterator<BSShadowLight *>::BSTArrayConstIterator(BSShadowLight *const *);
template BSTArrayIterator<BSLight *>::BSTArrayIterator(BSLight **);
template BSTArrayIterator<BSShadowLight *>::BSTArrayIterator(BSShadowLight **);
template BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::~BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>();
template BSTArray<BSPortal *, BSScrapArrayAllocator>::~BSTArray<BSPortal *, BSScrapArrayAllocator>();
template BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::~BSTArray<BSShadowLight *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<BSLight *>::~BSTArrayConstIterator<BSLight *>();
template BSTArrayConstIterator<BSShadowLight *>::~BSTArrayConstIterator<BSShadowLight *>();
template BSTArrayIterator<BSLight *>::~BSTArrayIterator<BSLight *>();
template BSTArrayIterator<BSShadowLight *>::~BSTArrayIterator<BSShadowLight *>();
template bool BSTArrayConstIterator<BSLight *>::operator!=(BSTArrayConstIterator<BSLight *> const &) const;
template bool BSTArrayConstIterator<BSShadowLight *>::operator!=(BSTArrayConstIterator<BSShadowLight *> const &) const;
template BSLight *const & BSTArray<BSLight *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSMultiBoundNode *const & BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSPortal *const & BSTArray<BSPortal *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSShadowLight *& BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSLight *const & BSTArrayConstIterator<BSLight *>::operator*() const;
template BSLight *& BSTArrayIterator<BSLight *>::operator*() const;
template BSShadowLight *& BSTArrayIterator<BSShadowLight *>::operator*() const;
template BSTArrayConstIterator<BSLight *> & BSTArrayConstIterator<BSLight *>::operator++();
template BSTArrayIterator<BSLight *> & BSTArrayIterator<BSLight *>::operator++();
template BSTArrayIterator<BSShadowLight *> & BSTArrayIterator<BSShadowLight *>::operator++();
template bool ArrayEqualFunctor<BSLight *, BSLight *>::operator()(BSLight *const &, BSLight *const &) const;
template bool ArrayEqualFunctor<BSPortal *, BSPortal *>::operator()(BSPortal *const &, BSPortal *const &) const;
template unsigned int BSTArray<BSLight *, BSTArrayHeapAllocator>::Add(BSLight *const &);
template unsigned int BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Add(BSMultiBoundRoom *&&);
template unsigned int BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Add(BSMultiBoundRoom *const &);
template unsigned int BSTArray<BSPortal *, BSTArrayHeapAllocator>::Add(BSPortal *const &);
template unsigned int BSTArray<BSLight *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSPortal *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPortal *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSMultiBoundRoom *& BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::GetFirst();
template bool NiTListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape *>::IsEmpty() const;
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BSMultiBoundNode *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSMultiBoundRoom *, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSPortal *, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::SetSize(unsigned int);
template BSTArrayIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSShadowLight *> BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSLight *> BSTArray<BSLight *, BSTArrayHeapAllocator>::end() const;
template BSTArrayIterator<BSShadowLight *> BSTArray<BSShadowLight *, BSTArrayHeapAllocator>::end();
