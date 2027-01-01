// The inline functions and templates of headers that the original's compiler wrote out for BSFaceGenBinaryFile.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) FutBinaryFileC;

#include <iosfwd>
#include <vector>
#include <xmemory0>
#include <xstring>
#include <xutility>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "facegen/binaryfile.hpp"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool std::operator==<char, char>(std::allocator<char> const &, std::allocator<char> const &);
template bool std::operator==<std::allocator<char>, std::allocator<char>>(std::_Wrap_alloc<std::allocator<char>> const &, std::_Wrap_alloc<std::allocator<char>> const &);
template bool std::operator!=<std::allocator<char>, std::allocator<char>>(std::_Wrap_alloc<std::allocator<char>> const &, std::_Wrap_alloc<std::allocator<char>> const &);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<char>>>(char *, char *, std::_Wrap_alloc<std::allocator<char>> &);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<char>>>(char *, char *, std::_Wrap_alloc<std::allocator<char>> &, std::_Scalar_ptr_iterator_tag);
template char * std::_Move<char *, char *>(char *, char *, char *);
template char * std::_Move<char *, char *>(char *, char *, char *, std::_Scalar_ptr_iterator_tag);
template std::_Scalar_ptr_iterator_tag std::_Ptr_cat<char, char>(char *, char *);
template std::_Nonscalar_ptr_iterator_tag std::_Ptr_cat<std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>, char *>(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> &, char *&);
template char * std::vector<char, std::allocator<char>>::_Umove<char *>(char *, char *, char *);
template void std::_Uninit_def_fill_n<char, unsigned __int64, char>(char *, unsigned __int64, std::_Wrap_alloc<std::allocator<char>> &, char *, std::_Scalar_ptr_iterator_tag);
template char * std::_Uninit_move<char, char, char>(char *, char *, char *, std::_Wrap_alloc<std::allocator<char>> &, char *, std::_Scalar_ptr_iterator_tag);
template void std::_Uninitialized_default_fill_n<char *, unsigned __int64, std::_Wrap_alloc<std::allocator<char>>>(char *, unsigned __int64, std::_Wrap_alloc<std::allocator<char>> &);
template char * std::_Uninitialized_move<char *, char *, std::_Wrap_alloc<std::allocator<char>>>(char *, char *, char *, std::_Wrap_alloc<std::allocator<char>> &);
template char * std::_Val_type<char *>(char *);
template void std::_Wrap_alloc<std::allocator<char>>::construct<char, char const &>(char *, char const &);
template void std::allocator_traits<std::allocator<char>>::construct<char, char const &>(std::allocator<char> &, char *, char const &);
template void std::_Wrap_alloc<std::allocator<char>>::destroy<char>(char *);
template void std::allocator<char>::destroy<char>(char *);
template void std::allocator_traits<std::allocator<char>>::destroy<char>(std::allocator<char> &, char *);
template char const & std::forward<char const &>(char const &);
template std::_Vector_alloc<0, std::_Vec_base_types<char, std::allocator<char>>>::_Vector_alloc(std::allocator<char> const &);
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>::_Vector_const_iterator(char *, std::_Container_base0 const *);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>>::_Vector_iterator(char *, std::_Container_base0 const *);
template std::_Vector_val<std::_Simple_types<char>>::_Vector_val();
template std::_Wrap_alloc<std::allocator<char>>::_Wrap_alloc(std::allocator<char> const &);
template std::allocator<char>::allocator(std::allocator<char> const &);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &);
template std::vector<char, std::allocator<char>>::vector(unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::operator=(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::operator=(char const *);
template bool std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>::operator==(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> const &) const;
template bool std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>::operator!=(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> const &) const;
template char & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::operator[](unsigned __int64);
template char & std::vector<char, std::allocator<char>>::operator[](unsigned __int64);
template char const & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>::operator*() const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>::operator++();
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>> std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>>::operator+(__int64) const;
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> & std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>::operator+=(__int64);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>> & std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>>::operator+=(__int64);
template struct Emit<const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> & (BSResourceNiBinaryStream::*)() const, &BSResourceNiBinaryStream::QResourceStream>;
template bool std::vector<char, std::allocator<char>>::_Buy(unsigned __int64);
template void std::_String_alloc<0, std::_String_base_types<char, std::allocator<char>>>::_Change_alloc(std::_Wrap_alloc<std::allocator<char>> const &);
template void std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>::_Compat(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> const &) const;
template void std::vector<char, std::allocator<char>>::_Destroy(char *, char *);
template std::_Wrap_alloc<std::allocator<char>> std::_Vector_alloc<0, std::_Vec_base_types<char, std::allocator<char>>>::_Getal() const;
template unsigned __int64 std::vector<char, std::allocator<char>>::_Grow_to(unsigned __int64) const;
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>> std::vector<char, std::allocator<char>>::_Make_iter(std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>>) const;
template void std::vector<char, std::allocator<char>>::_Reserve(unsigned __int64);
template unsigned __int64 std::vector<char, std::allocator<char>>::_Unused_capacity() const;
template void std::vector<char, std::allocator<char>>::_Xlen() const;
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>> std::vector<char, std::allocator<char>>::begin();
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> std::vector<char, std::allocator<char>>::begin() const;
template char const * std::basic_string<char, std::char_traits<char>, std::allocator<char>>::c_str() const;
template unsigned __int64 std::vector<char, std::allocator<char>>::capacity() const;
template int std::basic_string<char, std::char_traits<char>, std::allocator<char>>::compare(char const *) const;
template int std::basic_string<char, std::char_traits<char>, std::allocator<char>>::compare(unsigned __int64, unsigned __int64, char const *, unsigned __int64) const;
template struct Emit<int (*)(const char *, const char *, unsigned __int64), &std::char_traits<char>::compare>;
template void std::allocator<char>::construct(char *, char const &);
template std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char>>> std::vector<char, std::allocator<char>>::end();
template std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<char>>> std::vector<char, std::allocator<char>>::end() const;
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::length() const;
template unsigned __int64 std::vector<char, std::allocator<char>>::max_size() const;
template std::_Wrap_alloc<std::allocator<char>> std::_Wrap_alloc<std::allocator<char>>::select_on_container_copy_construction() const;
template std::allocator<char> std::allocator<char>::select_on_container_copy_construction() const;
template std::allocator<char> std::allocator_traits<std::allocator<char>>::select_on_container_copy_construction(std::allocator<char> const &);
template unsigned __int64 std::vector<char, std::allocator<char>>::size() const;
