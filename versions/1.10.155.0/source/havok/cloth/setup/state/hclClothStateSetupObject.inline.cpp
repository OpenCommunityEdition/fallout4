// The inline functions and templates of headers that the original's compiler wrote out for hclClothStateSetupObject.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hclClothState;
#endif

#ifdef BETAVERSION
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/source/cloth/cloth/state/hclclothstate.h"
#include "havok/source/common/base/container/array/hkarray.h"
#endif

#ifdef BETAVERSION
template hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator>::hkArray<hclClothState::BufferAccess, hkContainerHeapAllocator>();
template hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>::hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>();
template hkArrayBase<hclClothState::BufferAccess>::hkArrayBase<hclClothState::BufferAccess>();
template hkArrayBase<hclClothState::TransformSetAccess>::hkArrayBase<hclClothState::TransformSetAccess>();
template hclClothState::TransformSetAccess & hkArrayBase<hclClothState::TransformSetAccess>::_expandOne(hkMemoryAllocator &);
template hclClothState::TransformSetAccess & hkArray<hclClothState::TransformSetAccess, hkContainerHeapAllocator>::expandOne();
#endif
