// The inline functions and templates of headers that the original's compiler wrote out for hkpTypedBroadPhaseDispatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkpNullBroadPhaseListener;

#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/debugutil/tracestream/hktracestream.h"
#include "havok/common/base/math/functions/hkmathfuncs.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

int (*phkMath_min2_int_int)(int, int) = &hkMath::min2<int, int>;
template char * hkMemoryAllocator::_bufAlloc<char>(int &);

template hkArray<char, hkContainerTempAllocator>::hkArray(int);
template hkMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>, hkContainerHeapAllocator>::hkMap(void *, int);



template hkTraceStream & hkSingleton<hkTraceStream>::getInstance();


template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64>>::setValue(Dummy *, unsigned __int64);
