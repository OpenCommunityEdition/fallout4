// The inline functions and templates of headers that the original's compiler wrote out for Archive.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSArchive;
class __declspec(dllexport) BSDirectoryEntry;
class __declspec(dllexport) BSFileEntry;
class __declspec(dllexport) BSHash;
class __declspec(dllexport) BSFile;
class __declspec(dllexport) BSArchiveHeader;
class __declspec(dllexport) Archive;
class __declspec(dllexport) ArchiveFile;
class __declspec(dllexport) ArchiveManager;
class __declspec(dllexport) NiFile;

#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/archive.h"
#include "bssystem/bsarchive.h"
#include "bssystem/bsfile.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned int BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Add<Archive *>(Archive *);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::ConstructItems<Archive *>(unsigned int, unsigned int, Archive *);
template unsigned int Find<NiPointer<Archive>, ArrayEqualFunctor<NiPointer<Archive>, Archive *>, BSTArrayHeapAllocator, Archive *>(BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator> const &, Archive *const &, unsigned int, ArrayEqualFunctor<NiPointer<Archive>, Archive *> const &);
template unsigned int Find<NiPointer<Archive>, BSTArrayHeapAllocator, Archive *>(BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator> const &, Archive *const &);
template BSTArrayIterator<NiPointer<Archive>> BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Insert<Archive *>(BSTArrayIterator<NiPointer<Archive>>, Archive *);
template bool BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Insert<Archive *>(unsigned int, Archive *);
template BSHash *&& std::move<BSHash *&>(BSHash *&);
template BSTArray<BSHash *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<Archive>>::BSTArrayConstIterator(NiPointer<Archive> const *);
template BSTArrayConstIterator<NiPointer<Archive>>::BSTArrayConstIterator(BSTArrayConstIterator<NiPointer<Archive>> const &);
template BSTArrayIterator<NiPointer<Archive>>::BSTArrayIterator(NiPointer<Archive> *);
template BSTArrayIterator<NiPointer<Archive>>::BSTArrayIterator(BSTArrayIterator<NiPointer<Archive>> const &);
template NiPointer<Archive>::NiPointer(NiPointer<Archive> const &);
template NiPointer<Archive>::NiPointer(Archive *);
template NiPointer<Archive>::NiPointer();
template BSTArray<BSHash *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<Archive>>::~BSTArrayConstIterator();
template BSTArrayIterator<NiPointer<Archive>>::~BSTArrayIterator();
template NiPointer<Archive>::~NiPointer();
template NiPointer<Archive> & NiPointer<Archive>::operator=(NiPointer<Archive> const &);
template NiPointer<Archive> & NiPointer<Archive>::operator=(Archive *);
template bool NiPointer<Archive>::operator==(Archive *) const;
template bool BSTArrayConstIterator<NiPointer<Archive>>::operator!=(BSTArrayConstIterator<NiPointer<Archive>> const &) const;
template bool NiPointer<Archive>::operator!=(NiPointer<Archive> const &) const;
template bool NiPointer<Archive>::operator!=(Archive *) const;
template NiPointer<Archive> const & BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template struct EmitConversion<NiPointer<Archive>, Archive *>;
template Archive * NiPointer<Archive>::operator->() const;
template NiPointer<Archive> & BSTArrayIterator<NiPointer<Archive>>::operator*() const;
template BSTArrayIterator<NiPointer<Archive>> & BSTArrayIterator<NiPointer<Archive>>::operator++();
template bool ArrayEqualFunctor<NiPointer<Archive>, Archive *>::operator()(NiPointer<Archive> const &, Archive *const &) const;
template Archive * NiPointer<Archive>::Acquire(Archive *);
template unsigned int BSTArray<BSHash *, BSTArrayHeapAllocator>::Add(BSHash *&&);
template unsigned int BSTArray<BSHash *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::AddUninitialized();
template struct Emit<unsigned int (BSArchiveHeader::ArchiveFlag::*)(unsigned int) const, &BSArchiveHeader::ArchiveFlag::CheckFlag>;
template void BSTArray<BSHash *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSHash *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSHash *const & BSTArray<BSHash *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template unsigned int BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::GetIndex(BSTArrayIterator<NiPointer<Archive>>);
template bool BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template unsigned int BSSimpleList<char const *>::ItemsInList() const;
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template struct Emit<BSTArray<BSHash *, BSTArrayHeapAllocator> * (*)(), &ArchiveManager::QInvalidateDirectoryHashes>;
template struct Emit<BSTArray<BSHash *, BSTArrayHeapAllocator> * (*)(), &ArchiveManager::QInvalidateFileNameHashes>;
template void NiPointer<Archive>::Release(Archive *);
template void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template struct Emit<void (BSArchiveHeader::ArchiveFlag::*)(unsigned int, bool), &BSArchiveHeader::ArchiveFlag::SetFlag>;
template BSTArrayIterator<NiPointer<Archive>> BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<Archive>> BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void BSTArray<Archive *, BSTArrayHeapAllocator>::ConstructItems<Archive *const &>(unsigned int, unsigned int, Archive *const &);
template void BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::ConstructItems<BSFileEntry *const &>(unsigned int, unsigned int, BSFileEntry *const &);
template unsigned int Find<Archive *, ArrayEqualFunctor<Archive *, Archive *>, BSTArrayHeapAllocator, Archive *>(BSTArray<Archive *, BSTArrayHeapAllocator> const &, Archive *const &, unsigned int, ArrayEqualFunctor<Archive *, Archive *> const &);
template unsigned int Find<Archive *, BSTArrayHeapAllocator, Archive *>(BSTArray<Archive *, BSTArrayHeapAllocator> const &, Archive *const &);
template BSTArray<Archive *, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<Archive *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::~BSTArray();
template Archive *const & BSTArray<Archive *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<Archive *, Archive *>::operator()(Archive *const &, Archive *const &) const;
template unsigned int BSTArray<Archive *, BSTArrayHeapAllocator>::Add(Archive *const &);
template unsigned int BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::Add(BSFileEntry *const &);
template unsigned int BSTArray<Archive *, BSTArrayHeapAllocator>::AddUninitialized();
template unsigned int BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<Archive *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<Archive *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<Archive *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template Archive *const & BSTArray<Archive *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template BSFileEntry *const & BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSFileEntry *, BSTArrayHeapAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<Archive *, BSTArrayHeapAllocator>::SetAt(unsigned int, Archive *const &);
template bool BSTArray<Archive *, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
