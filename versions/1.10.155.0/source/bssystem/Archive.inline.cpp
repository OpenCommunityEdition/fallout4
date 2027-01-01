// The inline functions and templates of headers that the original's compiler wrote out for Archive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSHash;
class __declspec(dllexport) BSArchiveHeader;
class __declspec(dllexport) BSFile;
class __declspec(dllexport) ArchiveManager;
class __declspec(dllexport) NiFile;
class __declspec(dllexport) BSDirectoryEntry;
class __declspec(dllexport) BSFileEntry;

#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/archive.h"
#include "bssystem/bsarchive.h"
#include "bssystem/bsfile.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

template unsigned int BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Add<Archive *>(Archive *);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::ConstructItems<Archive *>(unsigned int, unsigned int, Archive *);
template unsigned int Find<NiPointer<Archive>, ArrayEqualFunctor<NiPointer<Archive>, Archive *>, BSTArrayHeapAllocator, Archive *>(BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator> const &, Archive *const &, unsigned int, ArrayEqualFunctor<NiPointer<Archive>, Archive *> const &);
template unsigned int Find<NiPointer<Archive>, BSTArrayHeapAllocator, Archive *>(BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator> const &, Archive *const &);
template BSTArrayIterator<NiPointer<Archive>> BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Insert<Archive *>(BSTArrayIterator<NiPointer<Archive>>, Archive *);
template bool BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Insert<Archive *>(unsigned int, Archive *);
template BSHash *&& std::move<BSHash *&>(BSHash *&);
template BSTArray<BSHash *, BSTArrayHeapAllocator>::BSTArray<BSHash *, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<Archive>>::BSTArrayConstIterator(NiPointer<Archive> const *);
template BSTArrayConstIterator<NiPointer<Archive>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<Archive>> const &);
template BSTArrayIterator<NiPointer<Archive>>::BSTArrayIterator(NiPointer<Archive> *);
template BSTArrayIterator<NiPointer<Archive>>::BSTArrayIterator(BSTArrayIterator<NiPointer<Archive>> const &);
template NiPointer<Archive>::NiPointer(NiPointer<Archive> const &);
template NiPointer<Archive>::NiPointer(Archive *);
template NiPointer<Archive>::NiPointer<Archive>();
template BSTArray<BSHash *, BSTArrayHeapAllocator>::~BSTArray<BSHash *, BSTArrayHeapAllocator>();
template BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<NiPointer<Archive>>::~BSTArrayConstIterator<NiPointer<Archive>>();
template BSTArrayIterator<NiPointer<Archive>>::~BSTArrayIterator<NiPointer<Archive>>();
template NiPointer<Archive>::~NiPointer<Archive>();
template NiPointer<Archive> & NiPointer<Archive>::operator=(NiPointer<Archive> const &);
template NiPointer<Archive> & NiPointer<Archive>::operator=(Archive *);
template bool NiPointer<Archive>::operator==(Archive *) const;
template bool BSTArrayConstIterator<NiPointer<Archive>>::operator!=(BSTArrayConstIterator<NiPointer<Archive>> const &) const;
template bool NiPointer<Archive>::operator!=(NiPointer<Archive> const &) const;
template bool NiPointer<Archive>::operator!=(Archive *) const;
template NiPointer<Archive> const & BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template Archive * NiPointer<Archive>::operator->() const;
template NiPointer<Archive> & BSTArrayIterator<NiPointer<Archive>>::operator*() const;
template BSTArrayIterator<NiPointer<Archive>> & BSTArrayIterator<NiPointer<Archive>>::operator++();
template bool ArrayEqualFunctor<NiPointer<Archive>, Archive *>::operator()(NiPointer<Archive> const &, Archive *const &) const;
template Archive * NiPointer<Archive>::Acquire(Archive *);
template unsigned int BSTArray<BSHash *, BSTArrayHeapAllocator>::Add(BSHash *&&);
template unsigned int BSTArray<BSHash *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSHash *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSHash *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSHash *const & BSTArray<BSHash *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned int BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<Archive>>);
template bool BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template unsigned int BSSimpleList<char const *>::ItemsInList() const;
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void NiPointer<Archive>::Release(Archive *);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template BSTArrayIterator<NiPointer<Archive>> BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<Archive>> BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::end();
