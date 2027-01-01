// The inline functions and templates of headers that the original's compiler wrote out for IDeferredDeleter.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/ideferreddeleter.h"

template unsigned int Find<IGCQueue *, ArrayEqualFunctor<IGCQueue *, IGCQueue *>, BSTArrayHeapAllocator, IGCQueue *>(BSTArray<IGCQueue *, BSTArrayHeapAllocator> const &, IGCQueue *const &, unsigned int, ArrayEqualFunctor<IGCQueue *, IGCQueue *> const &);
template bool RemoveFirstEqualFast<IGCQueue *, ArrayEqualFunctor<IGCQueue *, IGCQueue *>, BSTArrayHeapAllocator, IGCQueue *>(BSTArray<IGCQueue *, BSTArrayHeapAllocator> &, IGCQueue *const &, ArrayEqualFunctor<IGCQueue *, IGCQueue *> const &);
template bool RemoveFirstEqualFast<IGCQueue *, BSTArrayHeapAllocator, IGCQueue *>(BSTArray<IGCQueue *, BSTArrayHeapAllocator> &, IGCQueue *const &);
template IGCQueue *&& std::move<IGCQueue *&>(IGCQueue *&);
template IGCQueue *const & BSTArray<IGCQueue *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<IGCQueue *, IGCQueue *>::operator()(IGCQueue *const &, IGCQueue *const &) const;
template unsigned int BSTArray<IGCQueue *, BSTArrayHeapAllocator>::Add(IGCQueue *&&);
template unsigned int BSTArray<IGCQueue *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<IGCQueue *, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<IGCQueue *, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

#ifdef BETAVERSION
template bool IsInArray<IGCQueue *, ArrayEqualFunctor<IGCQueue *, IGCQueue *>, BSTArrayHeapAllocator, IGCQueue *>(BSTArray<IGCQueue *, BSTArrayHeapAllocator> const &, IGCQueue *const &, ArrayEqualFunctor<IGCQueue *, IGCQueue *> const &);
template bool IsInArray<IGCQueue *, BSTArrayHeapAllocator, IGCQueue *>(BSTArray<IGCQueue *, BSTArrayHeapAllocator> const &, IGCQueue *const &);
#endif
