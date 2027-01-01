// The inline functions and templates of headers that the original's compiler wrote out for hkBaseSystem.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkDefaultError;

#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hksingleton.h"
#include "havok/common/base/system/error/hkdefaulterror.h"
#include "havok/common/base/system/hkbasesystem.local.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/object/hksingleton.h"

template void hkArrayUtil::constructWithCopy<hkSingletonInitNode *>(hkSingletonInitNode **, int, hkSingletonInitNode *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkSingletonInitNode *>(hkSingletonInitNode **, int, hkTrait::TraitBool<1>);
template hkArray<hkSingletonInitNode *, hkContainerHeapAllocator>::hkArray(hkSingletonInitNode **, int, int);
template hkArray<hkSingletonInitNode *, hkContainerTempAllocator>::hkArray<hkSingletonInitNode *, hkContainerTempAllocator>();
template hkArrayBase<hkSingletonInitNode *>::hkArrayBase(hkSingletonInitNode **, int, int);
template hkArrayBase<hkSingletonInitNode *>::hkArrayBase<hkSingletonInitNode *>();
template hkInplaceArray<hkSingletonInitNode *, 128, hkContainerHeapAllocator>::hkInplaceArray(int);
template hkSingleton<hkDummySingleton>::hkSingleton<hkDummySingleton>();
template hkArray<hkSingletonInitNode *, hkContainerHeapAllocator>::~hkArray<hkSingletonInitNode *, hkContainerHeapAllocator>();
template hkArray<hkSingletonInitNode *, hkContainerTempAllocator>::~hkArray<hkSingletonInitNode *, hkContainerTempAllocator>();
template hkArrayBase<hkSingletonInitNode *>::~hkArrayBase<hkSingletonInitNode *>();
template hkInplaceArray<hkSingletonInitNode *, 128, hkContainerHeapAllocator>::~hkInplaceArray<hkSingletonInitNode *, 128, hkContainerHeapAllocator>();
template hkSingletonInitNode *& hkArrayBase<hkSingletonInitNode *>::operator[](int);
template void hkArrayBase<hkSingletonInitNode *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkSingletonInitNode *>::_pushBack(hkMemoryAllocator &, hkSingletonInitNode *const &);
template void hkArrayBase<hkSingletonInitNode *>::clear();
template void hkArray<hkSingletonInitNode *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkSingletonInitNode *, hkContainerTempAllocator>::clearAndDeallocate();
template int hkArrayBase<hkSingletonInitNode *>::getCapacity() const;
template hkDummySingleton & hkSingleton<hkDummySingleton>::getInstance();
template int hkArrayBase<hkSingletonInitNode *>::getSize() const;
template void hkArray<hkSingletonInitNode *, hkContainerHeapAllocator>::pushBack(hkSingletonInitNode *const &);
template void hkArray<hkSingletonInitNode *, hkContainerTempAllocator>::pushBack(hkSingletonInitNode *const &);
template void hkArrayBase<hkSingletonInitNode *>::removeAt(int);
