// @f4 0x140262bd0
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::erase   xstring:1317
#include "f4_common.h"
#include <string>
// std::string::erase(size_t, size_t)  // src: modding community (Buffout 4 PDB)
template std::string& std::string::erase(std::string::size_type, std::string::size_type);
