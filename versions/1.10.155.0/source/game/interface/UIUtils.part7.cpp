// @f4 0x1412c5530
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::find   xstring:1874
#include "f4_common.h"
#include <string>

// src: VS2012 <xstring>. std::basic_string<char>::find(const char* ptr, size_type off, size_type count) const,
// instantiated in the game's code.
template std::string::size_type std::string::find(const char* ptr, std::string::size_type off,
                                                  std::string::size_type count) const;
