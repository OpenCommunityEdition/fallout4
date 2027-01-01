// The inline functions and templates of headers that the original's compiler wrote out for hkpMoppCompiler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template char * hkAllocate<char>(int, int);
template hkArray<int, hkContainerTempAllocator>::hkArray();
#endif
