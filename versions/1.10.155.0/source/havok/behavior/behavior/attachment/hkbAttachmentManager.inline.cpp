// The inline functions and templates of headers that the original's compiler wrote out for hkbAttachmentManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkbConstraintSetup;
struct __declspec(dllexport) hkbAttachmentInstance;

#include "havok/behavior/behavior/attachment/hkbattachmentinstance.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/utilities/physics/hkbphysicsbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::constructWithCopy<hkbAttachmentInstance *>(hkbAttachmentInstance **, int, hkbAttachmentInstance *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbAttachmentInstance *>(hkbAttachmentInstance **, int, hkTrait::TraitBool<1>);
template hkbAttachmentInstance ** hkAllocateStack<hkbAttachmentInstance *>(int, char const *);
template void hkDeallocateStack<hkbAttachmentInstance *>(hkbAttachmentInstance **, int);
template hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>();
template hkArrayBase<hkbAttachmentInstance *>::hkArrayBase<hkbAttachmentInstance *>();
template hkEnum<hkbConstraintSetup::Type, signed char>::hkEnum(hkbConstraintSetup::Type);
template hkLocalArray<hkbAttachmentInstance *>::hkLocalArray(int);
template hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::~hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>();
template hkArrayBase<hkbAttachmentInstance *>::~hkArrayBase<hkbAttachmentInstance *>();
template hkLocalArray<hkbAttachmentInstance *>::~hkLocalArray<hkbAttachmentInstance *>();
template hkbAttachmentInstance *& hkArrayBase<hkbAttachmentInstance *>::operator[](int);
template void hkArrayBase<hkbAttachmentInstance *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbAttachmentInstance *>::_pushBack(hkMemoryAllocator &, hkbAttachmentInstance *const &);
template void hkArrayBase<hkbAttachmentInstance *>::clear();
template void hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbAttachmentInstance *>::getCapacity() const;
template int hkArrayBase<hkbAttachmentInstance *>::getSize() const;
template int hkArrayBase<hkbAttachmentInstance *>::indexOf(hkbAttachmentInstance *const &, int, int) const;
template void hkArray<hkbAttachmentInstance *, hkContainerHeapAllocator>::pushBack(hkbAttachmentInstance *const &);
template hkBool hkLocalArray<hkbAttachmentInstance *>::wasReallocated() const;
