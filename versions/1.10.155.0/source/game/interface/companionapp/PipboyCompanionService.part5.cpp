// @f4 0x1409ff150
// std::basic_string<char,std::char_traits<char>,std::allocator<char> >::replace   xstring:1564
#include <string>

std::string& std_basic_string_erase(std::string*, size_t, size_t);
std::string& std_basic_string_replace(std::string*, size_t, size_t, const char*, size_t);

namespace std {
template<> inline string& string::erase(size_t offset, size_t count)
{
    return std_basic_string_erase(this, offset, count);
}
template<> inline string& string::replace(size_t offset, size_t count, const char* source, size_t length)
{
    return std_basic_string_replace(this, offset, count, source, length);
}
}

// src: PC_PDB_2019 0x1409ff160
template std::string& std::string::replace(std::string::const_iterator _First, std::string::const_iterator _Last, std::string::iterator _First2, std::string::iterator _Last2);
