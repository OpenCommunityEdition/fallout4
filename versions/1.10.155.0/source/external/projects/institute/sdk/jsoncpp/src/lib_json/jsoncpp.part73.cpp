// @f4 0x1414863f0
// std::allocator_traits<std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char> > > >::construct<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::basic   xmemory0:751
#include "f4_common.h"
#include <string>
#include <new>

// src: PC_PDB_2019 0x141486400
template <>
template <>
void std::allocator_traits<std::allocator<std::string> >::construct<std::string, const std::string&>(
    std::allocator<std::string>& _Al, std::string* _Ptr, const std::string& _V0)
{
    ::new ((void*)_Ptr) std::string(_V0);
}
