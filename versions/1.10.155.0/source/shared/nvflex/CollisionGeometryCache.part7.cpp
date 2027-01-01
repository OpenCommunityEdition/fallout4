// @f4 0x140259060
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Insert_hint<std::pair<char const    xtree:1664
#include "f4_common.h"
#define _HAS_EXCEPTIONS 0
#include <map>

typedef std::map<const char*, std::pair<long, double>> Map;
typedef Map::_Mybase Tree;

// src: PC_PDB_2019 0x140259070
template Tree::iterator Tree::_Insert_hint<Map::value_type&, Tree::_Nodeptr>(Tree::const_iterator, Map::value_type&, Tree::_Nodeptr);
