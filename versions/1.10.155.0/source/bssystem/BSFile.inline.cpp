// The inline functions and templates of headers that the original's compiler wrote out for BSFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSSystemFileStreamer { struct __declspec(dllexport) ID; }
class __declspec(dllexport) BSFile;
class __declspec(dllexport) BSSystemFile;
namespace BSBTreeFile { class __declspec(dllexport) PageInfoTable; }
#ifdef BETAVERSION
class __declspec(dllexport) BSSystemFileAsyncFunctor;
#endif

#include "bscore/bsstring.h"
#include "bssystem/bsfile.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bstbtreefile.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template BSBTreeFile::PageCache<16>::PageCache(BSBTreeFile::PageInfo **, unsigned int, BSBTreeFile::PageInfo *, char *, unsigned int);
template BSBTreeFile::PageCache<16>::~PageCache();
template BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol> & BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::operator=(wchar_t const *);
template BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSFile::PageCache const *) const;
template bool BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSFile::PageCache const *) const;
template BSFile::PageCache * BSTSmartPointer<BSFile::PageCache, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol> & BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::operator+=(wchar_t const *);
template void * BSBTreeFile::PageCache<16>::Acquire(unsigned __int64, unsigned __int64 &, unsigned __int64 &, unsigned __int64);
template struct Emit<unsigned __int64 (*)(const wchar_t *), &BSstrlen>;
template void BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::CopyFrom(unsigned __int64, wchar_t const *, unsigned __int64);
template void DynamicMemoryManagementPol<wchar_t, -1>::Deallocate(wchar_t *&);
template struct Emit<const wchar_t * (*)(), &BSStringHelperStruct::EmptyString<wchar_t>::QEmpty>;
template void * BSBTreeFile::PageCache<16>::QInfoToPage(BSBTreeFile::PageInfo const *) const;
template unsigned __int64 BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::QLength() const;
template unsigned __int64 BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::QMaxLength() const;
template BSBTreeFile::PageInfo * BSBTreeFile::PageCache<16>::QPageToInfo(void const *) const;
template wchar_t const * BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::QString() const;
template void BSBTreeFile::PageCache<16>::Release(void *&);
template bool BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::Set(wchar_t const *, unsigned __int64);
template void BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::SetLength(unsigned __int64);
template void BSStringT<wchar_t, -1, ::DynamicMemoryManagementPol>::SetMaxLength(unsigned __int64);
