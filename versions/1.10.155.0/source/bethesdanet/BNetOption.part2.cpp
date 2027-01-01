// @f4 0x1425aeb20
// ?test@?$bitset@$0BE@@std@@QEBA_N_K@Z
#include "f4_common.h"
#include <bitset>
// std::bitset<20>::test  // src: modding community (Buffout 4 PDB)
template bool std::bitset<20>::test(size_t) const;
