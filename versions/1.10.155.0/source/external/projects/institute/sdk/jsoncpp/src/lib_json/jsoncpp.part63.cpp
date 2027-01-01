
#include <string>
#include <memory>

// @f4 0x1414854e0
// std::_Uninit_move<std::basic_string<char,std::char_traits<char>,std::allocator<char> > *,std::basic_string<char,std::char_traits<char>,std::allocator<char> > *,std::allocator<std::basic_string<char,st   xmemory:426
namespace f4m_1414854f0 {
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > S;
// src: PC_PDB_2019 0x1414854f0
template S* std::_Uninit_move<S*, S*, std::allocator<S>, S>(S*, S*, S*, std::_Wrap_alloc<std::allocator<S> >&, S*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1414854f0
