// The inline functions and templates of headers that the original's compiler wrote out for hkbProceduralBlenderGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkbNodeChildInfo & hkArrayBase<hkbNodeChildInfo>::_expandOne(hkMemoryAllocator &);
template hkbNodeChildInfo & hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::expandOne();
