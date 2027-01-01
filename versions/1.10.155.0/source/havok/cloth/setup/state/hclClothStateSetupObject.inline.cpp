// The inline functions and templates of headers that the original's compiler wrote out for hclClothStateSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hclClothState;
struct __declspec(dllexport) hclBufferUsage;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/cloth/cloth/buffer/usage/hclbufferusage.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/common/base/container/array/hkarray.h"

template hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator>::hkArray();
template hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>::hkArray();
template hkArrayBase<hclClothState::BufferAccess>::hkArrayBase();
template hkArrayBase<hclClothState::TransformSetAccess>::hkArrayBase();
template hclClothState::TransformSetAccess & hkArrayBase<hclClothState::TransformSetAccess>::_expandOne(hkMemoryAllocator &);
template hclClothState::TransformSetAccess & hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>::expandOne();
