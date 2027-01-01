// The inline functions and templates of headers that the original's compiler wrote out for hkpMoppCodeGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#endif

#ifdef BETAVERSION
template unsigned char * hkMemTempBlockAlloc<unsigned char>(int);
template void hkMemTempBlockFree<unsigned char>(unsigned char *, int);
#endif
