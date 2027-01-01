// The inline functions and templates of headers that the original's compiler wrote out for hkcdGsk.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/math/vector/hkvector4fcomparison.h"
#ifdef BETAVERSION
#include "havok/source/common/base/types/hkbasetypes.h"
#endif

template void hkVector4fComparison::set<7>();

#ifdef BETAVERSION
template int hkPadSpu<int>::operator++(int);
template int hkPadSpu<int>::operator--(int);
template void hkPadSpu<int>::operator+=(int);
template void hkPadSpu<int>::operator-=(int);
#endif
