// The inline functions and templates of headers that the original's compiler wrote out for BSBTar.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BTar { class __declspec(dllexport) SourceFile; }

#include <memory>
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/bsbtar.h"
#include "bssystem/bsfixedstring.h"

template unsigned int Find<BSFixedString, ArrayEqualFunctor<BSFixedString, BSFixedString>, BSScrapArrayAllocator, BSFixedString>(BSTArray<BSFixedString, BSScrapArrayAllocator> const &, BSFixedString const &, unsigned int, ArrayEqualFunctor<BSFixedString, BSFixedString> const &);
template unsigned int Find<BSFixedString, BSScrapArrayAllocator, BSFixedString>(BSTArray<BSFixedString, BSScrapArrayAllocator> const &, BSFixedString const &);
template BTar::ArchiveInfo::FileInfo && std::move<BTar::ArchiveInfo::FileInfo &>(BTar::ArchiveInfo::FileInfo &);
template BSTArrayConstIterator<BTar::SourceFile>::BSTArrayConstIterator(BTar::SourceFile const *);
template std::_Unique_ptr_base<unsigned char, std::default_delete<unsigned char[]>, 1>::_Unique_ptr_base(unsigned char *);
template std::default_delete<unsigned char[]>::default_delete<unsigned char[]>();
template std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]>>::unique_ptr(unsigned char *);
template BSTArrayConstIterator<BTar::SourceFile>::~BSTArrayConstIterator<BTar::SourceFile>();
template std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]>>::~unique_ptr<unsigned char[], std::default_delete<unsigned char[]>>();
template bool BSTArrayConstIterator<BTar::SourceFile>::operator!=(BSTArrayConstIterator<BTar::SourceFile> const &) const;
template BTar::SourceFile const & BSTArrayConstIterator<BTar::SourceFile>::operator*() const;
template BSTArrayConstIterator<BTar::SourceFile> & BSTArrayConstIterator<BTar::SourceFile>::operator++();
template void std::default_delete<unsigned char[]>::operator()(unsigned char *) const;
template unsigned int BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator>::Add(BTar::ArchiveInfo::FileInfo &&);
template unsigned int BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BTar::ArchiveInfo::FileInfo, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]>>::_Delete();
template BSTArrayConstIterator<BTar::SourceFile> BSTArray<BTar::SourceFile, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<BTar::SourceFile> BSTArray<BTar::SourceFile, BSTArrayHeapAllocator>::end() const;
template unsigned char * std::unique_ptr<unsigned char[], std::default_delete<unsigned char[]>>::get() const;
template std::default_delete<unsigned char[]> & std::_Unique_ptr_base<unsigned char, std::default_delete<unsigned char[]>, 1>::get_deleter();
