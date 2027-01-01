// @f4 0x142932490
// std::vector<short,std::allocator<short> >::_Umove<short *>   vector:1557
#include "f4_common.h"
#include <vector>
// std::vector<short>::_Umove<short*>  // src: modding community (Buffout 4 PDB)
template short* std::vector<short>::_Umove<short*>(short*, short*, short*);
