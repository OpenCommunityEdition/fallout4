// @f4 0x141496010
// std::_Tree<std::_Tset_traits<std::basic_string<char,std::char_traits<char>,std::allocator<char> >,std::less<std::basic_string<char,std::char_traits<char>,std::allocator<char> > >,std::allocator<std::b   xtree:1545
#include "f4_common.h"
#include <set>
#include <string>

// src: PC_PDB_2019 0x141496020
typedef std::set<std::string> StringSet;
typedef std::_Tree<std::_Tset_traits<std::string, std::less<std::string>, std::allocator<std::string>, false> > StringTree;
template StringTree::iterator StringTree::find(const std::string&);
