// @f4 0x1414882c0
// std::basic_ostringstream<char,std::char_traits<char>,std::allocator<char> >::basic_ostringstream<char,std::char_traits<char>,std::allocator<char> >   sstream:498
// src: PC_PDB_2019 0x1414882d0
#include <sstream>

// Force emission of the real std::basic_ostringstream<char> constructor.
template std::basic_ostringstream<char, std::char_traits<char>, std::allocator<char> >::basic_ostringstream(std::ios_base::openmode);
