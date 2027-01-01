// The inline functions and templates of headers that the original's compiler wrote out for hknpConstraintSolver.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkPadSpu<int>::operator|=(int);

#ifdef BETAVERSION
template int hkPadSpu<int>::val() const;
#endif
