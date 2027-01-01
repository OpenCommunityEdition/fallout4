// The inline functions and templates of headers that the original's compiler wrote out for BSSubBehaviorUtils.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsstring.h"

template BSStaticStringT<1024>::BSStaticStringT(char const *);
template BSStringT<char, 1024, ::FixedLengthMemoryManagementPol>::BSStringT(char const *);
template void BSStringT<char, 1024, ::FixedLengthMemoryManagementPol>::MakeLower();
