// The inline functions and templates of headers that the original's compiler wrote out for BSiStateTaggingGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbNodeChildInfo;
class __declspec(dllexport) hkbStateListener;
struct __declspec(dllexport) hkbNodeInfo;

#include "havok/behavior/behavior/statemachine/hkbstatelistener.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::construct<hkbNodeChildInfo>(hkbNodeChildInfo *, int, hkTrait::TraitBool<0>);
template hkResult hkArrayBase<hkbNodeChildInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbNodeChildInfo>::_setSize(hkMemoryAllocator &, int);
template void hkArray<hkbNodeChildInfo, hkContainerHeapAllocator>::setSize(int);
