// The inline functions and templates of headers that the original's compiler wrote out for BGSJSONUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <iosfwd>
#include <xmemory0>
#include <xstring>
#include <xutility>
#include "bscore/bscoretypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstscattertable.h"
#include "shared/formcomponents/tesformdef.h"
#endif

#ifdef BETAVERSION
template bool std::operator==<char, char>(std::allocator<char> const &, std::allocator<char> const &);
template bool std::operator==<std::allocator<char>, std::allocator<char>>(std::_Wrap_alloc<std::allocator<char>> const &, std::_Wrap_alloc<std::allocator<char>> const &);
template bool std::operator!=<std::allocator<char>, std::allocator<char>>(std::_Wrap_alloc<std::allocator<char>> const &, std::_Wrap_alloc<std::allocator<char>> const &);
template unsigned int BSCRC32::CRC<ENUM_FORM_ID>(ENUM_FORM_ID const &, unsigned int);
template unsigned int BSCRC32::CRC<ENUM_FORM_ID>(ENUM_FORM_ID const &, unsigned int, BSIntToType<4>);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign<std::_String_iterator<std::_String_val<std::_Simple_types<char>>>>(std::_String_iterator<std::_String_val<std::_Simple_types<char>>>, std::_String_iterator<std::_String_val<std::_Simple_types<char>>>);
template BSTArrayConstIterator<char const *>::BSTArrayConstIterator(char const *const *);
template BSTArrayIterator<char const *>::BSTArrayIterator(char const **);
template BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>::BSTScatterTableDefaultHashPolicy();
template std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::_String_const_iterator(char const *, std::_Container_base0 const *);
template std::_String_iterator<std::_String_val<std::_Simple_types<char>>>::_String_iterator(char *, std::_Container_base0 const *);
template std::allocator<char>::allocator(std::allocator<char> const &);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string();
template BSTArrayConstIterator<char const *>::~BSTArrayConstIterator();
template BSTArrayIterator<char const *>::~BSTArrayIterator();
template BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>::~BSTScatterTableDefaultHashPolicy();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::operator=(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &&);
template bool std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::operator==(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template bool BSTArrayConstIterator<char const *>::operator!=(BSTArrayConstIterator<char const *> const &) const;
template char const *& BSTArray<char const *, BSScrapArrayAllocator>::operator[](unsigned int);
template __int64 std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::operator-(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template __int64 std::_String_iterator<std::_String_val<std::_Simple_types<char>>>::operator-(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<ENUM_FORM_ID>::Hash(ENUM_FORM_ID const &) const;
template void BSTArray<char const *, BSScrapArrayAllocator>::Swap(unsigned int, unsigned int);
template void std::_String_alloc<0, std::_String_base_types<char, std::allocator<char>>>::_Change_alloc(std::_Wrap_alloc<std::allocator<char>> const &);
template void std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>::_Compat(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>> const &) const;
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Pdif(std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>, std::_String_const_iterator<std::_String_val<std::_Simple_types<char>>>);
template BSTArrayIterator<char const *> BSTArray<char const *, BSScrapArrayAllocator>::begin();
template std::_String_iterator<std::_String_val<std::_Simple_types<char>>> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::begin();
template BSTArrayIterator<char const *> BSTArray<char const *, BSScrapArrayAllocator>::end();
template std::_String_iterator<std::_String_val<std::_Simple_types<char>>> std::basic_string<char, std::char_traits<char>, std::allocator<char>>::end();
#endif
