// The inline functions and templates of headers that the original's compiler wrote out for hkbBlenderGenerator.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkReferencedObject;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"

template void hkArrayUtil::constructWithCopy<hkbGeneratorSyncInfo *>(hkbGeneratorSyncInfo **, int, hkbGeneratorSyncInfo *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbGeneratorSyncInfo *>(hkbGeneratorSyncInfo **, int, hkTrait::TraitBool<1>);
template hkbGeneratorSyncInfo ** hkAllocateStack<hkbGeneratorSyncInfo *>(int, char const *);
template void hkDeallocateStack<hkbGeneratorSyncInfo *>(hkbGeneratorSyncInfo **, int);
template void hkAlgorithm::swap<short>(short &, short &);
template hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>();
template hkArrayBase<hkbGeneratorSyncInfo *>::hkArrayBase<hkbGeneratorSyncInfo *>();
template hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::~hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>();
template hkArrayBase<hkbGeneratorSyncInfo *>::~hkArrayBase<hkbGeneratorSyncInfo *>();
template hkLocalArray<hkbGeneratorSyncInfo *>::~hkLocalArray<hkbGeneratorSyncInfo *>();
template hkbGeneratorSyncInfo *& hkArrayBase<hkbGeneratorSyncInfo *>::operator[](int);
template void hkArrayBase<hkbGeneratorSyncInfo *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbGeneratorSyncInfo *>::_pushBack(hkMemoryAllocator &, hkbGeneratorSyncInfo *const &);
template hkbGeneratorSyncInfo ** hkArrayBase<hkbGeneratorSyncInfo *>::begin();
template void hkArrayBase<hkbGeneratorSyncInfo *>::clear();
template void hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbGeneratorSyncInfo *>::getCapacity() const;
template int hkArrayBase<hkbGeneratorSyncInfo *>::getSize() const;
template void hkArray<hkbGeneratorSyncInfo *, hkContainerHeapAllocator>::pushBack(hkbGeneratorSyncInfo *const &);
template hkBool hkLocalArray<hkbGeneratorSyncInfo *>::wasReallocated() const;
