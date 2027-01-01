// The inline functions and templates of headers that the original's compiler wrote out for BSFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSFile;
namespace BSBTreeFile { class __declspec(dllexport) PageInfoTable; }

#include "bscore/bsstring.h"
#include "bssystem/bsfile.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

template BSStringT<wchar_t, -1, DynamicMemoryManagementPol> & BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::operator=(wchar_t const *);
template BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::operator==(BSFile::PageCache const *) const;
template bool BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::operator!=(BSFile::PageCache const *) const;
template BSFile::PageCache * BSTSmartPointer<BSFile::PageCache, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSStringT<wchar_t, -1, DynamicMemoryManagementPol> & BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::operator+=(wchar_t const *);
template void BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::CopyFrom(unsigned __int64, wchar_t const *, unsigned __int64);
template void DynamicMemoryManagementPol<wchar_t, -1>::Deallocate(wchar_t *&);
template unsigned __int64 BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::QMaxLength() const;
template wchar_t const * BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::QString() const;
template bool BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::Set(wchar_t const *, unsigned __int64);
template void BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<wchar_t, -1, DynamicMemoryManagementPol>::SetMaxLength(unsigned __int64);
