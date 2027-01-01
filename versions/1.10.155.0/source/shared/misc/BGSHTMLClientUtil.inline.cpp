// The inline functions and templates of headers that the original's compiler wrote out for BGSHTMLClientUtil.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include <iosfwd>
#include <vector>
#include <xmemory0>
#include <xstring>
#include <xutility>
#include "bscore/win32/bscoreutils_win32.inl"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

#ifdef BETAVERSION
template char * std::_Allocate<char>(unsigned __int64, char *);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>> &);
template void std::_Destroy_range<std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>> &, std::_Nonscalar_ptr_iterator_tag);
template std::_Nonscalar_ptr_iterator_tag std::_Ptr_cat<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::basic_string<char, std::char_traits<char>, std::allocator<char>>>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, std::basic_string<char, std::char_traits<char>, std::allocator<char>> *);
template void std::_Wrap_alloc<std::allocator<char>>::construct<char *, char *&>(char **, char *&);
template void std::allocator<char>::construct<char *, char *&>(char **, char *&);
template void std::allocator_traits<std::allocator<char>>::construct<char *, char *&>(std::allocator<char> &, char **, char *&);
template void std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::destroy<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *);
template void std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>::destroy<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *);
template void std::allocator_traits<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::destroy<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>(std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>> &, std::basic_string<char, std::char_traits<char>, std::allocator<char>> *);
template char *& std::forward<char *&>(char *&);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> && std::forward<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> && std::move<std::basic_string<char, std::char_traits<char>, std::allocator<char>> &>(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &);
template std::_String_alloc<0, std::_String_base_types<char, std::allocator<char>>>::_String_alloc(std::allocator<char> const &);
template std::_String_val<std::_Simple_types<char>>::_String_val();
template std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::_Wrap_alloc();
template std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>::allocator();
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &&);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>>::basic_string(char const *);
template std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::~vector();
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Assign_rv(std::basic_string<char, std::char_traits<char>, std::allocator<char>> &&);
template void std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::_Destroy(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, std::basic_string<char, std::char_traits<char>, std::allocator<char>> *);
template std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>> std::_Vector_alloc<0, std::_Vec_base_types<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>>::_Getal() const;
template bool std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Grow(unsigned __int64, bool);
template bool std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Inside(char const *);
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Xlen() const;
template void std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_Xran() const;
template char * std::_Wrap_alloc<std::allocator<char>>::allocate(unsigned __int64);
template char * std::allocator<char>::allocate(unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::append(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::append(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, unsigned __int64, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::append(char const *);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::append(char const *, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, unsigned __int64, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(char const *);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(char const *, unsigned __int64);
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::capacity() const;
template void std::_Wrap_alloc<std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::deallocate(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, unsigned __int64);
template void std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>::deallocate(std::basic_string<char, std::char_traits<char>, std::allocator<char>> *, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::erase(unsigned __int64, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::erase(unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::insert(unsigned __int64, std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &, unsigned __int64, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::insert(unsigned __int64, std::basic_string<char, std::char_traits<char>, std::allocator<char>> const &);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::insert(unsigned __int64, char const *, unsigned __int64);
template std::basic_string<char, std::char_traits<char>, std::allocator<char>> & std::basic_string<char, std::char_traits<char>, std::allocator<char>>::insert(unsigned __int64, char const *);
template struct Emit<unsigned __int64 (*)(const char *), &std::char_traits<char>::length>;
template unsigned __int64 std::_Wrap_alloc<std::allocator<char>>::max_size() const;
template unsigned __int64 std::allocator<char>::max_size() const;
template unsigned __int64 std::allocator_traits<std::allocator<char>>::max_size(std::allocator<char> const &);
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::max_size() const;
template struct Emit<char * (*)(char *, const char *, unsigned __int64), &std::char_traits<char>::move>;
template unsigned __int64 std::basic_string<char, std::char_traits<char>, std::allocator<char>>::size() const;
#endif
