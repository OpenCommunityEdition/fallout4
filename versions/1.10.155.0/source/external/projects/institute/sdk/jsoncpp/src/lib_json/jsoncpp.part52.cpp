// @f4 0x141483b00
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:1836
#include <set>
#include <string>

// src: Standard library string-node allocation and ordered insertion.
typedef std::set<std::string>::_Mybase StringTree;
template StringTree::iterator StringTree::_Insert_at<std::string, std::_Nil>(
    bool, StringTree::_Nodeptr, std::string&&, std::_Nil);
