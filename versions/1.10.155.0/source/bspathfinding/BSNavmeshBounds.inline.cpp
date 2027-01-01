// The inline functions and templates of headers that the original's compiler wrote out for BSNavmeshBounds.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) EditorNavMeshBoundsTriangle;

#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bspathfinding/bsnavmeshbounds.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::ConstructItems<EditorNavMeshBoundsTriangle *const &>(unsigned int, unsigned int, EditorNavMeshBoundsTriangle *const &);
template void BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::ConstructItems<EditorNavMeshBoundsVertex *const &>(unsigned int, unsigned int, EditorNavMeshBoundsVertex *const &);
template bool BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::CopyTo<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>(BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator> &) const;
template unsigned int Find<EditorNavMeshBoundsTriangle *, ArrayEqualFunctor<EditorNavMeshBoundsTriangle *, EditorNavMeshBoundsTriangle *>, BSScrapArrayAllocator, EditorNavMeshBoundsTriangle *>(BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator> const &, EditorNavMeshBoundsTriangle *const &, unsigned int, ArrayEqualFunctor<EditorNavMeshBoundsTriangle *, EditorNavMeshBoundsTriangle *> const &);
template unsigned int Find<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator, EditorNavMeshBoundsTriangle *>(BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator> const &, EditorNavMeshBoundsTriangle *const &);
template unsigned int Find<EditorNavMeshBoundsVertex *, ArrayEqualFunctor<EditorNavMeshBoundsVertex *, EditorNavMeshBoundsVertex *>, BSScrapArrayAllocator, EditorNavMeshBoundsVertex *>(BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator> const &, EditorNavMeshBoundsVertex *const &, unsigned int, ArrayEqualFunctor<EditorNavMeshBoundsVertex *, EditorNavMeshBoundsVertex *> const &);
template unsigned int Find<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator, EditorNavMeshBoundsVertex *>(BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator> const &, EditorNavMeshBoundsVertex *const &);
template BSScrapArray<EditorNavMeshBoundsTriangle *>::BSScrapArray();
template BSScrapArray<EditorNavMeshBoundsVertex *>::BSScrapArray();
template BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::BSTArray();
template BSTArrayConstIterator<EditorNavMeshBoundsTriangle *>::BSTArrayConstIterator(EditorNavMeshBoundsTriangle *const *);
template BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<EditorNavMeshBoundsTriangle *>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<EditorNavMeshBoundsTriangle *>::operator!=(BSTArrayConstIterator<EditorNavMeshBoundsTriangle *> const &) const;
template EditorNavMeshBoundsTriangle *& BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::operator[](unsigned int);
template EditorNavMeshBoundsTriangle *const & BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template EditorNavMeshBoundsVertex *& BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::operator[](unsigned int);
template EditorNavMeshBoundsVertex *const & BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template EditorNavMeshBounds *const & BSTArray<EditorNavMeshBounds *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template EditorNavMeshBoundsTriangle *const & BSTArrayConstIterator<EditorNavMeshBoundsTriangle *>::operator*() const;
template BSTArrayConstIterator<EditorNavMeshBoundsTriangle *> & BSTArrayConstIterator<EditorNavMeshBoundsTriangle *>::operator++();
template bool ArrayEqualFunctor<EditorNavMeshBoundsTriangle *, EditorNavMeshBoundsTriangle *>::operator()(EditorNavMeshBoundsTriangle *const &, EditorNavMeshBoundsTriangle *const &) const;
template bool ArrayEqualFunctor<EditorNavMeshBoundsVertex *, EditorNavMeshBoundsVertex *>::operator()(EditorNavMeshBoundsVertex *const &, EditorNavMeshBoundsVertex *const &) const;
template unsigned int BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::Add(EditorNavMeshBoundsTriangle *const &);
template unsigned int BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::Add(EditorNavMeshBoundsVertex *const &);
template unsigned int BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::AddUninitialized();
template struct Emit<int (*)(int, unsigned short), &BSMIN>;
template void BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template unsigned int BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::QAllocSize() const;
template void BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<EditorNavMeshBoundsVertex *, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<EditorNavMeshBoundsTriangle *> BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::begin() const;
template BSTArrayConstIterator<EditorNavMeshBoundsTriangle *> BSTArray<EditorNavMeshBoundsTriangle *, BSScrapArrayAllocator>::end() const;
