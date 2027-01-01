// @f4 0x140261d80
// ?_Add_vtordisp2@?$basic_ostream@DU?$char_traits@D@std@@@std@@$4PPPPPPPM@JI@EAAXXZ
#include "f4_common.h"
#include <fstream>

// src: RTTI; std::ofstream's virtual-base adjustment for _Add_vtordisp2.
template std::basic_ofstream<char, std::char_traits<char> >::basic_ofstream();
