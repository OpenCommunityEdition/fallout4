// The inline functions and templates of headers that the original's compiler wrote out for BGSLOSGenQuadGrid.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BGSLOSGenQuad;
class __declspec(dllexport) BGSLOSGenQuadGroup;
class __declspec(dllexport) BSBoxConstructor;
class __declspec(dllexport) BGSLOSGenLOSArray;
#endif

#ifdef BETAVERSION
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bsshapeconstructor.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsshader/visibility/bsvisdb.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/distantterrain/bgsterrainvisibilitydatadb.h"
#endif

#ifdef BETAVERSION
template unsigned int BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::Add<BGSLOSGenQuad *>(BGSLOSGenQuad *);
template void BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::ConstructItems<BGSLOSGenQuad const *const &>(unsigned int, unsigned int, BGSLOSGenQuad const *const &);
template void BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenQuad const *const &>(unsigned int, unsigned int, BGSLOSGenQuad const *const &);
template void BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenQuad const &>(unsigned int, unsigned int, BGSLOSGenQuad const &);
template void BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenQuadGroup const &>(unsigned int, unsigned int, BGSLOSGenQuadGroup const &);
template void BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::ConstructItems<BGSLOSGenQuad *>(unsigned int, unsigned int, BGSLOSGenQuad *);
template unsigned int Find<BGSLOSGenQuad const *, ArrayEqualFunctor<BGSLOSGenQuad const *, BGSLOSGenQuad const *>, BSScrapArrayAllocator, BGSLOSGenQuad const *>(BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator> const &, BGSLOSGenQuad const *const &, unsigned int, ArrayEqualFunctor<BGSLOSGenQuad const *, BGSLOSGenQuad const *> const &);
template unsigned int Find<BGSLOSGenQuad const *, BSScrapArrayAllocator, BGSLOSGenQuad const *>(BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator> const &, BGSLOSGenQuad const *const &);
template BGSLOSGenQuad const *&& std::move<BGSLOSGenQuad const *&>(BGSLOSGenQuad const *&);
template BSScrapArray<BGSLOSGenQuad const *>::BSScrapArray();
template BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::BSTArray();
template BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::BSTArray(BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator> const &);
template BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BGSLOSGenQuad const *>::BSTArrayConstIterator(BGSLOSGenQuad const *const *);
template BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSLOSGenQuad const *>::~BSTArrayConstIterator();
template bool BSTArrayConstIterator<BGSLOSGenQuad const *>::operator!=(BSTArrayConstIterator<BGSLOSGenQuad const *> const &) const;
template unsigned char & BSTArray<unsigned char, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSLOSGenQuad const *const & BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSLOSGenQuad const *& BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLOSGenQuad const *const & BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSLOSGenQuad & BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLOSGenQuad const & BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSLOSGenQuadGroup & BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSLOSGenQuad const *const & BSTArrayConstIterator<BGSLOSGenQuad const *>::operator*() const;
template BSTArrayConstIterator<BGSLOSGenQuad const *> & BSTArrayConstIterator<BGSLOSGenQuad const *>::operator++();
template bool ArrayEqualFunctor<BGSLOSGenQuad const *, BGSLOSGenQuad const *>::operator()(BGSLOSGenQuad const *const &, BGSLOSGenQuad const *const &) const;
template unsigned int BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::Add(BGSLOSGenQuad const *const &);
template unsigned int BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::Add(BGSLOSGenQuad const *&&);
template unsigned int BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::Add(BGSLOSGenQuad const *const &);
template unsigned int BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::Add(BGSLOSGenQuad const &);
template unsigned int BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::Add(BGSLOSGenQuadGroup const &);
template unsigned int BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<unsigned char, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template unsigned short const & BSTArray<unsigned short, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BGSLOSGenQuad const *const & BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::GetAt(unsigned int) const;
template BGSLOSGenQuad const & BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template void BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<BGSLOSGenQuad const *, BSScrapArrayAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<unsigned char, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSLOSGenQuad, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<BGSLOSGenQuadGroup, BSTArrayHeapAllocator>::SetSize(unsigned int);
template bool BSTArray<NiColorA, BSScrapArrayAllocator>::SetSize(unsigned int);
template bool BSTArray<NiPoint3, BSScrapArrayAllocator>::SetSize(unsigned int);
template BSTArrayConstIterator<BGSLOSGenQuad const *> BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BGSLOSGenQuad const *> BSTArray<BGSLOSGenQuad const *, BSTArrayHeapAllocator>::end() const;
#endif
