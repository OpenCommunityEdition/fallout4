#include "f4_common.h"
#include <string>

// @f4 0x141482920
// std::operator+<char,std::char_traits<char>,std::allocator<char> >   string:38
namespace f4m_141482930 {
// src: PC_PDB_2019 0x141482930
std::string operator+(const char* _Left, const std::string& _Right)
{
    std::string _Ans;
    _Ans.reserve(std::char_traits<char>::length(_Left) + _Right.size());
    _Ans.append(_Left);
    _Ans.append(_Right);
    return _Ans;
}
}   // namespace f4m_141482930
