// @f4 0x141b2bc60
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::find   xstring:1904
#include "f4_common.h"
#include <string>
// std::string::find(char, size_t)  // src: modding community (Buffout 4 PDB)
template std::string::size_type std::string::find(char, std::string::size_type) const;
