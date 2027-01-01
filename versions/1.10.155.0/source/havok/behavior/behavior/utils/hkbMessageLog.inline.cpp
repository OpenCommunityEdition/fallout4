// The inline functions and templates of headers that the original's compiler wrote out for hkbMessageLog.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void * hkArrayBase<hkStringPtr>::operator new(unsigned __int64);
template void hkArrayBase<hkStringPtr>::operator delete(void *, unsigned __int64);
