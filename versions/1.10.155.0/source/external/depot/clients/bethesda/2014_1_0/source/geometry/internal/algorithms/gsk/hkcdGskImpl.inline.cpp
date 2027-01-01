// The inline functions and templates of headers that the original's compiler wrote out for hkcdGskImpl.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/source/common/base/types/hkbasetypes.h"

template hkPadSpu<void const *>::hkPadSpu<void const *>();
template void hkPadSpu<void const *>::operator=(void const *);
template int & hkPadSpu<int>::ref() const;
